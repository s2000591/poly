#include "Engine.h"
#include <cassert>
int main() {
    for(double fs : {44100.,48000.,96000.}) {
        Engine e;
        e.prepare(fs);
        for(int i=0;i<500;i++) assert(e.tick()[0]==0);
        for(int material=0;material<12;material++) {
            e.target=Scene::defaults;
            e.target[7]=material/11.;
            e.on(52+material,.74);
            double sum=0;
            for(int i=0;i<fs*.18;i++) {
                auto sample=e.tick();
                sum+=std::abs(sample[0])+std::abs(sample[1]);
            }
            assert(e.scene.material==material && sum>1.);
            e.off();
        }
        e.prepare(fs);
        e.target=e.p=Scene::moly;
        e.on(60,.85);
        for(int i=0;i<fs*.25;i++) e.tick();
        assert(e.scene.material==3 && e.voices[0].dust.held>.8);
        e.off();
        for(int i=0;i<fs*.5;i++) e.tick();
        assert(e.voices[0].dust.held<.02);
        e.prepare(fs);
        for(int i=0;i<32;i++) e.on(30+i,1);
        e.target.fill(1);
        for(int i=0;i<fs;i++) {
            if(i%3000==0) e.target[0]=(i/3000%9)/8.;
            for(float x:e.tick()) assert(std::isfinite(x) && std::abs(x)<.89);
        }
        e.off();
        e.target[4]=0;
        for(int i=0;i<fs*8;i++) e.tick();
        for(float x:e.tick()) assert(std::abs(x)<.0001);
    }
}
