#pragma once
#include "Space.h"

// Damped rotations excited by random collisions. With no input the modes die away.
struct Dust {
    struct Mode {
        double x=0,y=0,c=0,s=0,drive=0;
        void tune(double hz,double width,double fs) {
            double loss=std::min(.65,width*tau/fs);
            double a=tau*std::clamp(hz,16.,.44*fs)/fs;
            c=(1-loss)*std::cos(a);s=(1-loss)*std::sin(a);
            drive=std::sqrt(loss*(2-loss));
        }
        double run(double input) {
            double u=c*x-s*y+drive*input;
            y=s*x+c*y;x=u;
            return y;
        }
    };
    struct Profile {double width,colour,ratio,impact,drag,drift;};
    static constexpr Profile profiles[]={
        {3.8,.22,1.52,.04,1100,.07}, // house
        {2.1,.72,2.14,.20,3100,.18}, // fibre
        {6.5,.18,.51,.86,1400,.04}, // counter
        {12,.32,1.27,.68,4800,.12}, // sand
        {1.5,.48,2.,.02,1200,.09}, // pollen
        {.8,.95,3.37,.78,9600,.02}, // metal
        {9,.21,.53,.15,480,.22}, // ash
        {1.,.79,4.,.23,5400,.05}, // stars
        {7,.57,2.61,.12,3600,.27}, // snow
        {5,.62,1.61,.64,1850,.08}, // sawdust
        {4,.11,.5,.015,380,.03}, // flour
        {1.7,.58,2.,.31,2200,.19} // magnetic
    };
    Mode low,mid,high;
    double fog=0,previous=0,hit=0,pan=0,wander=0,drift=0,held=0;
    int clock=0;
    void play(const auto& v,const auto& p,double fs,double t,double n,double hz,
              int index,double& l,double& r) {
        const auto& m=profiles[index];
        held+=((v.goal>0?1.:0.)-held)*8/fs;
        double force=p[12];
        double speed=(.17+p[3])*(.45+force);
        double bond=p[1]*held;
        if(--clock<=0) {
            clock=32;
            wander+=(n-wander)*.11;
            drift=std::sin(t*speed*2+v.drift*6);
            double loose=(1-bond)*m.drift*(wander*3+drift)*force;
            double f=hz*std::exp2(loose);
            double spread=(1-p[9]*held);
            double width=m.width*(.29+1.6*(1-p[2])+spread*spread*18);
            double ratio=m.ratio;
            if(index==11) ratio=1+std::round(3*(.5+.5*drift));
            // Keep a pitch centre under the wind even for coarse, short-lived grains.
            low.tune(f,std::min(width,1.3+f*(.005+.22*spread*spread)),fs);
            mid.tune(f*ratio,width*1.65,fs);
            high.tune(f*(ratio+1.17-.17*bond),width*3,fs);
        }
        double density=(9+280*p[3])*(1.3-p[11])*(1.1+.83*force*drift);
        if(n< -1+2*density/fs) {
            hit=1;
            pan=std::sin(t*129+v.drift*7);
        }
        hit-=hit*(23+360*(1-p[2])*(1-p[11]))/fs;
        fog+=(n-fog)*std::min(.85,m.drag*(1.65-p[11])/fs);
        double collision=m.impact*p[5]*hit;
        double rough=(n-previous)*.5;
        previous=n;
        double source=fog*p[0]*(.38+.48*held)+collision*(fog+p[10]*rough);
        if(index==1) source+=.22*p[0]*std::tanh(7*fog)*rough;
        if(index==8) source+=.12*p[0]*rough;
        if(index==2) source+=collision*std::pow(hit,18)*n;
        if(index==9) source*=.25+1.65*hit;
        double base=low.run(source), body=mid.run(source), edge=high.run(source);
        double brightness=m.colour*(.28+1.16*p[10]);
        double tonal=.57*base+brightness*(.44*body+.32*p[10]*edge);
        double grains=collision*(.4*fog+.27*p[10]*n);
        double air=(.08+.54*(1-held)+.27*(1-p[9]))*fog*p[0];
        // Different excitation and radiation patterns, not just transposed bells.
        switch(index) {
            case 0: tonal*=.72+.24*drift; air+=.23*fog*p[0]; break;
            case 1: tonal+=.28*body*std::tanh(7*base); break;
            case 2: grains+=.55*collision*std::pow(hit,14)*n; tonal=.22*base+.46*body; break;
            case 3: grains+=.38*collision*rough; tonal*=.41+.36*hit; break;
            case 4: tonal=.48*base+(.41+.24*drift)*body+.14*edge; break;
            case 5: tonal=.31*base+.53*body+.41*edge; break;
            case 6: tonal=.27*base+.59*body; air+=.29*fog*p[0]; break;
            case 7: tonal=.27*base+(.37+.2*drift)*body+.33*edge; break;
            case 8: air+=.42*p[0]*(fog+.09*rough); tonal=.18*base+.31*body; break;
            case 9: tonal*=.28+hit; grains+=.37*collision*fog; break;
            case 10: tonal=.28*base+.47*body; air+=.44*p[0]*fog; break;
            case 11: tonal=.42*base+.48*body+.25*edge*drift; break;
        }
        double position=.6*v.pan+.33*force*drift;
        double level=v.amp*p[8];
        l+=level*((tonal+air)*(1-position)+grains*(1-pan));
        r+=level*((tonal+air)*(1+position)+grains*(1+pan));
    }
};
