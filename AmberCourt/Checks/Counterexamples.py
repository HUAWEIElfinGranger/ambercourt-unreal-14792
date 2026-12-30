"""Verify the C++ checks reject deliberate rule mistakes in temporary copies."""
import subprocess, shutil, tempfile
from pathlib import Path
root=Path(__file__).resolve().parent
src=root.parent/'Reference'/'Source'/'AmberCourt'
cases=[
    ('control','Resolve.h','++used;','++used;',''),
    ('mark','Resolve.h','strike+=6;','strike+=5;','mark bonus'),
    ('interrupt','Resolve.h','fracture>=BreakMax','fracture>BreakMax','exact break level'),
    ('hex','Resolve.h','burn?3:0','burn?0:0','prior hex on interrupt'),
    ('sun','Field.h','Turns=16','Turns=15','turn budget'),
    ('growth','Resolve.h','ibis+9','ibis+8','level'),
    ('light','Field.h','Cost()>light','Cost()>=light','exact light cost'),
]
def run():
    if not shutil.which('cl.exe'):raise RuntimeError('Start from x64 Native Tools Command Prompt')
    with tempfile.TemporaryDirectory(prefix='OathRule_') as tmp:
        folder=Path(tmp)
        shutil.copyfile(root/'Trial.cpp',folder/'Trial.cpp')
        for name,part,find,replace,cause in cases:
            for h in ['Resolve.h','Field.h']:
                s=(src/h).read_text('utf8')
                if h==part:
                    if s.count(find)!=1:raise ValueError('mutation target changed '+find)
                    s=s.replace(find,replace)
                (folder/h).write_text(s,'utf8')
            subprocess.run(['cl.exe','/nologo','/std:c++20','/EHsc','/W4','/WX','Trial.cpp'],cwd=folder,check=True,stdout=subprocess.DEVNULL)
            result=subprocess.run([str(folder/'Trial.exe')],cwd=folder,capture_output=True)
            report=result.stderr.decode('utf8',errors='replace').strip()
            if cause:
                if result.returncode!=1 or report!='FAILED '+cause:raise RuntimeError((name,report))
            elif result.returncode or b'COURT PASS' not in result.stdout:raise RuntimeError('control failed')
            print(name,report or 'accepted')
    print('CONTROL PASS 1   MUTATIONS CAUGHT 6')
if __name__=='__main__':run()

