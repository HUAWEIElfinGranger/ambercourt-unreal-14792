#include "DuskMode.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "Engine/Font.h"
#include "CanvasItem.h"
#include "Fonts/SlateFontInfo.h"
#include <cmath>

namespace Fresco
{
using Col=FLinearColor;
using Pt=FVector2D;
inline Col Color(const uint32 RGB)
{
    return Col::FromSRGBColor(FColor(uint8(RGB>>16),uint8(RGB>>8),uint8(RGB),255));
}
inline FString N(int V){return FString::FromInt(V);}
inline FString D2(int V){return FString::Printf(TEXT("%02d"),V);}
inline FString Sign(int V){return (V>0?TEXT("+"):TEXT(""))+N(V);}

class InkRun final : public FCanvasTextItem
{
public:
    using FCanvasTextItem::FCanvasTextItem;
    Pt Measure() const {return GetTextSize(1.f);}
};
class Pen
{
public:
    AOathScreen& H;
    UCanvas* Sheet;
    UFont* Font;

    TArray<FCanvasUVTri> Tris;
    Pen(AOathScreen& In,UCanvas* C):H(In),Sheet(C),Font(UEngine::GetLargeFont())
    {

        Tris.Reserve(12000);
    }
    Pt XY(Pt V)const{return V*double(H.Unit)+Pt(H.Left,H.Top);}
    void Tri(Pt A,Pt B,Pt C,Col C1,Col C2,Col C3)
    {
        auto& T=Tris.AddDefaulted_GetRef();
        T.V0_Pos=XY(A); T.V1_Pos=XY(B); T.V2_Pos=XY(C);
        T.V0_Color=C1; T.V1_Color=C2; T.V2_Color=C3;
        T.V0_UV=T.V1_UV=T.V2_UV=Pt::ZeroVector;
    }
    void Face(Pt A,Pt B,Pt C,Col V){Tri(A,B,C,V,V,V);}
    void Quad(Pt A,Pt B,Pt C,Pt D,Col V){Face(A,B,C,V);Face(C,D,A,V);}
    void Sky(float X,float Y,float W,float B,Col Sun,Col Sea)
    {
        Tri({X,Y},{X+W,Y},{X,Y+B},Sun,Sun,Sea);
        Tri({X+W,Y},{X+W,Y+B},{X,Y+B},Sun,Sea,Sea);
    }
    void Block(float X,float Y,float W,float B,Col C){Sky(X,Y,W,B,C,C);}
    void Disk(float X,float Y,float Rx,float Ry,Col Ink,int Count=28)
    {
        Pt Prev(X+Rx,Y);
        for(int I=1;I<=Count;++I)
        {
            const float V=2*PI*I/Count;
            const Pt Next(X+Rx*FMath::Cos(V),Y+Ry*FMath::Sin(V));
            Face(Pt(X,Y),Prev,Next,Ink);
            Prev=Next;
        }
    }
    void Flush()
    {
        if(Tris.Num()){Sheet->K2_DrawTriangle(nullptr,MoveTemp(Tris));Tris.Reset();}
    }
    void Rect(float X,float Y,float W,float Height,Col C)
    {
        H.DrawRect(C,H.Left+X*H.Unit,H.Top+Y*H.Unit,W*H.Unit,Height*H.Unit);
    }
    void Label(float X,float Y,float Size,const FString& S,Col C,float Limit=1000,float Align=0)
    {
        if(S.IsEmpty()) return;
        auto Info=Font->GetLegacySlateFontInfo();
        Info.Size=FMath::Max(7.f,FMath::RoundToFloat(Size*H.Unit*.672f));
        if(Size>=21) Info.TypefaceFontName=FName(TEXT("Bold"));
        InkRun Run(Pt::ZeroVector,FText::AsCultureInvariant(S),Info,C);
        const Pt Dim=Run.Measure();
        const float Fit=FMath::Min(1.f,float(Limit*H.Unit/FMath::Max(1.,Dim.X)));
        Run.Scale=Pt(Fit,Fit);
        Run.Position=Pt(FMath::RoundToDouble(H.Left+X*H.Unit-Dim.X*Fit*Align),
                        FMath::RoundToDouble(H.Top+Y*H.Unit-Dim.Y*Fit*.50));
        Sheet->DrawItem(Run);
    }
    static Pt dir(double A){return {std::cos(A),std::sin(A)};}
    void Dot(Pt O,double R,Col C,int J=24){Disk(O.X,O.Y,R,R,C,J);}
    void Wire(Pt A,Pt B,double W,Col C){
        const auto D=B-A;
        const Pt Nrm=Pt(-D.Y,D.X).GetSafeNormal()*(W*.5);
        Quad(A+Nrm,B+Nrm,B-Nrm,A-Nrm,C);
    }
    void Ring(Pt O,double R,double W,Col C,int S=54,double Start=0.,double Extent=6.283185307){
        Pt P=dir(Start);
        for(int I=1;I<=S;I++){
            const auto Q=dir(Start+Extent*I/S);
            Quad(O+P*R,O+P*(R+W),O+Q*(R+W),O+Q*R,C);P=Q;
        }
    }
    void Star(Pt O,double R,Col C,double A=0){
        Pt Prev=dir(A)*R;
        for(int I=1;I<=8;I++){
            const auto Q=dir(A+PI*I/4.)*(I%2?R*.33:R);
            Face(O,O+Prev,O+Q,C);Prev=Q;
        }
    }
    void Arrow(Pt O,double A,double R,Col C){
        const Pt D=dir(A), Rgt=dir(A+HALF_PI);
        Face(O+D*R,O-D*R*.53+Rgt*R*.78,O-D*R*.53-Rgt*R*.78,C);
    }
    void Halo(Pt O,double R,Col C,Col Outer){
        Pt Prev(R,0);
        for(int I=1;I<=40;I++){
            const auto Q=dir(2*PI*I/40.)*R;
            Tri(O,O+Prev,O+Q,C,Outer,Outer);Prev=Q;
        }
    }
    void Gem(Pt p,double r,Col c){
        Quad(p+Pt(0,-r),p+Pt(r*.73,0),p+Pt(0,r),p-Pt(r*.73,0),c);
    }
};
const Col ink=Color(0x161525),night=Color(0x232039),steel=Color(0x39334e),gold=Color(0xffc775),sun=Color(0xffebb2),
    fog=Color(0xbab5ca),paper=Color(0xfff5de),coral=Color(0xff8663),aqua=Color(0x70e2d5),wine=Color(0x90294c);
void Horizon(Pen& p,int gate,double t)
{
    const Col high=Color(gate==1?0x503a65:gate==2?0x2b3c71:0x3d2043);
    const Col low=Color(gate==1?0xff9361:gate==2?0xc97591:0xd44452);
    const Col glow=Color(gate==1?0xffc676:gate==2?0xffac95:0xff985b);
    p.Sky(0,0,1440,350,high,low);
    p.Sky(0,340,1440,110,low,Color(0x883956));
    const Pt center(716,245);
    for(int n=0;n<4;n++)p.Ring(center,136+n*12,n==2?2:1,glow,76);
    p.Dot(center,128,glow,82);
    p.Dot(center,116,sun,82);
    if(gate>1)p.Dot(center+Pt(gate==2?35:0,-10),gate==2?98:104,high,82);
    for(int i=0;i<24;i++){
        const double a=.261799388*i;
        const Pt d=Pen::dir(a);
        p.Wire(center+d*130,center+d*(i%3==0?164:141),2,sun);
    }
    for(int i=0;i<45;i++){
        double x=13+(107*i+9*i*i)%1400,y=83+(19*i*i+73*i)%159;
        if(x>533&&x<897)continue;
        p.Star({x,y},3+1.2*std::sin(t*1.6+i*2),sun,0);
    }
    for(int j=0;j<15;j++){
        double x=(j*371+46)%1430,y=230+(j*29)%93;
        p.Face({x-117,y+3},{x,y-3},{x+93,y+4},glow);
    }
    for(int k=0;k<3;k++){
        const Col a=Color(k==0?0xc6686c:k==1?0x80405d:0x502d50);
        const Col b=Color(k==0?0xe48565:k==1?0x9e5365:0x623351);
        for(int j=0;j<13;++j){
            double x=j*134-70,h=232+56*k+(182+73*j+151*k)%72;
            p.Face({x-172,411},{x,h},{x+178,411},a);
            p.Face({x-172,411},{x,h},{x-13,411},b);
        }
    }
    for(int i=0;i<46;i++){
        const float x=i*33.3f;
        const float y=346+(37*i*i+31*i)%48;
        p.Block(x,y,32,419-y,night);
        if(i%3==1){
            p.Face({x-4,y},{x+17,y-39},{x+36,y},night);
            p.Wire({x+17,y-37},{x+17,y-61},2,night);
        }
        for(int j=0;j<3;j++)p.Block(x+6+j*8,y+7,3,6,gold);
    }
    for(float side:{0.f,1.f}){
        const float x=side*1440.f;
        const float d=1-2*side;
        for(int j=0;j<2;j++){
            const float u=x+d*(10+j*107);
            const float top=54+j*88;
            const float w=50-j*22;
            p.Block(u-w*.5f,top,w,410-top,night);
            p.Block(u-w*.5f+4,top,w*.22f,410-top,steel);
            p.Block(u-w*.85f,top,w*1.7f,17,night);
            p.Block(u-w*.68f,top+24,w*1.36f,4,night);
            p.Block(u-w*.71f,top+32,w*1.42f,3,night);
            p.Block(u-w*.56f,top+46,w*1.12f,3,gold);
        }
        p.Quad({x,54},{x+d*223,54},{x+d*148,145},{x,153},night);
        p.Wire({x,154},{x+d*146,146},4,gold);
        p.Wire({x+d*146,146},{x+d*235,53},4,gold);
        for(int j=0;j<5;j++){
            const Pt o(x+d*(40+19*j),178+(j%3)*17);
            p.Wire({o.X,144},o,1,gold);p.Gem(o,6,gold);
        }
    }
    p.Sky(0,407,1440,90,Color(0x56334b),ink);
    p.Block(0,405,1440,4,Color(0xce6973));
    for(int j=0;j<17;++j)p.Wire({j*96.,407},{(j-8)*130.+768,495},1,night);
    for(int j:{416,435,470})p.Block(0,j,1440,2,steel);
    for(int j=0;j<74;j++){
        double x=21+(j*439)%1403,y=373-std::fmod(t*12+31*j,185.);
        if(j%8==0)p.Star({x,y},5,sun);else p.Dot({x,y},1.35,gold,6);
    }
}

void Traveler(Pen& p,Pt o,bool seer,double t,bool selected)
{
    const Col cloth=Color(seer?0x136b78:0xb33248),hem=seer?aqua:gold,
        light=Color(seer?0x52b9b1:0xf56040),metal=Color(seer?0xb2ffdf:0xffd287);
    const double sway=std::sin(t*2.2+(seer?1:0))*2.5;
    const double scale=seer?.95:1.12;
    auto v=[&](double x,double y){return o+Pt(x,y)*scale;};
    p.Disk(o.X,o.Y,94,11,ink);
    if(selected){p.Disk(o.X,o.Y,96,13,hem);p.Disk(o.X,o.Y,90,10,ink);}
    for(int i:{-1,1}){
        const double x=i*20,y=i*36;
        p.Wire(v(x,-63),v(y,-6),20,ink);
        p.Wire(v(x,-61),v(y,-14),10,cloth);
        p.Wire(v(y-2,-7),v(y+16,-4),11,ink);
        p.Wire(v(y+1,-17),v(y+6,-18),7,hem);
    }
    const Pt tip=v(seer?60:101,seer?-193:-174);
    const Pt butt=v(seer?38:-31,seer?-3:-18);
    p.Wire(butt,tip,9,ink);p.Wire(butt,tip,4,metal);
    if(seer){
        p.Dot(tip,25,cloth);p.Ring(tip,21,4,metal);
        p.Ring(tip,17,2,ink);p.Star(tip,16,metal,t*.4);
        p.Gem(tip+Pt(0,-31),9,sun);
    }else{
        p.Face(tip+Pt(26,-42),tip+Pt(-25,7),tip+Pt(7,16),ink);
        p.Face(tip+Pt(23,-36),tip+Pt(-19,5),tip,metal);
        p.Face(tip+Pt(23,-36),tip+Pt(5,11),tip,light);
        p.Wire(tip+Pt(-20,3),tip+Pt(5,20),6,metal);
    }
    auto b=[&](double x,double y){return v(x,y+sway);};
    for(int i=0;i<2;i++){
        int h=-122+i*14;
        p.Quad(b(0,h),b(-61,h-14-i*4),b(-104-i*17,h-3-4*std::sin(t*2)),b(-42,h+7),cloth);
        p.Face(b(-44,h-8),b(-116,h-6),b(-76,h-12),light);
    }
    p.Quad(b(-27,-125),b(30,-118),v(39,-45),v(-74,-15),ink);
    p.Quad(b(-24,-123),b(6,-121),v(-8,-54),v(-69,-20),cloth);
    p.Face(b(-23,-120),v(-57,-35),v(-32,-52),light);
    p.Quad(b(4,-117),b(26,-109),v(33,-45),v(-15,-57),light);
    p.Quad(b(0,-111),b(21,-98),b(19,-73),b(-11,-82),ink);
    p.Wire(b(-19,-76),b(28,-72),7,metal);
    p.Gem(b(9,-75),7,cloth);
    p.Wire(b(0,-111),b(28,-84),21,ink);
    p.Wire(b(0,-111),b(28,-84),15,cloth);
    const Pt grip=seer?v(48,-95):v(27,-86);
    p.Wire(b(26,-85),grip,14,ink);p.Dot(grip,8,metal);
    p.Dot(b(-3,-111),14,metal);p.Dot(b(-3,-111),10,cloth);p.Star(b(-3,-111),8,paper);
    p.Dot(b(6,-145),34,ink);
    p.Quad(b(-23,-154),b(15,-179),b(35,-147),b(-29,-130),cloth);
    if(seer){
        p.Face(b(-28,-154),b(-21,-202),b(3,-162),ink);
        p.Face(b(-23,-164),b(-21,-189),b(-6,-162),hem);
        p.Face(b(3,-165),b(24,-194),b(29,-149),ink);
        p.Face(b(12,-166),b(22,-184),b(22,-159),hem);
    }else{
        p.Face(b(-24,-146),b(-42,-199),b(9,-164),ink);
        p.Face(b(-18,-154),b(-35,-192),b(1,-167),metal);
        p.Face(b(4,-157),b(4,-204),b(29,-154),metal);
        p.Wire(b(-23,-152),b(32,-158),7,light);
    }
    p.Face(b(-9,-153),b(34,-154),b(19,-118),metal);
    p.Face(b(17,-141),b(seer?48:59,-137),b(22,-123),metal);
    p.Face(b(-5,-151),b(34,-151),b(12,-135),ink);
    p.Wire(b(14,-144),b(25,-146),4,paper);
    p.Wire(b(-17,-122),b(22,-117),10,light);
    p.Gem(b(-17,-138),7,metal);
}

void Warden(Pen& p,Pt base,const Oath::State& s,double t)
{
    int g=s.gate;
    const Col body=Color(g==1?0x513557:g==2?0x22465e:0x701c43);
    const Col facet=Color(g==1?0x936087:g==2?0x337e96:0xc13c54);
    const Col edge=g==1?gold:g==2?aqua:coral;
    const Col eye=s.Rage()?coral:sun;
    p.Disk(base.X,base.Y+8,177,17,ink);
    if(g==2)base.Y+=std::sin(t*2)*4;
    auto a=[&](double x,double y){return base+Pt(x,y);};
    p.Ring(a(12,-156),109,5,edge,66);
    p.Ring(a(12,-156),118,2,edge,66);
    for(int i=0;i<16;i++){
        Pt d=Pen::dir(i*PI/8+t*.12);
        p.Gem(a(12,-156)+d*119,7,paper);
    }
    for(double sign:{-1.,1.}){
        auto f=[&](double x,double y){return a(x*sign,y);};
        if(g==2){
            for(int i=0;i<5;i++){
                double z=std::sin(.9*t)*7;
                p.Face(f(47,-123),f(246-17*i,-254+i*38+z),f(99,-75),ink);
                p.Face(f(54,-118),f(234-17*i,-242+i*38+z),f(120,-124+i*9),i%2?facet:body);
                p.Wire(f(131,-157+i*19),f(224-17*i,-236+i*38+z),4,edge);
            }
        }else{
            for(int i=0;i<3;i++){
                Pt knee=f(124+43*i,-64-23*i),foot=f(153+40*i,-1-i*7);
                p.Wire(f(56,-92+i*13),knee,26,ink);
                p.Wire(f(56,-92+i*13),knee,15,facet);
                p.Face(knee+Pt(-18,-5),knee+Pt(20,-6),foot,ink);
                p.Face(knee,knee+Pt(sign*17,-6),foot,edge);
                p.Dot(knee,16,ink);p.Gem(knee,12,edge);
            }
        }
        p.Quad(f(0,-195),f(121,-137),f(83,-42),f(0,-17),ink);
        p.Quad(f(5,-182),f(112,-135),f(75,-52),f(7,-27),body);
        p.Face(f(10,-169),f(109,-135),f(81,-108),facet);
        p.Wire(f(13,-75),f(83,-105),5,edge);
        p.Wire(f(12,-66),f(78,-93),2,gold);
        if(g==3){
            p.Face(f(8,-192),f(142,-270),f(100,-144),ink);
            p.Face(f(18,-189),f(124,-251),f(93,-157),edge);
            p.Face(f(30,-150),f(63,-267),f(95,-169),ink);
            p.Face(f(46,-169),f(64,-247),f(75,-174),gold);
        }else{
            p.Face(f(12,-184),f(141,-242),f(77,-125),ink);
            p.Face(f(33,-187),f(122,-226),f(77,-146),edge);
        }
        p.Quad(f(0,-198),f(80,-167),f(53,-115),f(0,-88),ink);
        p.Quad(f(3,-186),f(68,-162),f(49,-124),f(5,-98),facet);
        p.Face(f(5,-179),f(61,-157),f(7,-109),body);
        p.Face(f(4,-149),f(72,-175),f(17,-120),ink);
        p.Wire(f(18,-140),f(48,-154),7,eye);
        p.Face(f(22,-106),f(72,-142),f(45,-75),gold);
    }
    p.Gem(a(0,-188),27,ink);p.Gem(a(0,-188),18,gold);p.Gem(a(0,-188),10,body);
    p.Gem(a(0,-67),23,edge);p.Gem(a(0,-67),14,ink);p.Star(a(0,-67),9,sun);
    if(s.brand){p.Ring(a(0,-67),28,3,sun);p.Star(a(0,-67),19,sun,t*.5);}
}
void Header(Pen& p,const Oath::State& s,bool kit)
{
    p.Block(0,0,1440,62,ink);p.Block(0,61,1440,2,gold);
    p.Gem({39,31},15,gold);p.Gem({39,31},8,ink);
    p.Gem({57,31},8,aqua);p.Gem({22,31},8,coral);
    p.Flush();
    p.Label(82,31,27,kit?TEXT("AMBER COURT   /   YARD"):TEXT("AMBER COURT"),paper,324);
    p.Label(446,31,18,kit?TEXT("TRAINING"):TEXT("GATE  ")+D2(s.gate)+TEXT(" / 03"),gold,156);
    p.Label(629,31,18,TEXT("LV  ")+N(s.gate),paper,90);
    const int shownRound=s.round-((s.page==Oath::Broken||s.page==Oath::Sundown)&&s.foe>0?1:0);
    p.Label(756,31,18,TEXT("ROUND  ")+D2(shownRound),paper,143);
    p.Label(952,31,18,kit?TEXT("NO LIMIT"):TEXT("SUN LEFT  ")+D2(Oath::Turns-s.used),s.used>12?coral:paper,144);
    p.Label(1404,31,17,TEXT("H  Field guide      R  Restart"),fog,263,1);
}
void Status(Pen& p,const Oath::State& s,bool kit)
{
    auto hp=[&](int x,int w,const FString& name,int v,int total,Col inkC){
        p.Rect(x,79,w,66,ink);p.Rect(x,79,4,66,inkC);
        p.Label(x+18,103,21,name,inkC,w-104);p.Label(x+w-16,103,18,N(v)+TEXT(" / ")+N(total),paper,85,1);
        p.Rect(x+18,124,w-34,7,steel);p.Rect(x+18,124,(w-34)*float(v)/total,7,inkC);
    };
    hp(32,225,TEXT("IBIS"),s.ibis,s.MaxI(),gold);
    hp(269,225,TEXT("LUNE"),s.lune,s.MaxL(),aqua);
    hp(939,469,kit?TEXT("TRAINING SHELL"):s.gate==1?TEXT("THE SCARAB"):s.gate==2?TEXT("NIGHT HERON"):TEXT("SOLAR REGENT"),s.foe,Oath::FoeMax(s.gate),coral);
    auto v=s.Intent();
    if(s.page==Oath::Tactics){
        p.Rect(516,80,401,65,ink);
        p.Label(716,99,15,kit?TEXT("PASSIVE TARGET"):s.Rage()?TEXT("ENRAGED   /   NEXT STRIKE"):TEXT("FOE INTENT"),s.Rage()?coral:gold,370,.5);
        FString a=TEXT("Ibis  ")+N(-v.ibis)+TEXT("     Lune  ")+N(-v.lune);
        if(v.curse)a+=TEXT("     +  Hex");
        p.Label(716,126,21,kit?TEXT("Rewards & damage off"):a,paper,366,.5);
        if(s.burn){p.Rect(32,153,238,28,wine);p.Label(151,167,16,TEXT("HEX   -3 both after orders"),paper,218,.5);}
        if(s.brand){p.Rect(639,153,154,28,night);p.Label(716,167,16,TEXT("MARKED   +6"),gold,141,.5);}
    }
}
void Card(Pen& p,int x,int y,const FString& k,const FString& title,const FString& detail,const FString& cost,Col tone,bool chosen,bool blocked)
{
    const Col bg=chosen?tone:night,fg=chosen?ink:blocked?fog:paper;
    p.Rect(x,y,473,53,bg);
    p.Rect(x+10,y+9,37,35,chosen?ink:steel);
    p.Label(x+28,y+26,23,k,tone,26,.5);
    p.Label(x+62,y+26,22,title,fg,105);
    p.Label(x+175,y+26,17,detail,chosen?night:fog,217);
    p.Label(x+457,y+26,18,cost,chosen?ink:blocked?coral:tone,58,1);
}
void Combat(Pen& p,const Oath::State& s,bool kit)
{
    const int x=32,u=520;
    p.Label(x,536,18,TEXT("01    IBIS    /    SUN LANCER"),gold,435);
    p.Label(u,536,18,TEXT("02    LUNE    /    TIDE SAGE"),aqua,431);
    int blade=s.first==1?3:0;
    int mark=s.brand?6:0;
    Card(p,x,559,TEXT("Q"),TEXT("Pierce"),N(6+blade+mark)+TEXT(" damage"),TEXT("+1"),gold,s.left==1,false);
    Card(p,x,619,TEXT("W"),TEXT("Guard"),kit?TEXT("2 damage"):TEXT("2 hit, block 12 / 10"),TEXT("+1"),gold,s.left==2,false);
    Card(p,x,679,TEXT("E"),TEXT("Rend"),N(13+blade+mark)+(kit?TEXT(" damage"):TEXT(" hit, 2 cracks")),TEXT("-2"),gold,s.left==3,s.light<2);
    Card(p,u,559,TEXT("A"),TEXT("Mark"),kit?TEXT("3 damage"):TEXT("3 hit, prime +6 next"),TEXT("+1"),aqua,s.right==1,false);
    Card(p,u,619,TEXT("S"),TEXT("Mend"),kit?TEXT("Rehearse cooldown"):s.second==2?TEXT("11 each, cleanse, +1"):TEXT("8 each, cleanse"),s.cool?TEXT("REST"):TEXT("-2"),aqua,s.right==2,s.cool||s.light<2);
    Card(p,u,679,TEXT("D"),TEXT("Chime"),kit?TEXT("6 damage"):s.second==1?TEXT("11 hit, 3 cracks"):TEXT("6 hit, 2 cracks"),TEXT("-2"),aqua,s.right==3,s.light<2);
    const int l=1009;
    p.Rect(l,522,399,210,night);
    p.Label(l+18,548,17,TEXT("LIGHT"),paper,105);
    p.Label(l+18,581,17,TEXT("CRACKS"),paper,110);
    for(int i=0;i<Oath::EnergyMax;i++)p.Rect(l+136+i*49,541,43,14,i<s.light?gold:steel);
    if(kit)p.Label(l+136,581,16,TEXT("Training only"),fog,190);
    else for(int i=0;i<Oath::BreakMax(s.gate);i++)p.Rect(l+136+i*49,574,43,14,i<s.fracture?coral:steel);
    p.Rect(l+18,605,362,1,steel);
    FString a,b;
    Col c=paper;
    if(!s.Error()){
        auto next=s;next.Key('X');
        c=next.page==Oath::Broken||next.page==Oath::Sundown?coral:aqua;
        a=next.page==Oath::Broken?TEXT("Oath will break"):next.page==Oath::Sundown?TEXT("Sun will set"):next.page==Oath::Saved?TEXT("Victory"):next.page==Oath::Altar?TEXT("Gate will fall"):next.stop?TEXT("Interrupt"):TEXT("Forecast");
        a+=TEXT("    /    Hit ")+N(next.dealt);
        b=TEXT("Ibis ")+Sign(next.ibis-s.ibis)+TEXT("    Lune ")+Sign(next.lune-s.lune)+TEXT("    Light ")+N(next.light);
    }else if(s.Error()==Oath::NeedLight||s.Error()==Oath::Resting){
        a=s.Error()==Oath::NeedLight?TEXT("Not enough light"):TEXT("Mend is resting");b=TEXT("Change orders or clear both");c=coral;
    }else{
        a=s.notice?TEXT("Choose both heroes"):TEXT("Choose a skill for each");
        b=s.left?TEXT("Lune   /   A, S or D"):s.right?TEXT("Ibis   /   Q, W or E"):TEXT("Select in either order");
        if(s.notice)c=coral;
    }
    p.Label(l+18,632,22,a,c,362);p.Label(l+18,665,17,b,fog,362);
    p.Rect(l+18,690,362,30,s.Error()?steel:gold);
    p.Label(l+199,705,17,TEXT("ENTER    /    Resolve orders"),s.Error()?fog:ink,344,.5);
    p.Label(32,771,17,TEXT("Backspace   Clear both"),fog,244);
    p.Label(340,771,17,s.first==1?TEXT("Sword  +3 power"):s.first==2?TEXT("Shell  +2 guard"):TEXT("Relic I    /    Unbound"),s.first?gold:fog,220);
    p.Label(610,771,17,s.second==1?TEXT("Comet  +5 chime"):s.second==2?TEXT("Spring  +3 mend"):TEXT("Relic II   /    Unbound"),s.second?aqua:fog,235);
    p.Label(1408,771,17,TEXT("Pay costs before gains     /     H  Rules     /     Esc  Quit"),fog,510,1);
}
void Story(Pen& p,const Oath::State& s,bool kit)
{
    if(s.page==Oath::Altar){
        bool first=s.gate==1;
        p.Label(38,561,19,TEXT("GATE CLEARED    /    CHOOSE A RELIC"),gold,540);
        p.Label(38,625,49,TEXT("Level ")+N(s.gate)+TEXT("   >   ")+N(s.gate+1),paper,408);
        p.Label(38,687,19,TEXT("Both gain 3 max HP and heal 9."),fog,416);
        p.Label(38,719,19,TEXT("Carry your wounds. Recover 2 light."),fog,420);
        for(int i:{0,1}){
            int X=540+i*437;
            p.Rect(X,552,417,192,night);
            const Col tone=i==0?gold:aqua;
            p.Rect(X,552,417,4,tone);
            p.Label(X+26,594,18,i==0?TEXT("1    /    POWER"):TEXT("2    /    ENDURANCE"),tone);
            p.Label(X+26,643,32,first?(i==0?TEXT("Glass blade"):TEXT("Pearl shell")):(i==0?TEXT("Comet bell"):TEXT("Deep spring")),paper,368);
            p.Label(X+26,699,18,first?(i==0?TEXT("Pierce and Rend deal +3."):TEXT("Block 2 per hero on every strike.")):(i==0?TEXT("Chime deals +5 and cracks +1."):TEXT("Mend heals +3 and returns 1 light.")),fog,368);
        }
        p.Label(1380,778,17,TEXT("Press 1 or 2 to continue"),paper,388,1);return;
    }
    const bool title=s.page==Oath::Map;
    const bool won=s.page==Oath::Saved;
    Col accent=title?gold:won?aqua:coral;
    p.Label(44,552,18,title?TEXT("A TACTICAL RPG   /   THREE GATES"):won?TEXT("THE SUN IS YOURS"):TEXT("THE DESERT REMEMBERS"),accent,754);
    p.Label(40,617,52,title?(kit?TEXT("Practice yard"):TEXT("The twin oath")):won?TEXT("Dawn restored"):s.page==Oath::Broken?TEXT("Oath broken"):TEXT("Sunset"),paper,715);
    p.Label(44,683,22,title?(kit?TEXT("Try planning two orders and spending light."):TEXT("Defeat three wardens before the last light fades.")):won?TEXT("Both keepers survived the Solar Regent."):s.page==Oath::Broken?TEXT("A keeper fell. Watch for hexes and guard both."):TEXT("The sixteenth turn is over. Strike sooner."),paper,795);
    p.Label(44,729,19,title?(kit?TEXT("The shell resets. No damage or progression."):TEXT("Keep both alive. Win within 16 turns. Plan first, then commit.")):TEXT("Turns  ")+N(s.used)+TEXT("     Interrupts  ")+N(s.stuns)+TEXT("     Score  ")+N(s.Score()),fog,780);
    p.Rect(907,559,469,82,accent);
    p.Label(1141,600,27,title?TEXT("ENTER    /    Begin"):TEXT("R    /    Return to title"),ink,427,.5);
    p.Label(1141,685,19,TEXT("H    Field guide                    Esc    Quit"),fog,420,.5);
    p.Label(1141,733,17,TEXT("SINGLE PLAYER      /      TURN BASED"),accent,420,.5);
}
void Guide(Pen& p)
{
    p.Rect(0,63,1440,747,night);
    p.Rect(88,78,1264,668,ink);p.Rect(88,78,1264,5,gold);
    p.Label(135,135,36,TEXT("Field guide"),paper);
    p.Label(1303,135,19,TEXT("H    /    Return"),gold,250,1);
    struct Tip{const TCHAR* title;const TCHAR* body;};
    const Tip notes[]={
        {TEXT("01   PLAN"),TEXT("Enter starts. Pick Q/W/E for Ibis and A/S/D for Lune. Edit freely. Enter commits once.")},
        {TEXT("02   LIGHT"),TEXT("Costs are paid together before gains. Maximum 5. Read the exact forecast before you commit.")},
        {TEXT("03   SURVIVE"),TEXT("The first number is Ibis, then Lune. If either falls, the oath breaks. Guard blocks 12 and 10.")},
        {TEXT("04   HEX"),TEXT("Hex deals 3 to each next turn, even on an interrupt. Mend clears it and rests for one turn.")},
        {TEXT("05   MARK"),TEXT("A marks for one turn. Next Pierce or Rend deals +6. A again refreshes the mark.")},
        {TEXT("06   INTERRUPT"),TEXT("Fill cracks to cancel the current strike and its new hex. Excess cracks are lost.")},
        {TEXT("07   RAGE"),TEXT("At half HP or less, each nonzero strike gains 3. The warning is fixed when orders are chosen.")},
        {TEXT("08   ASCEND"),TEXT("Kills cancel all harm. Choose a relic with 1/2. Defeat the third warden by turn 16 inclusive.")},
        {TEXT("09   SCORE"),TEXT("Win for 100 plus HP and light remaining, 5 per interrupt and 3 per unused turn.")}};
    for(int j=0;j<9;++j){
        const int y=181+59*j;p.Rect(135,y,1168,1,steel);
        p.Label(135,y+29,18,notes[j].title,gold,211);p.Label(383,y+29,19,notes[j].body,paper,909);
    }
    p.Label(720,777,17,TEXT("Orders are frozen while this guide is open."),fog,1040,.5);
}
}
void AOathScreen::DrawHUD()
{
    Super::DrawHUD();
    auto* k=Cast<AOathKeeper>(GetOwningPlayerController());
    if(!Canvas||!k||Canvas->SizeX<=0||Canvas->SizeY<=0)return;
    Unit=FMath::Min(Canvas->SizeX/1440.f,Canvas->SizeY/810.f);
    Left=(Canvas->SizeX-1440*Unit)*.5f;Top=(Canvas->SizeY-810*Unit)*.5f;
    using namespace Fresco;
    Pen p(*this,Canvas);
    const auto& s=k->Party;
    const bool kit=AOathKeeper::Yard;
    double t=k->Review?0:FPlatformTime::Seconds();
    const double hit=k->Review?0:FMath::Clamp(1.-(t-k->LastTurn)*3.,0.,1.);
    Horizon(p,s.gate,t);
    Traveler(p,{207,438},false,t,s.left!=0);
    Traveler(p,{435,421},true,t,s.right!=0);
    if(s.foe>0)Warden(p,{1111+hit*19,432},s,t);
    else{
        for(int j=0;j<10;++j)p.Star({960.+j*32,214.+(j*47)%168},7+j%3,gold,t);
        p.Ring({1110,311},80,4,gold);p.Ring({1110,311},69,1,paper);p.Gem({1110,311},58,ink);p.Gem({1110,311},41,gold);p.Gem({1110,311},21,sun);
    }
    if(hit>0&&s.dealt){p.Wire({989,379},{992+hit*244,368-hit*147},6*hit,paper);p.Star({1110,311},67*hit,sun,t);}
    p.Block(0,454,1440,356,ink);p.Block(0,454,1440,45,night);
    Header(p,s,kit);
    if(s.page!=Oath::Map)Status(p,s,kit);
    FString log=kit?TEXT("PRACTICE    /    Test the controls. H shows the full game rules."):TEXT("THE AMBER ROAD    /    The sun has sixteen beats left. Bring it back to the court.");
    if(s.dealt)log=TEXT("Hit ")+N(s.dealt)+TEXT("       /       Healed ")+N(s.healed)+TEXT("       /       Ibis ")+N(-s.hurtI)+TEXT("       /       Lune ")+N(-s.hurtL)+(s.stop?TEXT("       /       INTERRUPTED"):s.foe==0?TEXT("       /       FOE DEFEATED"):TEXT(""));
    else if(!kit&&s.page==Oath::Tactics)log=TEXT("GATE  ")+N(s.gate)+TEXT("       /       Read the foe intent and plan both orders. No time passes while you choose.");
    p.Label(720,476,18,log,s.stop?aqua:paper,1355,.5);
    if(s.page==Oath::Tactics)Combat(p,s,kit);
    else Story(p,s,kit);
    if(s.guide)Guide(p);
    if(Left>0){DrawRect(ink,0,0,Left,Canvas->SizeY);DrawRect(ink,Canvas->SizeX-Left,0,Left,Canvas->SizeY);}
    if(Top>0){DrawRect(ink,0,0,Canvas->SizeX,Top);DrawRect(ink,0,Canvas->SizeY-Top,Canvas->SizeX,Top);}
    k->ReviewStep();
}

