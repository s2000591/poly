#include <JuceHeader.h>
#include "Engine.h"
#include "ui/PluginSurface.h"

class Instrument final : public juce::AudioProcessor {
    Engine engine;
    std::atomic<int> program{0};
    std::array<juce::RangedAudioParameter*,Scene::count> controls{};
public:
    Instrument():AudioProcessor(BusesProperties().withOutput("Out",juce::AudioChannelSet::stereo(),true)) {
        for(int i=0;i<Scene::count;i++) {
            if(i==7) controls[i]=new juce::AudioParameterChoice(juce::ParameterID{"Material",1},
                "Material",juce::StringArray{"House dust","Asbestos","Radioactive","Sand","Pollen","Metal","Ash","Stardust","Snow","Sawdust","Flour","Magnetic"},0);
            else controls[i]=new juce::AudioParameterFloat(juce::ParameterID{Scene::names[i],1},
                Scene::names[i],0.f,1.f,float(Scene::defaults[i]));
            addParameter(controls[i]);
        }
    }
    const juce::String getName() const override { return JucePlugin_Name; }
    void prepareToPlay(double fs,int) override { engine.prepare(fs); }
    void releaseResources() override {}
    bool isBusesLayoutSupported(const BusesLayout& b) const override {
        return b.getMainOutputChannelSet()==juce::AudioChannelSet::stereo();
    }
    void processBlock(juce::AudioBuffer<float>& out,juce::MidiBuffer& midi) override {
        juce::ScopedNoDenormals guard;
        for(int i=0;i<Scene::count;i++) engine.target[i]=controls[i]->getValue();
        int pos=0;
        auto fill=[&](int end) {
            for(;pos<end;pos++) {
                auto s=engine.tick();
                out.setSample(0,pos,s[0]); out.setSample(1,pos,s[1]);
            }
        };
        for(auto event:midi) {
            fill(std::min(event.samplePosition,out.getNumSamples()));
            auto m=event.getMessage();
            if(m.isNoteOn()) engine.on(m.getNoteNumber(),m.getFloatVelocity());
            else if(m.isNoteOff()) engine.off(m.getNoteNumber());
            else if(m.isAllNotesOff() || m.isAllSoundOff()) engine.off();
            else if(m.isPitchWheel()) engine.bend=(m.getPitchWheelValue()-8192)/4096.;
        }
        fill(out.getNumSamples());
        midi.clear();
    }
    bool acceptsMidi() const override {return true;}
    bool producesMidi() const override {return false;}
    bool isMidiEffect() const override {return false;}
    double getTailLengthSeconds() const override {return 26;}
    bool hasEditor() const override {return true;}
    // The host owns one PluginSurface. This child owns only Pöly's artwork
    // and controls. The 13 host parameters and program numbers stay unchanged.
    struct CloudPanel final:juce::Component,private juce::Timer {
        Instrument& synth;
        kh::ui::KitLook ink;
        kh::ui::ParameterPanel panel;
        juce::TextButton soft{"Particles"},storm,old{"Classic"};
        int selected=-1;
        float density=-1,spread=-1;
        explicit CloudPanel(Instrument& source):synth(source),panel(synth,ink){
            ink.apply(0);
            ink.s.background=0xff171625;ink.s.panel=0xff27263a;ink.s.accent=0xffffc08c;
            ink.setColour(juce::Slider::textBoxTextColourId,juce::Colour(ink.s.accent));
            setLookAndFeel(&ink);
            storm.setButtonText(synth.getProgramName(1));
            int i=0;
            for(auto* b:{&soft,&storm,&old}){
                addAndMakeVisible(*b);
                b->setColour(juce::TextButton::buttonOnColourId,juce::Colour(0xff82472f));
                b->setColour(juce::TextButton::textColourOnId,juce::Colours::white);
                b->onClick=[this,i]{synth.setCurrentProgram(i);timerCallback();};
                ++i;
            }
            addAndMakeVisible(panel);
            setSize(794,96+panel.heightNeeded());timerCallback();startTimerHz(12);
        }
        ~CloudPanel()override{stopTimer();setLookAndFeel(nullptr);}
        void timerCallback()override{
            if(!isVisible())return;
            int next=synth.getCurrentProgram();
            auto a=synth.controls[0]->getValue(),b=synth.controls[12]->getValue();
            if(selected==next&&density==a&&spread==b)return;
            selected=next;density=a;spread=b;
            int i=0;
            for(auto* button:{&soft,&storm,&old})button->setToggleState(i++==selected,juce::dontSendNotification);
            repaint(0,0,getWidth(),88);
        }
        void paint(juce::Graphics& g)override{
            g.fillAll(juce::Colour(ink.s.background));
            juce::Random random(117);
            for(int i=0;i<35+int(density*210);++i){
                float x=random.nextFloat(),y=(random.nextFloat()-0.5f)*(12+spread*54);
                float size=1+random.nextFloat()*2;
                g.setColour(juce::Colour(0xffffc08c).withAlpha(0.2f+random.nextFloat()*0.8f));
                g.fillEllipse(24+740*x,39+y+7*std::sin(x*14),size,size);
            }
        }
        void resized()override{
            int x=18;
            for(auto* button:{&soft,&storm,&old}){
                button->setBounds(x,50,128,32);x+=134;
            }
            panel.setBounds(10,88,getWidth()-20,panel.heightNeeded());
        }
    };
    juce::AudioProcessorEditor* createEditor()override{
        return new kh::ui::PluginSurface(*this,"vuohi.poly",[this]{return std::make_unique<CloudPanel>(*this);});
    }
    int getNumPrograms() override {return 3;}
    int getCurrentProgram() override {return program.load();}
    void setCurrentProgram(int which) override {
        if(which<0 || which>2) return;
        program=which;
        auto& preset=which==1?Scene::moly:which==2?Scene::classic:Scene::defaults;
        for(int i=0;i<Scene::count;i++) controls[i]->setValueNotifyingHost(float(preset[i]));
    }
    const juce::String getProgramName(int i) override {
        if(i==1) return juce::String::fromUTF8("P\303\266lym\303\266ly");
        return i==2?"Classic":"Particles";
    }
    void changeProgramName(int,const juce::String&) override {}
    void getStateInformation(juce::MemoryBlock& block) override {
        juce::MemoryOutputStream stream(block,false);
        for(auto* c:controls) stream.writeFloat(c->getValue());
        stream.writeInt(program.load());
    }
    void setStateInformation(const void* data,int bytes) override {
        if(bytes!=32 && bytes!=4*(Scene::count+1)) return;
        juce::MemoryInputStream stream(data,size_t(bytes),false);
        for(int i=0;i<Scene::count;i++) {
            float x=bytes==32 && i>=8 ? float(Scene::classic[i]) : stream.readFloat();
            if(bytes==32 && i==7) x=std::round(x*7.f)/11.f;
            controls[i]->setValueNotifyingHost(x);
        }
        program=bytes==32?2:juce::jlimit(0,2,stream.readInt());
    }
};
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter(){return new Instrument;}
