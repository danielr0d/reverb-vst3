#include "controller.h"

using namespace Steinberg;
using namespace Steinberg::Vst;

namespace EchoVST3 {

tresult PLUGIN_API Controller::initialize(FUnknown* context) {
    tresult result = EditController::initialize(context);
    if (result != kResultOk)
        return result;

    parameters.addParameter(STR16("Mix"), STR16("%"), 0, 0.5, 
        ParameterInfo::kCanAutomate, kMixId);
    
    parameters.addParameter(STR16("Echo Time"), STR16("ms"), 0, 0.5, 
        ParameterInfo::kCanAutomate, kEchoTimeId);
    
    parameters.addParameter(STR16("Feedback"), STR16("%"), 0, 0.5, 
        ParameterInfo::kCanAutomate, kFeedbackId);
    
    parameters.addParameter(STR16("Mode"), STR16(""), 0, 0.0, 
        ParameterInfo::kCanAutomate | ParameterInfo::kIsList, kModeId);

    return kResultOk;
}

}
