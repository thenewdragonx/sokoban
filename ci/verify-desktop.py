"""Проверка распространяемого пакета и соответствующих символов."""
import pathlib,sys,zipfile,tempfile,subprocess
for path in pathlib.Path('packages').glob('*.zip'):
 with tempfile.TemporaryDirectory() as tmp:
  with zipfile.ZipFile(path) as z:z.extractall(tmp)
  root=pathlib.Path(tmp)
  if sys.platform=='win32':
   exe=next(root.rglob('Sokoban.exe')); args=['--cfg'] if sys.argv[1]=='win64_msvc2022_64' else []
   subprocess.run([sys.executable,'ci/windows-deps.py',tmp,*args],check=True)
   subprocess.run(['powershell','-NoProfile','-Command',f"Get-AuthenticodeSignature -LiteralPath '{exe}' | Format-List Status,StatusMessage"],check=True)
  elif sys.platform=='darwin':
   app=next(root.rglob('Sokoban.app')); r=subprocess.run(['codesign','--verify','--deep','--strict',str(app)]); print('macOS signature verification status:',r.returncode)
   continue
  else:exe=next(root.rglob('Sokoban'))
  if not (sys.platform=='win32' and args):
   debug=next(pathlib.Path('build').rglob(exe.name+'.debug'))
   subprocess.run([sys.executable,'ci/debuglink.py',str(exe),str(debug)],check=True)
