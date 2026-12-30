"""Replay actual Unreal controller input and compare checkpoints with a separate Python oracle."""
from pathlib import Path
import argparse, os, re, subprocess, struct
from dataclasses import dataclass, asdict
BASE=Path(__file__).resolve().parent.parent
YARD='@X@EDX@BAQX@WSX@WSX@R@'
# X is Enter, B is Backspace. @ takes a screenshot after the previous key.
PRE='@X@EDX@HBQX@HBQEAB@'
ONE='QAX@ED@X@QAX@1@WDXEAX@WAXEDXQAX@1@WDXWAXEAXEDX@WAXQSX@QAX1@'
TWO='RXQAXEDXQAX2WDXWAXEAXEDXQAX2@EAXEAXQAXESX@WAXWSXWAXQSX@'
DEATH='RXQAXQAX@WDXQAX@'
DUSK='RX'+'WAX'*9+'1'+'WAX'*7+'@'
REST='RXWSXWSX@R@'
ROUTE=PRE+ONE+TWO+DEATH+DUSK+REST
def expect(v,reason):
    if not v:raise AssertionError(reason)
@dataclass
class Expected:
    page:int=0
    gate:int=1
    turn:int=1
    used:int=0
    ibis:int=27
    lune:int=23
    foe:int=43
    light:int=2
    cracks:int=0
    path:int=0
    gift:int=0
    brand:int=0
    burn:int=0
    cool:int=0
    a:int=0
    b:int=0
    note:int=0
    stops:int=0
    dmg:int=0
    taken:int=0
    points:int=0
    help:int=0
    def advance(self,key,yard):
        if key=='R':self.__init__();return
        if key=='H':self.help^=1;return
        if self.help:return
        if self.page==0:
            self.page=int(key=='X');return
        if self.page==2 and key in '12':
            if self.gate==1:self.path=int(key)
            else:self.gift=int(key)
            self.gate+=1
            self.foe=(43,66,91)[self.gate-1]
            self.ibis=min(self.ibis+9,24+3*self.gate)
            self.lune=min(self.lune+9,20+3*self.gate)
            self.light=min(5,self.light+2)
            self.turn=self.page=1;self.dmg=0
            return
        if self.page!=1:return
        if key in 'QWE':self.a=1+'QWE'.index(key);self.note=0
        if key in 'ASD':self.b=1+'ASD'.index(key);self.note=0
        if key=='B':self.a=self.b=self.note=0
        if key!='X':return
        spend=2*((self.a==3)+(self.b!=1))
        if not self.a*self.b:self.note=1;return
        if self.cool and self.b==2:self.note=3;return
        if spend>self.light:self.note=2;return
        u,v=self.a-1,self.b-1
        self.note=self.a=self.b=0
        self.light=min(5,self.light-spend+(u<2)+(v==0)+(self.gift==2 and v==1))
        self.cool=int(v==1)
        self.dmg=[6,2,13][u]+[3,0,6][v]
        if yard:
            self.turn=self.turn%4+1
            self.foe=self.foe-self.dmg if self.foe>self.dmg else 43
            return
        life=(43,66,91)[self.gate-1]
        rage=3 if self.foe<=life//2 else 0
        patterns=[[(8,0),(0,8),(6,6),(14,0)],[(0,11),(8,8),(14,0),(5,12)],[(10,10),(17,0),(0,16),(13,13)]]
        index=(self.turn-1)%4
        attack=patterns[self.gate-1][index]
        new_hex=index in [(1,),(1,),(0,2)][self.gate-1]
        if u!=1:self.dmg+=6*self.brand+3*(self.path==1)
        if v==2 and self.gift==1:self.dmg+=5
        self.used+=1
        if v==1:
            heal=8+3*(self.gift==2)
            self.burn=0
            self.ibis=min(24+3*self.gate,self.ibis+heal)
            self.lune=min(20+3*self.gate,self.lune+heal)
        if self.foe<=self.dmg:
            self.dmg=self.foe
            self.foe=self.cracks=self.brand=self.burn=self.cool=0
            self.page=3 if self.gate==3 else 5 if self.used==16 else 2
            if self.page==3:self.points=148-3*self.used+self.ibis+self.lune+5*self.stops+self.light
            return
        self.foe-=self.dmg
        self.brand=int(v==0)
        self.cracks+=2*(u==2)+(2+(self.gift==1))*(v==2)
        interrupt=self.cracks>=2+self.gate
        if interrupt:
            self.stops+=1;self.cracks=0
        hits=[3*self.burn+(0 if interrupt or not value else max(0,value+rage-2*(self.path==2)-(u==1)*defense))
              for value,defense in zip(attack,(12,10))]
        self.taken+=sum(hits)
        self.burn=int(new_hex and not interrupt)
        self.ibis=max(0,self.ibis-hits[0]);self.lune=max(0,self.lune-hits[1])
        self.turn+=1
        if min(self.ibis,self.lune)==0:self.page=4
        elif self.used==16:self.page=5
def expected(kit):
    e=Expected()
    result=[]
    for ch in YARD if kit else ROUTE:
        if ch=='@':result.append(dict(i=len(result)+1,**asdict(e)))
        else:e.advance(ch,kit)
    if not kit:
        wins={t['points'] for t in result if t['page']==3}
        expect(wins=={193,187} and {r['page'] for r in result}==set(range(6)),str(wins))
    return result
def verify(log,kit,wh=None):
    raw=log.read_text('utf8',errors='replace')
    expect(not any(a in raw for a in ['Fatal error:',': Error:','Ensure condition failed']), 'check the engine log')
    expect('LoadMap: /Engine/Maps/Entry'in raw and f'COURT_START yard={int(kit)} replay=1'in raw,'load')
    data=[{k:int(v) for k,v in re.findall(r'(\w+)=(-?\d+)',r)} for r in re.findall(r'COURT_SHOT (.*)',raw)]
    want=expected(kit)
    expect(len(data)==len(want) and f'COURT_END pictures={len(want)}'in raw,'incomplete replay')
    for i,(row,ref)in enumerate(zip(data,want),1):
        expect(row==ref,f'frame {i} got {row}, expected {ref}')
        if wh:
            f=log.parent/f'Oath_{i:02d}.png'
            expect(f.is_file() and f.stat().st_size>9000 and struct.unpack('>II',f.read_bytes()[16:24])==wh, f'check {f}')
    print('YARD PASS' if kit else 'AMBER PASS',len(data),'checkpoints',len(data)*len(want[0]),'values')
def play(kit,tall):
    root=BASE/('Starter'if kit else'Reference')
    out=root/'Saved';out.mkdir(exist_ok=True)
    log=out/'OathRoute.log'
    engine=Path(os.environ['UE59'])/'Engine/Binaries/Win64/UnrealEditor-Cmd.exe'
    project=root/('OchreKit.uproject' if kit else 'AmberCourt.uproject')
    w,h=(1280,960)if tall else(1440,810)
    cmd=[str(engine),str(project),'-game','-windowed',f'-ResX={w}',f'-ResY={h}','-NoSound','-NoSplash','-unattended','-NoScreenMessages','-RenderOffscreen','-NoP4','-NoLiveCoding','-nomcp','-ExecCmds=t.MaxFPS 60','-OathRoute='+(YARD if kit else ROUTE),'-abslog='+str(log)]
    prior={p.name:p.stat().st_mtime_ns for p in out.glob('Oath*')if p.is_file()}
    subprocess.run(cmd,stdout=subprocess.DEVNULL,timeout=900,check=True)
    for p in [log]+[out/f'Oath_{i:02d}.png'for i in range(1,len(expected(kit))+1)]:
        expect(p.stat().st_mtime_ns!=prior.get(p.name),'stale file '+p.name)
    verify(log,kit,(w,h))
if __name__=='__main__':
    parser=argparse.ArgumentParser()
    parser.add_argument('--read',type=Path)
    parser.add_argument('--kit',action='store_true')
    parser.add_argument('--tall',action='store_true')
    args=parser.parse_args()
    if args.read:verify(args.read,args.kit)
    else:play(args.kit,args.tall)

