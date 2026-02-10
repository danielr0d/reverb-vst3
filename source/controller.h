#pragma once

#include "public.sdk/source/vst/vsteditcontroller.h"
#include "pluginterfaces/base/ibstream.h"
#include "ids.h"

using namespace Steinberg;
using namespace Steinberg::Vst;

namespace EchoVST3 {

class Controller : public EditController {
public:
    tresult PLUGIN_API initialize(FUnknown* context) SMTG_OVERRIDE;
    tresult PLUGIN_API setComponentState(IBStream* state) SMTG_OVERRIDE;

    static FUnknown* createInstance(void*) {
        return (IEditController*)new Controller();
    }

private:
    float mix = 0.5f;
    float echoTime = 0.5f;
    float feedback = 0.5f;
    int32_t mode = 0;
};

}
