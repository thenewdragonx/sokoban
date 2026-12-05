"""Проверка и дополнение замыкания PE импортов (включая delay-load)."""
import argparse, pathlib, struct, shutil, os
P=pathlib.Path
class PE:
 def __init__(self,b):
  self.b=b; p=self.u(60,4); assert b[p:p+4]==b'PE\0\0'; assert self.u(p+4,2)==0x8664; self.o=p+24; assert self.u(self.o,2)==0x20b
  self.sections=[]
  for i in range(self.u(p+6,2)):
   s=self.o+self.u(p+20,2)+40*i; self.sections.append((self.u(s+12,4),self.u(s+16,4),self.u(s+20,4)))
 def u(self,o,n):
  if o<0 or o+n>len(self.b): raise ValueError('PE bounds')
  return int.from_bytes(self.b[o:o+n],'little')
 def off(self,r):
  for v,n,p in self.sections:
   if v<=r<v+n:return p+r-v
  raise ValueError(f'Unmapped RVA {r:x}')
 def directory(self,i):
  if i>=self.u(self.o+108,4):return 0,0
  return self.u(self.o+112+8*i,4),self.u(self.o+116+8*i,4)
 def imports(self):
  for idx,stride,name in [(1,20,12),(13,32,4)]:
   r,n=self.directory(idx)
   if not r:continue
   for i in range(n//stride):
    p=self.off(r+i*stride); a=self.u(p+name,4)
    if not a:break
    if idx==13 and not self.u(p,4)&1:a-=self.u(self.o+24,8)
    q=self.off(a); yield self.b[q:self.b.index(b'\0',q)].decode('ascii').lower()
 def cfg(self):
  r,n=self.directory(10); assert r and n>=148,'Missing load config'; p=self.off(r); assert self.u(p,4)>=148
  flags=self.u(p+144,4); count=self.u(p+136,8); table=self.u(p+128,8); assert self.u(self.o+70,2)&0x4000 and flags&0x500==0x500 and count and table,'Missing CFG instrumentation/table'
  rva=table-self.u(self.o+24,8); stride=4+(flags>>28); assert count<=len(self.b)//stride; self.off(rva+count*stride-1); entries=[self.u(self.off(rva+i*stride),4) for i in range(count)]; assert entries==sorted(set(entries)), 'Unsorted or duplicate CFG entries'; [self.off(v) for v in entries]; print('CFG entries:',count)
SYSTEM=set('kernel32 kernelbase ntdll user32 gdi32 gdi32full advapi32 shell32 shlwapi ole32 oleaut32 comdlg32 comctl32 ws2_32 winmm imm32 version setupapi cfgmgr32 crypt32 bcrypt bcryptprimitives secur32 rpcrt4 uxtheme dwmapi d3d11 d3d12 dxgi d3d9 dwrite opengl32 glu32 winspool winhttp wininet iphlpapi dnsapi netapi32 normaliz powrprof psapi dbghelp msvcrt ucrtbase mf mfplat mfreadwrite mfuuid propsys avrt msacm32 hid userenv wtsapi32 wintrust imagehlp cryptbase msimg32 windowscodecs oleacc shcore dcomp dxva2 strmiids ksuser dsound winusb ncrypt profapi sxs win32u wldap32 rasapi32 icuuc authz evr mpr uiautomationcore'.split())
def system(n):return n.startswith(('api-ms-win-','ext-ms-win-')) or n.removesuffix('.dll') in SYSTEM

def resolve(root,search,copy=False,cfg=False):
 files={}; queue=[]
 for p in root.rglob('*'):
  if p.is_file() and (p.suffix.lower()=='.dll' or p.name.lower()=='sokoban.exe'):
   k=p.name.lower()
   if k in files and p.read_bytes()!=files[k].read_bytes():raise ValueError('Conflicting DLL '+k)
   files[k]=p; queue.append(p)
 exe=next(p for p in queue if p.name.lower()=='sokoban.exe'); dest=exe.parent
 if cfg:PE(exe.read_bytes()).cfg()
 missing=set(); seen=set()
 while queue:
  p=queue.pop(); k=p.name.lower()
  if k in seen:continue
  seen.add(k)
  for n in PE(p.read_bytes()).imports():
   if n in files:continue
   if system(n):
    if os.name=='nt' and not n.startswith(('api-ms-win-','ext-ms-win-')) and not (P(os.environ['SystemRoot'])/'System32'/n).is_file():missing.add(n)
    continue
   src=next((d/n for d in search if (d/n).is_file()),None)
   if copy and src:
    PE(src.read_bytes()); target=dest/n; shutil.copy2(src,target); files[n]=target; queue.append(target); print('Added',n)
   else:missing.add(n)
 if missing:raise ValueError('Missing imports: '+', '.join(sorted(missing)))
 print('PE dependency closure:',len(seen))
if __name__=='__main__':
 a=argparse.ArgumentParser(); a.add_argument('root',type=P); a.add_argument('--search',type=P,action='append',default=[]); a.add_argument('--copy',action='store_true'); a.add_argument('--cfg',action='store_true'); x=a.parse_args(); resolve(x.root,x.search,x.copy,x.cfg)
