#include "Resolve.h"
#include <iostream>
#include <string>
#include <stdexcept>
#include <algorithm>
using namespace Oath;
static long long n=0, transitions=0, invalid=0;
static void test(bool ok,const char* reason){
    ++n;if(!ok)throw std::runtime_error(reason);
}
static void keys(State& s,const std::string& text){
    for(char k:text)s.Key(k);
}
static State fresh(const std::string& path){
    State s;keys(s,path);return s;
}
static bool same(const State& a,const State& b){
    return a.page==b.page&&a.gate==b.gate&&a.round==b.round&&a.used==b.used&&
        a.ibis==b.ibis&&a.lune==b.lune&&a.foe==b.foe&&a.light==b.light&&
        a.fracture==b.fracture&&a.first==b.first&&a.second==b.second&&
        a.brand==b.brand&&a.burn==b.burn&&a.cool==b.cool&&
        a.left==b.left&&a.right==b.right&&a.notice==b.notice&&
        a.stuns==b.stuns&&a.scars==b.scars&&a.dealt==b.dealt&&
        a.hurtI==b.hurtI&&a.hurtL==b.hurtL&&a.healed==b.healed&&
        a.stop==b.stop&&a.guide==b.guide;
}
static void basics(){
    test(Turns==16,"turn budget");
    test(fresh("XEA").Error()==Ready,"exact light cost");
    test(fresh("XQAXQAX").dealt==15,"mark bonus");
    State poised=fresh("X");poised.fracture=1;keys(poised,"WDX");
    test(poised.stop==1,"exact break level");
    State s;
    keys(s,"EA1");test(same(s,State{}),"title changed");
    keys(s,"XQX");test(s.used==0&&s.notice==Incomplete&&s.left==1,"incomplete");
    keys(s,"EADX");test(s.used==0&&s.light==2&&s.right==3&&s.notice==NeedLight,"prepayment");
    State copy=s;keys(s,"HBSQX12H");test(same(s,copy),"guide not modal");
    s.Key('B');test(same(s,fresh("X")),"clear");
    keys(s,"AQX");test(s.foe==34&&s.ibis==19&&s.light==4&&s.brand==1,"pair");
    keys(s,"EDX");test(s.foe==9&&s.light==0&&s.fracture==0&&s.stop&&s.stuns==1&&!s.burn,"interrupt cancels new hex");
    keys(s,"QSX");test(s.used==2&&s.notice==NeedLight&&s.light==0,"income cannot pay first");
    keys(s,"AX");test(s.page==Altar&&s.used==3&&s.brand==0,"finish");
    copy=s;keys(s,"XWADX");test(same(s,copy),"altar leaked");
    s.Key('2');test(s.first==2&&s.ibis==28&&s.lune==26&&s.foe==66&&s.round==1&&s.light==4,"level");
    keys(s,"WSXWSX");test(s.notice==Resting&&s.used==4,"mend rest");
    keys(s,"R");test(same(s,State{}),"reset");
}
static void boundaries(){
    State s=fresh("X");
    s.foe=22;s.Key('Q');keys(s,"AX");test(s.ibis==19&&s.Intent().lune==11,"rage recalculated mid-turn");
    s=fresh("X");s.burn=1;s.fracture=1;s.light=5;s.lune=3;keys(s,"WDX");
    test(s.page==Broken&&s.stop&&s.hurtI==3&&s.hurtL==3,"prior hex on interrupt");
    s=fresh("X");s.burn=1;s.round=2;s.ibis=20;s.lune=6;keys(s,"WSX");
    test(s.ibis==27&&s.lune==14&&s.healed==15&&s.burn==1&&s.cool==1,"cleanse before reapplication");
    s=fresh("X");s.burn=1;s.ibis=s.lune=1;s.foe=1;s.used=15;s.gate=3;keys(s,"QAX");
    test(s.page==Saved&&s.dealt==1&&s.used==16&&s.Score()==106,"last light victory / no burn");
    s=fresh("X");s.foe=1;s.used=15;keys(s,"QAX");
    test(s.page==Sundown,"earlier gate at turn limit");
    s=fresh("X");s.used=15;s.ibis=8;keys(s,"QAX");
    test(s.page==Broken&&s.ibis==0,"death before timeout");
    s=fresh("X");s.foe=16;s.fracture=1;keys(s,"EAX");
    test(s.page==Altar&&s.stuns==0,"killing blow is not an interrupt");
    s=fresh("X");s.brand=1;keys(s,"WAX");test(s.dealt==5&&s.brand,"refresh on guard");
    keys(s,"WDX");test(!s.brand&&s.burn,"one turn mark");
    s=fresh("X");s.gate=3;s.second=2;s.light=2;s.ibis=1;s.lune=1;s.foe=91;s.burn=1;keys(s,"WSX");
    test(s.ibis==12&&s.lune==12&&s.burn==1&&s.light==2,"spring heal");
}
static void grid(){
    // Synthetic one-turn fixtures only. Complete runs below always use the initial state.
    constexpr int pattern[3][4][3]={
        {{8,0,0},{0,8,1},{6,6,0},{14,0,0}},
        {{0,11,0},{8,8,1},{14,0,0},{5,12,0}},
        {{10,10,1},{17,0,0},{0,16,1},{13,13,0}}};
    for(int g=1;g<=3;g++)for(int a=(g>1);a<=(g>1?2:0);a++)
    for(int b=(g>2);b<=(g>2?2:0);b++)for(int round=0;round<4;round++)
    for(int fury=0;fury<=1;fury++)for(int energy=0;energy<=5;energy++)
    for(int cracks=0;cracks<2+g;cracks++)for(int flags=0;flags<=7;flags++)
    for(int i=1;i<=3;i++)for(int j=1;j<=3;j++){
        State s;s.Key('X');s.gate=g;s.first=a;s.second=b;s.round=round+1;
        s.foe=fury?FoeMax(g)/2:FoeMax(g)/2+1;
        s.light=energy;s.fracture=cracks;s.burn=flags&1;s.brand=(flags>>1)&1;s.cool=(flags>>2)&1;
        State other=s;
        char c=" QWE"[i],d=" ASD"[j];s.Key(c);s.Key(d);other.Key(d);other.Key(c);
        test(same(s,other),"plan order");
        auto t=s.Intent();const int* m=pattern[g-1][round];
        test(t.ibis==m[0]+(m[0]?3*fury:0)&&t.lune==m[1]+(m[1]?3*fury:0)&&t.curse==bool(m[2]),"tell");
        int cost=2*((i==3)+(j>1));
        int issue=(s.cool&&j==2)?Resting:energy<cost?NeedLight:Ready;
        State prior=s;s.Key('X');other.Key('X');test(same(s,other),"resolve order");
        if(issue){
            prior.notice=issue;test(same(s,prior),"invalid attack mutated");invalid++;continue;
        }
        transitions++;
        int strike=(i==2?2:(i==1?6:13)+3*(a==1)+6*prior.brand)+(j==3?6+5*(b==1):j==1?3:0);
        bool kill=prior.foe<=strike;
        int meter=cracks+(i==3)*2+(j==3)*(2+(b==1));
        bool cancel=!kill&&meter>=g+2;
        test(s.used==1&&s.light==std::min(5,energy-cost+(i!=3)+(j==1)+(b==2&&j==2)),"economy");
        test(s.dealt==std::min(strike,prior.foe)&&s.foe>=0&&s.foe+s.dealt==prior.foe,"damage");
        test(s.stop==int(cancel)&&s.fracture==((kill||cancel)?0:meter),"crack reset");
        test(s.brand==int(!kill&&j==1)&&s.burn==int(!kill&&!cancel&&m[2])&&s.cool==int(!kill&&j==2),"effect lifetime");
        int hex=prior.burn&&j!=2&&!kill?3:0;
        int def=2*(a==2);
        test(s.hurtI==hex+(kill||cancel?0:std::max(0,t.ibis-def-12*(i==2))),"ibis guard");
        test(s.hurtL==hex+(kill||cancel?0:std::max(0,t.lune-def-10*(i==2))),"lune guard");
        test(!s.left&&!s.right&&!s.notice&&s.ibis<=s.MaxI()&&s.lune<=s.MaxL(),"limits");
    }
}
static void route(const char* text,int page,int used,int hp,int moon,int energy,int score){
    State s;
    for(const char* q=text;*q;q++){s.Key(*q);test(s.notice==Ready,"route contains invalid order");}
    test(s.page==page&&s.used==used&&s.ibis==hp&&s.lune==moon&&s.light==energy&&s.Score()==score,"route oracle");
    State t=s;keys(t,"QAWEASDXB12");test(same(t,s),"terminal not frozen");t.Key('R');test(same(t,State{}),"restart from result");
    std::cout<<"PATH "<<s.first<<s.second<<" page="<<s.page<<" turns="<<s.used<<" hp="<<s.ibis<<"/"<<s.lune<<" light="<<s.light<<" stops="<<s.stuns<<" score="<<s.Score()<<"\n";
}
int main(){
    try{
        basics();boundaries();grid();
        route("XQAXEDXQAX1WDXEAXWAXEDXQAX1WDXWAXEAXEDXWAXQSX",Saved,14,32,29,1,193);
        route("XQAXEDXQAX1EAXEAXEAX2WAXEAXEAXWSXWAXWSXEAXQSX",Saved,14,33,29,4,187);
        route("XQAXEDXQAX2WDXWAXEAXEDXQAX1WDXWAXQDXWDXWAXEAXQSX",Saved,15,32,29,3,192);
        route("XQAXEDXQAX2WDXWAXEAXEDXQAX2EAXEAXQAXESXWAXWSXWAXQSX",Saved,16,33,29,5,187);
        route("XQAXQAXWDXQAX",Broken,4,0,12,5,0);
        route("XWAXWAXWAXWAXWAXWAXWAXWAXWAX1WAXWAXWAXWAXWAXWAXWAX",Sundown,16,13,15,5,0);
        std::cout<<"COURT PASS checks="<<n<<" valid="<<transitions<<" rejected="<<invalid<<" paths=6\n";
        return 0;
    }catch(const std::exception& e){std::cerr<<"FAILED "<<e.what()<<"\n";return 1;}
}

