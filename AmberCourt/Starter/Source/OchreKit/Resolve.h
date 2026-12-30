#pragma once
#include "Field.h"
namespace Oath
{
// Training room. Try order editing, costs and the Mend cooldown against a passive shell.
// Implement the full warnings, resolution and promotion from Brief.md.
inline Attack State::Intent()const{return {0,0,false};}
inline void State::Resolve(){
    light=MinInt(EnergyMax,light-Cost()+(left<3?1:0)+(right==1?1:0));
    dealt=(left==3?13:left==2?2:6)+(right==1?3:right==3?6:0);
    foe=foe<=dealt?FoeMax(1):foe-dealt;
    cool=right==2?1:0;
    round=round%4+1;
    left=right=notice=0;
}
inline void State::Promote(int){}
}

