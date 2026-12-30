#pragma once
namespace Oath
{
constexpr int Turns=16;
constexpr int EnergyMax=5;
constexpr int FoeMax(int gate){return gate==1?43:gate==2?66:91;}
constexpr int BreakMax(int gate){return 2+gate;}
constexpr int MinInt(int a,int b){return a<b?a:b;}
constexpr int Pos(int a){return a>0?a:0;}
enum Screen { Map, Tactics, Altar, Saved, Broken, Sundown };
enum Problem {Ready, Incomplete, NeedLight, Resting};
struct Attack {int ibis=0,lune=0;bool curse=false;};
struct State
{
    int page=Map,gate=1,round=1,used=0;
    int ibis=27,lune=23,foe=FoeMax(1),light=2,fracture=0;
    int first=0,second=0,brand=0,burn=0,cool=0;
    int left=0,right=0,notice=Ready,stuns=0,scars=0;
    int dealt=0,hurtI=0,hurtL=0,healed=0,stop=0;
    bool guide=false;
    int MaxI()const{return 27+3*(gate-1);}
    int MaxL()const{return 23+3*(gate-1);}
    bool Rage()const{return foe*2<=FoeMax(gate);}
    int Score()const{return page==Saved?100+3*(Turns-used)+ibis+lune+5*stuns+light:0;}
    int Cost()const{return (left==3?2:0)+(right>=2?2:0);}
    int Error()const{
        if(!left||!right)return Incomplete;
        if(right==2&&cool)return Resting;
        if(Cost()>light)return NeedLight;
        return Ready;
    }
    Attack Intent()const;
    void Resolve();
    void Promote(int route);
    void Key(char k){
        if(k=='R'){*this=State{};return;}
        if(k=='H'){guide=!guide;return;}
        if(guide)return;
        if(page==Map){if(k=='X')page=Tactics;return;}
        if(page==Altar){
            if(k=='1'||k=='2')Promote(k-'0');
            return;
        }
        if(page!=Tactics)return;
        if(k=='X'){notice=Error();if(notice==Ready)Resolve();return;}
        if(k=='B'){left=right=notice=0;return;}
        if(k=='Q'||k=='W'||k=='E')left=k=='Q'?1:k=='W'?2:3;
        else if(k=='A'||k=='S'||k=='D')right=k=='A'?1:k=='S'?2:3;
        else return;
        notice=0;
    }
};
}

