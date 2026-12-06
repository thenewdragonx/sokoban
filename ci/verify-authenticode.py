"""SignTool: diagnostic only, never report unsigned binaries as verified."""
import os, pathlib, shutil, subprocess, sys
sdk=pathlib.Path(os.environ.get('ProgramFiles(x86)',r'C:\Program Files (x86)'))/'Windows Kits/10/bin'
found=sorted(sdk.glob('*/x64/signtool.exe'),reverse=True)
tool=shutil.which('signtool.exe') or (str(found[0]) if found else None)
if tool:
    result=subprocess.run([tool,'verify','/pa','/v',sys.argv[1]])
    print('Authenticode verified' if result.returncode==0 else f'Authenticode NOT verified (SignTool {result.returncode})')
else: print('SignTool unavailable; Authenticode NOT verified')
