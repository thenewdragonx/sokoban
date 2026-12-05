"""Регрессия CRC: корректная пара и намеренно повреждённые символы."""
import pathlib,subprocess,tempfile,sys
with tempfile.TemporaryDirectory() as d:
 p=pathlib.Path(d); (p/'a.cpp').write_text('int main(){return 0;}')
 subprocess.run(['g++','-g',str(p/'a.cpp'),'-o',str(p/'a')],check=True)
 subprocess.run(['objcopy','--only-keep-debug',str(p/'a'),str(p/'a.debug')],check=True)
 subprocess.run(['objcopy','--add-gnu-debuglink='+str(p/'a.debug'),str(p/'a')],check=True)
 cmd=[sys.executable,'ci/debuglink.py',str(p/'a'),str(p/'a.debug')]
 subprocess.run(cmd,check=True)
 with (p/'a.debug').open('ab') as f:f.write(b'corrupt')
 assert subprocess.run(cmd).returncode!=0
 print('Corrupt debuglink rejected: PASS')
# Minimal synthetic PE64 import descriptors for dependency traversal.
import importlib.util,struct
spec=importlib.util.spec_from_file_location('deps','ci/windows-deps.py'); m=importlib.util.module_from_spec(spec);spec.loader.exec_module(m)
def pe(name):
 b=bytearray(1024); b[:2]=b'MZ'; struct.pack_into('<I',b,60,128);b[128:132]=b'PE\0\0';struct.pack_into('<HH',b,132,0x8664,1);struct.pack_into('<H',b,148,240);o=152;struct.pack_into('<H',b,o,0x20b);struct.pack_into('<I',b,o+108,16);struct.pack_into('<II',b,o+120,0x1000,40);s=o+240;struct.pack_into('<III',b,s+12,0x1000,512,512)
 if name:struct.pack_into('<I',b,524,0x1040);b[576:576+len(name)]=name.encode()
 return b
with tempfile.TemporaryDirectory() as d:
 p=pathlib.Path(d);root=p/'root';root.mkdir();sdk=p/'sdk';sdk.mkdir();(root/'Sokoban.exe').write_bytes(pe('a.dll'));(sdk/'a.dll').write_bytes(pe('b.dll'));(sdk/'b.dll').write_bytes(pe(''))
 try:m.resolve(root,[],False);raise AssertionError('Missing dependency accepted')
 except ValueError as e:assert 'a.dll' in str(e)
 m.resolve(root,[sdk],True);assert (root/'b.dll').exists();m.resolve(root,[],False)
 print('Recursive DLL resolution: PASS')
