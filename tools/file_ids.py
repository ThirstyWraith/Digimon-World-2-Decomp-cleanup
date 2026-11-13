"""The USA file-ID manifest and its generated C constants (standard library only)."""
import csv
from pathlib import Path, PurePosixPath
import re

ROOT = Path(__file__).resolve().parents[1]
MANIFEST = ROOT / 'configs/USA/files.csv'
RETAIL_COUNT = 3675


def load(path=MANIFEST):
    with Path(path).open(newline='', encoding='utf-8') as stream:
        reader = csv.DictReader(stream)
        if reader.fieldnames != ['id', 'symbol', 'path']:
            raise ValueError(f'{path}: expected id,symbol,path columns')
        rows = list(reader)
    names, paths = set(), set()
    for i, row in enumerate(rows):
        if int(row['id'], 0) != i:
            raise ValueError(f'{path}: expected file ID {i:#x}; append IDs, do not insert/renumber')
        name, rel = row['symbol'], row['path']
        if not re.fullmatch(r'CD_FILE_[A-Z0-9_]+', name) or name == 'CD_FILE_COUNT' or name in names:
            raise ValueError(f'{path}: invalid/duplicate symbol {name}')
        parts = PurePosixPath(rel)
        if (not rel or parts.is_absolute() or '..' in parts.parts or '\\' in rel
                or parts.as_posix() != rel or ':' in rel or rel.upper() in paths):
            raise ValueError(f'{path}: invalid/duplicate disc path {rel}')
        names.add(name)
        paths.add(rel.upper())
    # Retail data stores many file references in signed 16-bit fields.
    if not RETAIL_COUNT <= len(rows) <= 0x8000:
        raise ValueError(f'{path}: expected {RETAIL_COUNT}..32768 file IDs')
    return rows


def header(rows, output):
    text = ('/* Generated from configs/USA/files.csv; edit the manifest.\n * Regenerate from repo root: python tools/file_ids.py\n */\n'
            '#ifndef DW2_FILE_IDS_H\n#define DW2_FILE_IDS_H\n\n')
    text += f'#define CD_FILE_COUNT {len(rows)}\n'
    text += '#define CD_ENTRY(file, index) (((unsigned int)(file) << 16) | (unsigned int)(index))\n\n'
    text += ''.join(f'#define {r["symbol"]} 0x{i:04X}\n' for i, r in enumerate(rows))
    text += '\n#endif\n'
    output = Path(output)
    if not output.exists() or output.read_text() != text:
        output.parent.mkdir(parents=True, exist_ok=True)
        output.write_text(text)


if __name__ == '__main__':
    header(load(), ROOT / 'include/file_ids.h')
    (ROOT / 'include/file_ids.h').touch()
