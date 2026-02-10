#pragma once

#include "public.sdk/source/vst/vsteditcontroller.h"
#include "ids.h"

using namespace Steinberg;
using namespace Steinberg::Vst;

namespace EchoVST3 {

class Controller : public EditController {
public:
    tresult PLUGIN_API initialize(FUnknown* context) SMTG_OVERRIDE;

    static FUnknown* createInstance(void*) {
        return (IEditController*)new Controller();
    }
};

}
