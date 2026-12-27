"""Reproduce the M24 input list and sample trees, optionally all trees."""
import argparse
import hashlib
import os
from pathlib import Path
import shlex
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parent
SAMPLES = (1090, 619, 476, 1605, 1763)
AUDITS = (1, 2)


def require(ok, message):
    if not ok:
        raise SystemExit(message)


def integrity():
    names = set()
    for line in (ROOT / 'SHA256SUMS').read_text(encoding='ascii').splitlines():
        digest, name = line.split('  ')
        require(name not in names and Path(name).parts and not Path(name).is_absolute()
                and '..' not in Path(name).parts, 'Bad manifest entry')
        names.add(name)
        data = (ROOT / name).read_bytes()
        require(hashlib.sha256(data).hexdigest() == digest, 'Checksum mismatch for ' + name)
    require({'search.c', 'replay.c', 'check.py', 'shifts.py', 'results.txt', 'M24.pdf',
             'verify.py', 'Cover.lean'} <= names, 'Incomplete manifest')
    print('Checksums verified for', len(names), 'files.', flush=True)


def run(args, data=None):
    return subprocess.run(args, cwd=ROOT, input=data, stdout=subprocess.PIPE, check=True).stdout


def compare(actual, expected, label):
    if actual != expected:
        first = next((i for i, (a, b) in enumerate(zip(actual, expected)) if a != b),
                     min(len(actual), len(expected)))
        raise SystemExit(f'{label} differs at byte {first}.')


def build(tmp, name, audit=False):
    executable = tmp / (name + ('-audit' if audit else ''))
    cc = shlex.split(os.environ.get('CC', 'cc'))
    flags = ['-std=c17', '-O3']
    if audit:
        flags.append('-DNACHZAEHLEN')
    subprocess.run([*cc, *flags, str(ROOT / (name + '.c')), '-o', str(executable)], check=True)
    return executable


def verify(tmp, args):
    integrity()
    subprocess.run([sys.executable, '-IB', 'check.py'], cwd=ROOT, check=True)
    expected = (ROOT / 'results.txt').read_bytes()
    rows = expected.splitlines(keepends=True)
    require(len(rows) == 1858, 'Wrong row count')
    inputs = [b' '.join(row.split()[:5]) + b'\n' for row in rows]
    search, replay = build(tmp, 'search'), build(tmp, 'replay')
    generated = run([search, 'liste'])
    compare(generated, b''.join(inputs), 'Input enumeration')
    for idx in SAMPLES:
        compare(run([search, str(idx), str(idx+1)]), rows[idx], f'search {idx}')
        compare(run([replay], inputs[idx]), rows[idx], f'replay {idx}')
    audit = build(tmp, 'search', audit=True)
    audit2 = build(tmp, 'replay', audit=True)
    compare(run([audit, '1', '3']), b''.join(rows[1:3]), 'Count and branching audit')
    compare(run([audit2], b''.join(inputs[1:3])), b''.join(rows[1:3]), 'Determinant audit')
    total = sum(int(rows[i].split()[-1]) for i in SAMPLES + AUDITS)
    print(f'Quick check passed. Seven trees and {total:,} nodes per program.', flush=True)
    if args.shifts:
        subprocess.run([sys.executable, '-IB', 'shifts.py'], cwd=ROOT, check=True)
    if args.full or args.both:
        print('Running the full search. This may take many hours.', flush=True)
        compare(run([search]), expected, 'Full search')
        print('Full search reproduced.', flush=True)
    else:
        print('The full search was not run. Use --full or --both for complete runs.')
    if args.both:
        print('Recomputing all trees with the list implementation.', flush=True)
        compare(run([replay], generated), expected, 'Full replay')
        print('Full replay reproduced.')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    group = parser.add_mutually_exclusive_group()
    group.add_argument('--full', action='store_true', help='repeat the full primary search')
    group.add_argument('--both', action='store_true', help='repeat both full computations')
    parser.add_argument('--shifts', action='store_true', help='also check the appendix')
    options = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='m24-') as directory:
        verify(Path(directory), options)
