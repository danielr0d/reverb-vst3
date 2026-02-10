#pragma once

#include "public.sdk/source/vst/vstaudioeffect.h"
#include "pluginterfaces/base/futils.h"
#include "pluginterfaces/base/ibstream.h"
#include "ids.h"
#include <vector>
#include <cstring>

using namespace Steinberg;
using namespace Steinberg::Vst;

namespace EchoVST3 {

class Processor : public AudioEffect {
public:
    Processor();
    virtual ~Processor();

    tresult PLUGIN_API initialize(FUnknown* context) SMTG_OVERRIDE;
    tresult PLUGIN_API terminate() SMTG_OVERRIDE;
    tresult PLUGIN_API process(ProcessData& data) SMTG_OVERRIDE;
    tresult PLUGIN_API setState(IBStream* state) SMTG_OVERRIDE;
    tresult PLUGIN_API getState(IBStream* state) SMTG_OVERRIDE;

    static FUnknown* createInstance(void*) {
        return (IAudioProcessor*)new Processor();
    }

private:
    struct DelayBuffer {
        std::vector<float> L;
        std::vector<float> R;
        int32_t writePos = 0;
        int32_t sampleRate = 44100;
    } delayBuffer;

    float mix = 0.5f;
    float echoTime = 0.5f;
    float feedback = 0.5f;
    int32_t mode = 0;

    void updateDelayBufferSize();
    void processStereoWide(float* inL, float* inR, float* outL, float* outR, int32_t numSamples);
    void processPingPong(float* inL, float* inR, float* outL, float* outR, int32_t numSamples);
};

}
