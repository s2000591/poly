#ifdef _WIN32
#include <io.h>
#include <fcntl.h>
#endif
#include "Engine.h"
#include <cstdio>
#include <cstdlib>
#include <string_view>
int main(int argc,char** argv) {
#ifdef _WIN32
    _setmode(_fileno(stdout),_O_BINARY);
#endif
    Engine e;
    e.prepare(48000);
    std::string_view mode=argc>1?argv[1]:"";
    bool demo=mode=="demo" || mode=="polymoly" || mode=="classic";
    if(mode=="polymoly") e.target=e.p=Scene::moly;
    if(mode=="classic") e.target=e.p=Scene::classic;
    if(demo && argc>2) e.p[7]=e.target[7]=std::clamp(std::atoi(argv[2]),0,11)/11.;
    if(!demo) for(int j=1;j<argc && j<=Scene::count;j++)
        e.p[j-1]=e.target[j-1]=std::clamp(std::atof(argv[j])/(j==8?11.:1.),0.,1.);
    for(int i=0;i<48000*45;i++) {
        if(demo) {
            constexpr int line[]={50,57,60,64,62,55,53,57};
            constexpr int harmony[][4]={{38,53,57,64},{34,53,57,60},{41,52,57,60},{36,55,62,64}};
            if(i<12*48000 && i%72000==0) {
                e.off(); e.on(line[i/72000],.82);
            }
            if(i>=12*48000 && i<36*48000 && i%(6*48000)==0) {
                e.off();
                for(int key:harmony[i/(6*48000)-2]) e.on(key,.72);
            }
        }
        if(!demo && i==0) for(int key:{38,57,64,65}) e.on(key,.76);
        if(i==48000*(demo?36:33)) e.off();
        auto s=e.tick();
        for(float& x:s) {
            if(!std::isfinite(x)) return 1;
            x*=std::min(1.,(48000*45-i)/96000.);
        }
        if(fwrite(s.data(),sizeof(float),2,stdout)!=2) return 2;
    }
}
