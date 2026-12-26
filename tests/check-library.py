#!/usr/bin/env python3
"""Check paste compatibility and executable usage examples against the sources."""
from pathlib import Path
import argparse
import concurrent.futures
import hashlib
import json
import re
import resource
import subprocess

PARSER = argparse.ArgumentParser(description=__doc__)
PARSER.add_argument('--source', type=Path, required=True)
PARSER.add_argument('--acl', type=Path, required=True)
PARSER.add_argument('--output', type=Path, required=True)
PARSER.add_argument('--jobs', type=int, default=4)
PARSER.add_argument('--only',action='append',help='Check only this source path; may be repeated')
ARGS = PARSER.parse_args()
SOURCE = ARGS.source.resolve()
ACL = ARGS.acl.resolve()
OUT = ARGS.output.resolve()
OUT.mkdir(parents=True,exist_ok=True)
SITE = Path(__file__).resolve().parents[1]
TEMPLATES = {'code':'template.cpp','codet':'Templates/multiple_test_cases.cpp','codecf':'Templates/codeforces.cpp'}
DEBUG_OUTPUT = re.compile(
    r'^#define ce[234]?\([^\n]*'
    r'|^template<class T> void cerr_(?:vl|vvl|ver)\([^\n]*'
    r'|^template<class\.\.\. T> ostream& cld\([^\n]*\n(?:[ \t][^\n]*\n)*}',
    re.M,
)
HEADERS = {
    'Geometry/rectangle_add_point_get.cpp':['atcoder/fenwicktree'],
    'DataStructureBasic/static_range_inversions.cpp':['atcoder/fenwicktree'],
    'String/suffix_array_index.cpp':['atcoder/string'],
    'DataStructureBasic/static_range_count_distinct.cpp':['atcoder/fenwicktree'],
    'Graph/minimum_steiner_tree.cpp':['atcoder/dsu'],
    'Tree/tree_distance_frequency.cpp':['atcoder/convolution'],
    'String/wildcard_pattern_matching.cpp':['atcoder/convolution'],
    'Graph/kruskal.cpp':['atcoder/dsu'],
    'Geometry/manhattan_mst.cpp':['atcoder/dsu'],
    'String/run_enumerate.cpp':['atcoder/string'],
    'DataStructureSegment/segtree_wrappers.cpp':['atcoder/segtree'],
    'DataStructureSegment/sortable_segment_tree.cpp':['atcoder/segtree'],
    'DataStructureSegment/lazy_segtree_wrappers.cpp':['atcoder/lazysegtree'],
    'Snippets/segtree_custom.cpp':['atcoder/segtree'],
    'Snippets/lazy_segtree_custom.cpp':['atcoder/lazysegtree'],
}
PASTE_DEPENDENCIES = {
    'MathNumberTheory/gcd_lcm_convolution.cpp':'MathNumberTheory/divisor_multiple_transforms.cpp',
    'DataStructureBasic/static_range_inversions.cpp':'Search/mo.cpp',
    'Geometry/furthest_pair.cpp':'Geometry/convex_hull.cpp',
    'Tree/tree_distance_frequency.cpp':'Tree/centroid_decomposition.cpp',
    'MathNumberTheory/summatory_totient.cpp':'MathNumberTheory/linear_sieve.cpp',
    'MathNumberTheory/tetration_mod.cpp':'MathNumberTheory/miller_rabin_pollard_rho.cpp',
    'MathCombinatorics/binomial_mod.cpp':'MathNumberTheory/extended_euclid.cpp',
    'Graph/incremental_minimum_spanning_forest.cpp':'Tree/link_cut_tree.cpp',
    'Graph/spanning_tree_count.cpp':'LinearAlgebra/matrix_det_inverse.cpp',
    'Tree/tree_contour_sum.cpp':'Tree/centroid_decomposition.cpp',
    'Graph/eulerian_circuit_count.cpp':'Graph/spanning_tree_count.cpp',
    'MathNumberTheory/primitive_root.cpp':'MathNumberTheory/miller_rabin_pollard_rho.cpp',
    'FPSandPolynomial/sparse_fps.cpp':'MathNumberTheory/modular_sqrt.cpp',
}
FPS_EXTENSIONS = {
    'FPSandPolynomial/geometric_multipoint.cpp',
    'FPSandPolynomial/bostan_mori.cpp',
    'FPSandPolynomial/multipoint.cpp',
    'FPSandPolynomial/polynomial_product.cpp',
    'FPSandPolynomial/combinatorial_fps.cpp',
    'FPSandPolynomial/subset_sum_count.cpp',
    'FPSandPolynomial/shift_sampling_points.cpp',
}
for dependency in FPS_EXTENSIONS | {'FPSandPolynomial/fps.cpp','FPSandPolynomial/fps_mod1000000007.cpp'}:
    HEADERS[dependency]=['atcoder/convolution']
resource.setrlimit(resource.RLIMIT_CORE,(0,0))


def raw(path):
    return (SOURCE/path).read_text(encoding='utf-8-sig')


def implementation(path):
    text=raw(path)
    if path in TEMPLATES.values():
        return text.rstrip()+'\n'
    return text.split('/*',1)[0].rstrip()+'\n'


def strip_cpp_comments(text):
    tokens=re.compile(r'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|//[^\n]*|/\*[\s\S]*?\*/')
    return tokens.sub(lambda m:'\n'*m[0].count('\n') if m[0].startswith(('//','/*')) else m[0],text)


def common(template):
    return implementation(TEMPLATES[template]).split('signed main(){',1)[0]


def basic(path):
    if path in TEMPLATES.values():
        return documented_example(path)
    return raw(path).split('\n基本の関数\n',1)[1].rsplit('*/',1)[0].strip()


def documented_example(path):
    page=SITE/'content/usage'/Path(path).with_suffix('.md')
    text=page.read_text()
    section=text.split('## 使用例\n',1)[1]
    if path=='DataStructureSegment/segtree_beats.cpp':
        examples=re.findall(r'```cpp\n(.*?)\n```',section.split('\n## ',1)[0],re.S)
        assert len(examples)==3, 'Expected three standalone Beats examples'
        return '\n'.join('{\n'+code+'\n}' for code in examples)
    example=re.search(r'```cpp\n(.*?)\n```',section,re.S)[1]
    if '## nullopt の扱い\n' in text:
        guide=text.split('## nullopt の扱い\n',1)[1].split('\n## ',1)[0]
        blocks=re.findall(r'```cpp\n(.*?)\n```',guide,re.S)
        assert blocks, f'{path}: missing nullopt example'
        return '\n'.join('{\n'+block+'\n}' for block in [*blocks,example])
    return example


def policy(path):
    text=raw(path)
    if path in TEMPLATES.values():
        link='// https://github.com/yuki-4869/Algorithm/blob/main/'+path+'\n'
        assert text.startswith(link), path
    else:
        assert text.count('/*')==text.count('*/')==1, path
        assert text.endswith('*/\n'), path
        assert text.index('細かい注意点')<text.index('使える関数一覧')<text.index('基本の関数'),path
    body=implementation(path)
    if path in TEMPLATES.values():
        body=strip_cpp_comments(body)
    else:
        assert '//' not in body and '/*' not in body, path
    assert not re.search(r'\b(?:throw|assert)\s*\(?',body),path
    assert not re.search(r'\b(?:clog|fprintf|printf|puts|perror)\b',body),path
    error_output = DEBUG_OUTPUT.sub('',body) if path in TEMPLATES.values() else body
    assert not re.search(r'\bcerr\b',error_output),path
    if path not in TEMPLATES.values():
        assert not re.search(r'\n\s*\n\s*\n',body),path
    if path not in TEMPLATES.values() and path!='Templates/modint_only.cpp':
        assert not re.search(r'^\s*#\s*include',body,re.M),path


def translation(path,template,example=False):
    prefix=common(template)
    if template=='codecf':
        prefix=''.join('#include <'+h+'>\n' for h in HEADERS.get(path,[]))+prefix
    text=implementation(path)
    dependency=PASTE_DEPENDENCIES.get(path)
    while dependency:
        text=implementation(dependency)+'\n'+text
        dependency=PASTE_DEPENDENCIES.get(dependency)
    if path in FPS_EXTENSIONS:
        text=implementation('FPSandPolynomial/fps.cpp')+'\n'+text
    code=basic(path)
    if example:
        code=documented_example(path)
    if path=='template.cpp' or path.startswith('Templates/'):
        return implementation(path).split('signed main(){',1)[0]+'\nint main(){\n'+code+'\n}\n'
    if path=='Tree/virtual_tree.cpp' and example:
        text=implementation('Tree/hld.cpp')+'\n'+text
    if path=='Snippets/binary_search.cpp':
        text=''
    if path=='String/palindrome_radius.cpp':
        if example:
            text=''
        else:
            text=text.replace('string S;','string S="abacaba";')
            code='auto radius=R[3]; auto length=2*radius-1; assert(radius==4 && length==7);'
    if path=='Snippets/segtree_custom.cpp' and example:
        text=''
    elif path=='Snippets/lazy_segtree_custom.cpp':
        wrapper=implementation('DataStructureSegment/lazy_segtree_wrappers.cpp')
        text=wrapper if example else wrapper+'\n'+text
    inside = path=='String/palindrome_radius.cpp' and not example
    if inside:
        return prefix+'\nint main(){\n'+text+'\n'+code+'\n}\n'
    return prefix+'\n'+text+'\n'+(code if re.search(r'\bint main\s*\(',code) else 'int main(){\n'+code+'\n}\n')


def check(task):
    path,template,example=task
    label=re.sub(r'[^A-Za-z0-9_]','_',path)+'_'+template+('_example' if example else '_basic')
    cpp=OUT/(label+'.cpp')
    executable=OUT/label
    cpp.write_text(translation(path,template,example))
    command=['g++','-std=c++23','-O0','-I'+str(ACL),str(cpp),'-o',str(executable)]
    try:
        built=subprocess.run(command,capture_output=True,text=True,timeout=120)
        (OUT/(label+'.log')).write_text(built.stderr)
        if built.returncode:
            return {'path':path,'template':template,'example':example,'status':'compile_failed','error':built.stderr[:2200]}
        ran=subprocess.run([str(executable)],capture_output=True,text=True,timeout=15)
        return {'path':path,'template':template,'example':example,'status':'pass' if ran.returncode==0 else 'run_failed','stderr':ran.stderr[:1200]}
    except subprocess.TimeoutExpired:
        return {'path':path,'template':template,'example':example,'status':'timeout'}


paths=sorted(str(p.relative_to(SOURCE)) for p in SOURCE.rglob('*.cpp'))
if ARGS.only:
    unknown=set(ARGS.only)-set(paths)
    if unknown:raise SystemExit('Unknown source paths: '+', '.join(sorted(unknown)))
    paths=[p for p in paths if p in ARGS.only]
for path in paths: policy(path)
tasks=[(p,t,False) for p in paths for t in TEMPLATES if not (p=='template.cpp' or p.startswith('Templates/')) or t=='code']
tasks += [(p,'code',True) for p in paths]
results=[]
with concurrent.futures.ThreadPoolExecutor(max_workers=ARGS.jobs) as pool:
    for result in pool.map(check,tasks):
        results.append(result)
        if result['status']!='pass': print(json.dumps(result,ensure_ascii=False),flush=True)
        elif len(results)%20==0: print(f'Passed {len(results)}/{len(tasks)} compilation/run checks',flush=True)
failures=[r for r in results if r['status']!='pass']
report={'files':len(paths),'checks':len(results),'passed':len(results)-len(failures),'failures':failures,'additional_headers_for_codecf':HEADERS,'source_sha256':{p:hashlib.sha256((SOURCE/p).read_bytes()).hexdigest() for p in paths}}
(OUT/'results.json').write_text(json.dumps(report,ensure_ascii=False,indent=2)+'\n')
print(json.dumps({k:v for k,v in report.items() if k!='source_sha256'},ensure_ascii=False),flush=True)
raise SystemExit(bool(failures))
