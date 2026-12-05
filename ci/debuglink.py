"""Проверка GNU debuglink посредством objcopy и CRC32."""
import pathlib,subprocess,tempfile,sys,zlib
p=pathlib.Path(sys.argv[1]); debug=pathlib.Path(sys.argv[2]); tool=sys.argv[3] if len(sys.argv)>3 else 'objcopy'
with tempfile.TemporaryDirectory() as d:
 out=pathlib.Path(d)/'link'; clone=pathlib.Path(d)/'binary'
 subprocess.run([tool,'--dump-section',f'.gnu_debuglink={out}',str(p),str(clone)],check=True)
 b=out.read_bytes(); end=b.index(0); offset=(end+4)&~3
 assert b[:end].decode()==debug.name and len(b)==offset+4
 assert int.from_bytes(b[offset:],'little')==zlib.crc32(debug.read_bytes()),'CRC mismatch'
 print('debuglink PASS',debug.name)
