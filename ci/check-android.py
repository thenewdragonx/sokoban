"""Проверка целостности и архитектуры нативных библиотек APK/AAB."""
import sys, zipfile, struct, pathlib
for path in sys.argv[1:]:
 with zipfile.ZipFile(path) as z:
  assert z.testzip() is None
  names=z.namelist(); assert len(names)==len(set(names))
  libs=[n for n in names if '/arm64-v8a/' in n and n.endswith('.so')]
  assert libs and any('Sokoban' in n for n in libs)
  for n in libs:
   b=z.read(n); assert b[:6]==b'\x7fELF\x02\x01', n
   assert struct.unpack_from('<H',b,18)[0]==183,n
  for lib in ('Qt6Core','Qt6Gui','Qt6Widgets','Qt6OpenGL','Qt6Multimedia','libc++_shared'):
   assert any(lib in n for n in libs),lib
  print(path, len(libs), 'ARM64 libraries: PASS')
