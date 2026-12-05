"""Структурная проверка ZIP и заголовков исполняемых файлов без запуска."""
import sys,zipfile,struct,pathlib,plistlib
for path in sys.argv[1:]:
 with zipfile.ZipFile(path) as z:
    assert z.testzip() is None
    names=z.namelist(); lower=[n.lower() for n in names]
    exe=[n for n in names if n.endswith('/Sokoban.exe') or n.endswith('/Sokoban') or n in ('Sokoban.exe','Sokoban')]
    assert len(exe)==1,exe
    b=z.read(exe[0]); print(path,exe[0])
    if b[:2]==b'MZ':
        p=struct.unpack_from('<I',b,60)[0]; assert b[p:p+4]==b'PE\0\0'; assert struct.unpack_from('<H',b,p+4)[0]==0x8664
        flags=struct.unpack_from('<H',b,p+24+70)[0]; assert flags&0x140==0x140
        for dll in ['qt6core.dll','qt6gui.dll','qt6widgets.dll','qt6multimedia.dll','qt6opengl.dll','qwindows.dll']:
            assert any(n.endswith('/'+dll) for n in lower),dll
        if b'VCRUNTIME140.dll'.lower() in b.lower():
            assert any(n.endswith('/vcruntime140.dll') for n in lower) or any('vc_redist' in n for n in lower), 'MSVC runtime missing'
    elif b[:4]==b'\x7fELF':
        assert b[4:6]==b'\x02\x01'; assert struct.unpack_from('<H',b,16)[0]==3
        assert any('libqt6core.so' in n for n in lower); assert any('libqxcb.so' in n for n in lower)
    else:
        assert b[:4]==b'\xcf\xfa\xed\xfe'; assert struct.unpack_from('<I',b,4)[0] in (0x100000c,0x1000007)
        pl=[n for n in names if n.endswith('Info.plist') and 'Sokoban.app/' in n and '/Frameworks/' not in n]; assert pl
        info=plistlib.loads(z.read(min(pl,key=len))); assert info['CFBundleIdentifier']=='org.sokoban.game'
    print('PASS')
