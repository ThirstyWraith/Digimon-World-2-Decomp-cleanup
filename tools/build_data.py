"""Data preparation for Make: extraction, image headers/padding and retail hashes.

This module does not run compilers, assemblers or linkers.
"""
import argparse
import hashlib
from pathlib import Path
import re
import struct
import sys

import file_ids

ROOT = Path(__file__).resolve().parents[1]
OVERLAY_SIZES = {'stag2000': 0xDBEE, 'stag4000': 0xF864}


def sha1(path):
    with Path(path).open('rb') as stream:
        return hashlib.file_digest(stream, 'sha1').hexdigest() if hasattr(hashlib, 'file_digest') else _digest(stream)


def _digest(stream):
    digest = hashlib.sha1()
    for block in iter(lambda: stream.read(65536), b''):
        digest.update(block)
    return digest.hexdigest()


def retail_hashes():
    return {name: digest for digest, name in
            (line.split() for line in (ROOT / 'configs/USA/retail.sha1').read_text().splitlines())}


def symbols(path):
    text = Path(path).read_text()
    return {m[3]: int(m[1], 16) for m in re.finditer(
        r'^([0-9a-fA-F]{8}) g.{6} (\S+)\s+[0-9a-fA-F]+\s+(\S+)$', text, re.M)}


def write_changed(path, data):
    path = Path(path)
    if not path.exists() or path.read_bytes() != data:
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(data)


def tim_data(data, icon=False):
    """Validate the fixed formats consumed by the boot/save code; strip zero padding."""
    if len(data) < 8:
        raise ValueError('Truncated TIM header')
    magic, flags = struct.unpack_from('<II', data)
    # Check pixel mode and CLUT presence; ignore unused high flag bits.
    if magic != 0x10 or (flags & 0xF) != (8 if icon else 2):
        raise ValueError('Expected a 4-bit paletted icon TIM' if icon else 'Expected a 16-bit boot TIM')
    at = 8
    for width, height in ([(16, 1), (4, 16)] if icon else [(320, 480)]):
        if at + 12 > len(data):
            raise ValueError('Truncated TIM block header')
        size, x, y, w, h = struct.unpack_from('<IHHHH', data, at)
        if (w, h) != (width, height) or size != 12 + w * h * 2 or at + size > len(data):
            raise ValueError(f'Invalid TIM block: expected {width}x{height} VRAM words')
        at += size
    if any(data[at:]):
        raise ValueError('TIM has nonzero trailing data; only zero padding is allowed')
    return data[:at]


def extract(output, source, offset, size, tables, overrides=''):
    output = Path(output)
    rel = output.relative_to('assets')
    is_table = output.name in ('cd_file_lba.bin', 'cd_file_sectors.bin')
    replacement = None
    if overrides:
        directory = Path(overrides)
        if not directory.is_dir() and (directory.exists() or directory != Path('asset-overrides')):
            raise ValueError(f'Missing asset override directory: {directory}')
        replacement = directory / rel
        if not replacement.exists():
            replacement = None
        elif not replacement.is_file():
            raise ValueError(f'Asset override is not a file: {replacement}')
    if replacement and is_table:
        raise ValueError('LBA/sector tables cannot be asset overrides; use DISC_TABLES/disc builder')
    if tables and is_table:
        data = (Path(tables) / output.name).read_bytes()
        width = 4 if output.name == 'cd_file_lba.bin' else 2
        if len(data) != len(file_ids.load()) * width:
            raise ValueError('Wrong table length: ' + output.name)
    elif replacement:
        data = replacement.read_bytes()
        print(f'Asset override: {rel}')
    else:
        if is_table and len(file_ids.load()) != file_ids.RETAIL_COUNT:
            raise ValueError('Appended IDs require DISC_TABLES; use the disc builder')
        source = Path(source)
        want = retail_hashes().get(source.name)
        if want is None or sha1(source) != want:
            raise ValueError(f'{source}: expected verified vanilla input; supply replacements with ASSET_OVERRIDES')
        with source.open('rb') as stream:
            stream.seek(int(offset, 0))
            data = stream.read(int(size, 0))
        if len(data) != int(size, 0):
            raise ValueError(f'{source}: truncated input for {output}')
    if output.suffix.lower() == '.tim':
        data = tim_data(data, icon=output.name.startswith('card_icon'))
    elif replacement and len(data) != int(size, 0):
        raise ValueError(f'{replacement}: expected {int(size, 0)} bytes, got {len(data)}')
    # Recheck source selection every invocation, but rebuild consumers only on byte changes.
    write_changed(output, data)


def image(unit, path, table, retail):
    values = symbols(table)
    data = bytearray(Path(path).read_bytes())
    if unit == 'main':
        data.extend(bytes(-len(data) % 2048))
        struct.pack_into('<I', data, 0x10, values['Sys_Start'])
        struct.pack_into('<I', data, 0x18, values['main_VRAM'])
        struct.pack_into('<I', data, 0x1C, len(data) - 0x800)
    else:
        size = OVERLAY_SIZES.get(unit) if retail else None
        if size and len(data) > size and not data[size:].strip(b'\0'):
            del data[size:]
        elif size and len(data) < size:
            data.extend(bytes(size - len(data)))
    Path(path).write_bytes(data)


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('action', choices=['extract', 'image', 'compare', 'replace', 'commons'])
    ap.add_argument('args', nargs='*')
    ap.add_argument('--tables', default='')
    ap.add_argument('--overrides', default='')
    ap.add_argument('--retail', action='store_true')
    a = ap.parse_args()
    if a.action == 'extract':
        extract(*a.args, a.tables, a.overrides)
    elif a.action == 'image':
        image(*a.args, a.retail)
    elif a.action == 'compare':
        for name, want in retail_hashes().items():
            if sha1(Path('build/USA/out') / name) != want:
                raise ValueError(name + ': retail SHA-1 mismatch; use VERIFY=0 for intentional changes')
        print('Retail hashes: all eight match.')
    elif a.action == 'replace':
        write_changed(a.args[1], Path(a.args[0]).read_bytes())
        Path(a.args[0]).unlink()
    elif a.action == 'commons':
        text = Path(a.args[0]).read_text()
        text = re.sub(r'^\s*\.(?:comm|lcomm)\s+[^\n]+\n', '', text, flags=re.M)
        # GCC emits a basename in .file; GNU as also records it as a dependency.
        # Keep the metadata but use the real source path, as the CPP depfile does.
        source = a.args[2]
        text = re.sub(r'^(\s*\.file\s+(?:\d+\s+)?)"' + re.escape(Path(source).name) + r'"\s*$',
                      lambda m: m[1] + '"' + source + '"', text, flags=re.M)
        Path(a.args[1]).write_text(text)


if __name__ == '__main__':
    try:
        main()
    except (OSError, ValueError, KeyError, struct.error) as error:
        sys.exit(f'BUILD FAILED: {error}')
