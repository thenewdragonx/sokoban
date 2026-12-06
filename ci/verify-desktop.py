"""Проверка распространяемого пакета и соответствующих символов."""
import pathlib,sys,zipfile,tempfile,subprocess,os
for path in pathlib.Path('packages').glob('*.zip'):
 with tempfile.TemporaryDirectory() as tmp:
  if sys.platform=='darwin': subprocess.run(['ditto','-x','-k',str(path),tmp],check=True)
  else:
   with zipfile.ZipFile(path) as z:z.extractall(tmp)
  root=pathlib.Path(tmp)
  if sys.platform=='win32':
   exe=next(root.rglob('Sokoban.exe')); args=['--cfg'] if sys.argv[1]=='win64_msvc2022_64' else []
   subprocess.run([sys.executable,'ci/windows-deps.py',tmp,*args],check=True)
   subprocess.run([sys.executable,'ci/verify-authenticode.py',str(exe)],check=True)
  elif sys.platform=='darwin':
   app=next(root.rglob('Sokoban.app')); subprocess.run(['codesign','--verify','--deep','--strict',str(app)],check=True); print('macOS structural signature verification PASS (not notarization)')
   continue
  else:exe=next(root.rglob('Sokoban'))
  if not (sys.platform=='win32' and args):
   debug=next(pathlib.Path('build').rglob(exe.name+'.debug'))
   subprocess.run([sys.executable,'ci/debuglink.py',str(exe),str(debug)],check=True)
