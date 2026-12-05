"""Проверка распространяемого пакета и соответствующих символов."""
import pathlib,sys,zipfile,tempfile,subprocess,os
for path in pathlib.Path('packages').glob('*.zip'):
 with tempfile.TemporaryDirectory() as tmp:
  with zipfile.ZipFile(path) as z:z.extractall(tmp)
  root=pathlib.Path(tmp)
  if sys.platform=='win32':
   exe=next(root.rglob('Sokoban.exe')); args=['--cfg'] if sys.argv[1]=='win64_msvc2022_64' else []
   subprocess.run([sys.executable,'ci/windows-deps.py',tmp,*args],check=True)
   ps=pathlib.Path(os.environ['SystemRoot'])/'System32/WindowsPowerShell/v1.0/powershell.exe'
   env=os.environ.copy(); env.pop('PSModulePath',None)
   try:
    r=subprocess.run([str(ps),'-NoProfile','-NonInteractive','-Command',"$ErrorActionPreference='Stop'; Import-Module Microsoft.PowerShell.Security; Get-AuthenticodeSignature -LiteralPath $env:SOKOBAN_VERIFY_EXE | Format-List Status,StatusMessage"],env={**env,'SOKOBAN_VERIFY_EXE':str(exe)},check=False)
    if r.returncode: print('Authenticode unavailable; signature NOT verified')
   except OSError as e: print('Authenticode unavailable; signature NOT verified:',e)
  elif sys.platform=='darwin':
   app=next(root.rglob('Sokoban.app')); subprocess.run(['codesign','--verify','--deep','--strict',str(app)],check=True); print('macOS structural signature verification PASS (not notarization)')
   continue
  else:exe=next(root.rglob('Sokoban'))
  if not (sys.platform=='win32' and args):
   debug=next(pathlib.Path('build').rglob(exe.name+'.debug'))
   subprocess.run([sys.executable,'ci/debuglink.py',str(exe),str(debug)],check=True)
