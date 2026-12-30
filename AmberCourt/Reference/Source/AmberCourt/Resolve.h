#pragma once
#include "Field.h"
namespace Oath
{
// The warning is sampled before the party acts. Damage crossing half health
// changes the next warning, never the warning the player just confirmed.
inline Attack State::Intent()const
{
    constexpr Attack cards[3][4]={
        {{8,0,false},{0,8,true},{6,6,false},{14,0,false}},
        {{0,11,false},{8,8,true},{14,0,false},{5,12,false}},
        {{10,10,true},{17,0,false},{0,16,true},{13,13,false}}
    };
    auto a=cards[gate-1][(round-1)%4];
    if(Rage()){if(a.ibis)a.ibis+=3;if(a.lune)a.lune+=3;}
    return a;
}
inline void State::Resolve()
{
    const Attack swing=Intent();
    const int blade=first==1?3:0,guard=first==2?2:0;
    const bool comet=second==1,wellspring=second==2;
    const int preI=ibis,preL=lune;
    dealt=hurtI=hurtL=healed=stop=0;
    ++used;
    light-=Cost();
    if(cool)--cool;
    if(right==2){
        const int dose=wellspring?11:8;
        ibis=MinInt(MaxI(),ibis+dose);lune=MinInt(MaxL(),lune+dose);
        healed=ibis+lune-preI-preL;
        burn=0;cool=1;
    }
    int strike=left==1?6+blade:left==3?13+blade:2;
    if(brand&&left!=2)strike+=6;
    if(right==1)strike+=3;
    if(right==3)strike+=comet?11:6;
    brand=right==1?1:0;
    fracture+=(left==3?2:0)+(right==3?(comet?3:2):0);
    light=MinInt(EnergyMax,light+(left<3?1:0)+(right==1?1:0)+(wellspring&&right==2?1:0));
    dealt=MinInt(foe,strike);foe-=dealt;
    // Killing cancels the swing and all embers before either can tick.
    if(!foe){
        burn=brand=fracture=cool=0;
        page=gate==3?Saved:used==Turns?Sundown:Altar;
    }else{
        if(fracture>=BreakMax(gate)){stop=1;fracture=0;++stuns;}
        const int dot=burn?3:0;
        hurtI=dot+(stop?0:Pos(swing.ibis-guard-(left==2?12:0)));
        hurtL=dot+(stop?0:Pos(swing.lune-guard-(left==2?10:0)));
        ibis=Pos(ibis-hurtI);lune=Pos(lune-hurtL);
        scars+=hurtI+hurtL;
        burn=!stop&&swing.curse?1:0;
        ++round;
        if(!ibis||!lune)page=Broken;
        else if(used==Turns)page=Sundown;
    }
    left=right=notice=0;
}
inline void State::Promote(int route)
{
    if(gate==1)first=route;else second=route;
    ++gate;
    ibis=MinInt(MaxI(),ibis+9);lune=MinInt(MaxL(),lune+9);
    light=MinInt(EnergyMax,light+2);
    round=1;foe=FoeMax(gate);page=Tactics;
    dealt=hurtI=hurtL=healed=stop=0;
}
}

