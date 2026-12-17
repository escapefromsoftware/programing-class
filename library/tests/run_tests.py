"""Compile examples and tests with the standard library only. Run from any cwd."""
from pathlib import Path
import argparse
import shutil
import subprocess
import sys

def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--compiler', default='gcc')
    args = parser.parse_args()
    compiler = shutil.which(args.compiler)
    if not compiler:
        raise SystemExit('C compiler not found: ' + args.compiler)
    root = Path(__file__).resolve().parent.parent
    build = root / 'build/tests'
    build.mkdir(parents=True, exist_ok=True)
    sources = sorted(p for p in root.rglob('*.c') if 'build' not in p.relative_to(root).parts)
    flags = [compiler, '-std=c11', '-Wall', '-Wextra', '-Werror', '-pedantic']
    for source in sources:
        relative = source.relative_to(root)
        executable = build / ('_'.join(relative.parts) + '.exe')
        subprocess.run(flags + [str(source), '-o', str(executable)], check=True)
        result = subprocess.run([str(executable)], capture_output=True, text=True, timeout=30, check=True)
        print('PASS:', relative.as_posix())
        if source.parent.name == 'tests': print(result.stdout.strip())
    a = build / 'translation_a.c'
    b = build / 'translation_b.c'
    a.write_text('#include "c_cpp.h"\nVECTOR(left_values);\nint from_a(void){left_values.push_back(6);int x=left_values.back();left_values.destroy();return x;}\n', encoding='utf-8')
    b.write_text('#include "c_cpp.h"\n#include <assert.h>\nVECTOR(right_values);\nint from_a(void);\nint main(void){right_values.push_back(8);assert(from_a()==6);assert(right_values.back()==8);right_values.destroy();return 0;}\n', encoding='utf-8')
    executable = build / 'multiple_translation_units.exe'
    subprocess.run(flags + ['-I', str(root), str(a), str(b), '-o', str(executable)], check=True)
    subprocess.run([str(executable)], timeout=30, check=True)
    print('PASS: headers in multiple translation units')
    print('All checks passed (' + str(len(sources)) + ' programs + multiple translation units).')

if __name__ == '__main__':
    try: main()
    except (subprocess.CalledProcessError, subprocess.TimeoutExpired) as error:
        print(error, file=sys.stderr)
        raise SystemExit(1)
