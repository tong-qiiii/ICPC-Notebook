"""Exercise confirmed merge/tag extension points without duplicating algorithms."""
from pathlib import Path
import os
import shutil
import sys
import tempfile

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from check_headers import ROOT, execute
from finalized_snippets import verify


def variant(name):
    source = (ROOT / 'code/data_structure' / (name + '.hpp')).read_text(encoding='utf8')
    if name == 'segment_tree_lazy':
        start = source.index('    struct Tag {')
        end = source.index('\n\n    struct Info {', start)
        source = source[:start] + '''    struct Tag {
        ll add, mul;

        Tag(ll add = 0, ll mul = 1) : add(add), mul(mul) {}

        void apply(const Tag &t) {
            add = add * t.mul + t.add;
            mul *= t.mul;
        }
    };''' + source[end:]
        assert source.count('sum += t.add * len;') == 1
        return source.replace('sum += t.add * len;', 'sum = sum * t.mul + t.add * len;')
    if name == 'segment_tree_point':
        start = source.index('    struct Info {')
        end = source.index('\n\n    int n;', start)
        return source[:start] + '''    struct Info {
        string s;

        Info(ll x = 0) : s() {
            if (x != 0) {
                s = char('a' + x - 1);
            }
        }

        Info operator+(const Info &b) const {
            Info ans;
            ans.s = s + b.s;
            return ans;
        }
    };''' + source[end:]
    assert name == 'zkw_segment_tree_point'
    assert source.count('static constexpr ll E = 0;') == 1
    assert source.count('return a + b;') == 1
    return source.replace('static constexpr ll E = 0;', 'static constexpr ll E = 101;').replace(
        'return a + b;', '''ll mul = (a / 101) * (b / 101) % 101;
        ll add = ((a % 101) * (b / 101) + b % 101) % 101;
        return mul * 101 + add;''')


def run(sanitize=False):
    verify()
    compiler = shutil.which(os.environ.get('CXX', 'g++'))
    if not compiler:
        raise RuntimeError('C++17 compiler missing; set CXX')
    flags = ['-std=c++17', '-O2', '-Wall', '-Wextra', '-D_GLIBCXX_ASSERTIONS']
    if sanitize:
        flags += ['-O1', '-g', '-fsanitize=address,undefined', '-fno-omit-frame-pointer']
    with tempfile.TemporaryDirectory(prefix='icpc_customizations_') as temporary:
        work = Path(temporary)
        for name, fixture in [
            ('segment_tree_lazy', 'segment_tree_lazy_affine'),
            ('segment_tree_point', 'segment_tree_point_order'),
            ('zkw_segment_tree_point', 'zkw_segment_tree_point_order'),
        ]:
            (work / 'variant.hpp').write_text(variant(name), encoding='utf8')
            cpp = work / (fixture + '.cpp')
            cpp.write_text((ROOT / 'test/data_structure/customizations' / (fixture + '.cpp')).read_text(encoding='utf8'), encoding='utf8')
            exe = cpp.with_suffix('.exe')
            execute([compiler, *flags, str(cpp), '-o', str(exe)])
            print(execute([str(exe)]), end='', flush=True)
    print('PASS 3 customization checks generated from confirmed code', flush=True)


if __name__ == '__main__':
    run('--sanitize' in sys.argv)
