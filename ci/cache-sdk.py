"""Проверка содержимого SDK перед повторным использованием."""
import hashlib,json,pathlib,sys
root=pathlib.Path(sys.argv[2]); manifest=root/'.sdk-sha256.json'
def inventory():
    result={}
    for p in sorted(root.rglob('*')):
        if p==manifest: continue
        if p.is_symlink(): result[p.relative_to(root).as_posix()]='link:'+str(p.readlink())
        elif p.is_file():
            with p.open('rb') as f: result[p.relative_to(root).as_posix()]=hashlib.file_digest(f,'sha256').hexdigest()
    return result
if sys.argv[1]=='save':
    data=inventory(); assert data; manifest.write_text(json.dumps(data,sort_keys=True))
elif sys.argv[1]=='verify':
    if not manifest.is_file(): raise SystemExit('SDK cache manifest missing')
    expected=json.loads(manifest.read_text()); actual=inventory()
    missing=sorted(expected.keys()-actual.keys()); extra=sorted(actual.keys()-expected.keys())
    changed=sorted(k for k in expected.keys() & actual.keys() if expected[k]!=actual[k])
    if not expected or missing or extra or changed:
        for label, items in [('missing',missing),('extra',extra),('changed',changed)]:
            print(f'{label}: {len(items)}', *items[:20], sep='\n', file=sys.stderr)
        raise SystemExit('SDK cache mismatch')
    print(f'SDK cache verified: {len(actual)} entries')
else: raise SystemExit(2)
