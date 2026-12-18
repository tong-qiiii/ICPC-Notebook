"""Run all confirmed data-structure tests, optionally with ASan/UBSan."""
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import os
import shutil
import sys
import tempfile

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from check_headers import ROOT, execute
from finalized_snippets import SELF_CONTAINED_TESTS, verify
from check_customizations import run as customizations


def main():
    verify()
    sanitize = '--sanitize' in sys.argv
    compiler = shutil.which(os.environ.get('CXX', 'g++'))
    if not compiler:
        raise RuntimeError('C++17 compiler missing; set CXX')
    flags = ['-std=c++17', '-O2', '-Wall', '-Wextra', '-D_GLIBCXX_ASSERTIONS', '-I', str(ROOT)]
    if sanitize:
        flags += ['-O1', '-g', '-fsanitize=address,undefined', '-fno-omit-frame-pointer']
    with tempfile.TemporaryDirectory(prefix='icpc_confirmed_') as temporary:
        work = Path(temporary)

        def one(name):
            source = ROOT / 'test' / name
            exe = work / (source.stem + '.exe')
            execute([compiler, *flags, str(source), '-o', str(exe)])
            return execute([str(exe)])

        with ThreadPoolExecutor(max_workers=2) as pool:
            for result in pool.map(one, sorted(SELF_CONTAINED_TESTS)):
                print(result, end='', flush=True)
    customizations(sanitize)
    print(f'PASS {len(SELF_CONTAINED_TESTS)} confirmed runtime tests', flush=True)


if __name__ == '__main__':
    main()
