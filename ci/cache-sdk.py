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
    assert manifest.is_file() and json.loads(manifest.read_text())==inventory(), 'SDK cache mismatch'
else: raise SystemExit(2)
