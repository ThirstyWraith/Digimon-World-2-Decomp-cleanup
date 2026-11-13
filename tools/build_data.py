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


def extract(output, source, offset, size, tables):
    output = Path(output)
    if tables and output.name in ('cd_file_lba.bin', 'cd_file_sectors.bin'):
        data = (Path(tables) / output.name).read_bytes()
        width = 4 if output.name == 'cd_file_lba.bin' else 2
        if len(data) != len(file_ids.load()) * width:
            raise ValueError('Wrong table length: ' + output.name)
    else:
        if output.name in ('cd_file_lba.bin', 'cd_file_sectors.bin') and len(file_ids.load()) != file_ids.RETAIL_COUNT:
            raise ValueError('Appended IDs require DISC_TABLES; use the disc builder')
        with Path(source).open('rb') as stream:
            stream.seek(int(offset, 0))
            data = stream.read(int(size, 0))
        if len(data) != int(size, 0):
            raise ValueError(f'{source}: truncated input for {output}')
    # Extraction is a Make target: touch unchanged content after a newer input.
    write_changed(output, data)
    output.touch()


def image(unit, path, table, retail):
    values = symbols(table)
    data = bytearray(Path(path).read_bytes())
    if unit == 'main':
        struct.pack_into('<I', data, 0x10, values['Sys_Start'])
        struct.pack_into('<I', data, 0x18, values['main_VRAM'])
        struct.pack_into('<I', data, 0x1C, len(data) - 0x800)
    else:
        for line in (ROOT / 'configs/USA/image_bytes.txt').read_text().splitlines():
            row = line.split('#', 1)[0].split()
            if not row or row[0] != unit:
                continue
            _, name, size, source, offset = row
            size, offset = int(size, 0), int(offset, 0)
            at = values[name] - values[unit + '_VRAM']
            if at < 0 or size < 0 or at + size > len(data) or offset < 0:
                raise ValueError(f'{unit}: invalid retail padding range: {name}')
            with (ROOT / source).open('rb') as stream:
                stream.seek(offset)
                padding = stream.read(size)
            if len(padding) != size:
                raise ValueError(f'{source}: truncated padding: {name}')
            data[at:at + size] = padding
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
    ap.add_argument('--retail', action='store_true')
    a = ap.parse_args()
    if a.action == 'extract':
        extract(*a.args, a.tables)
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
