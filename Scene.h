#pragma once
#include "Space.h"
struct Scene {
    static constexpr int count=8;
    inline static constexpr const char* names[]={"Cloud","Cohesion","Mass","Charge","Bloom","Collisions","Space","Material"};
    inline static constexpr std::array<double,count> defaults={.83,.77,.45,.58,.68,.76,.81,0};
    // Density, decay, spectral stretch, cloud, impulse, drift.
    struct Material {double density,decay,stretch,cloud,impulse,drift;};
    static constexpr Material bank[]={
        {.72,.72,1.,1.,.25,.17},   // household dust
        {1.1,.42,1.71,.56,.27,.54}, // fibres
        {1.53,2.7,1.36,.42,2.9,.27}, // imaginary radiation counter
        {2.7,2.1,.76,.35,1.55,.14}, // sand
        {.49,.31,1.,1.24,.04,.68}, // pollen
        {1.35,.49,2.41,.4,.65,.06}, // metal
        {.88,1.52,.51,.73,1.15,.42}, // ash
        {.65,.23,2.,.84,.12,.91} // stardust
    };
    Material mat=bank[0];
    Space room;
    double density=0,rate=0,fs=48000,hit=0,flash=0;
    void step(double t,double sr,const auto& p,double n) {
        fs=sr;
        auto m=bank[int(std::round(p[7]*7))];
        auto slew=[&](double& x,double dest){x+=(dest-x)*9/fs;};
        slew(mat.density,m.density); slew(mat.decay,m.decay);
        slew(mat.stretch,m.stretch); slew(mat.cloud,m.cloud);
        slew(mat.impulse,m.impulse); slew(mat.drift,m.drift);
        density=.51+.29*std::sin(.54*t)+.18*std::sin(.97*t);
        rate=mat.density*(2+29*density*p[3])/(.55+p[2]);
        if(n>1-2*rate/fs) {hit=1;flash=std::sin(t*192);}
        hit-=hit*(155-125*p[2])/fs;
    }
    void voice(auto& v,const auto& p,double t,double n,double& l,double& r) {
        // Each key carries an independent grain. Charge raises the collision rate.
        if(n< -1+2*rate/fs) {
            v.spark=1; v.scatter=std::sin(t*832+v.phase);
            int mode=1+int(std::abs(v.scatter)*5);
            v.detune=mat.stretch*mode+(1-p[1])*.63*std::sin(119*t);
            v.grain=0;
        }
        v.grain=std::fmod(v.grain+tau*v.freq*v.detune/fs,tau);
        v.spark-=v.spark*mat.decay*(31-28*p[2])/fs;
        double a=v.phase,b=v.companion;
        double cloud=mat.cloud*p[0]*(.26+.26*p[1])*(.6+.4*std::sin(.66*t+v.drift*3))*
            (std::sin(a+mat.drift*std::sin(t*.72+v.pan*6))+.33*std::sin(2*b)+.21*std::sin(3*a));
        double grain=p[5]*v.spark*(.48*std::sin(v.grain)+.12*std::sin(2*v.grain));
        l+=v.amp*(cloud*(1-v.pan)+grain*(1-v.scatter));
        r+=v.amp*(cloud*(1+v.pan)+grain*(1+v.scatter));
    }
    void environment(const auto& p,double,double,double,double n,double m,double& l,double& r,double env) {
        double dust=mat.impulse*.23*hit*p[5]*p[3]*env;
        l+=dust*n*(1-flash);r+=dust*m*(1+flash);
    }
    void space(double& l,double& r,double sr,const auto& p) {room.run(l,r,sr,p[6],.56,.86);}
};
