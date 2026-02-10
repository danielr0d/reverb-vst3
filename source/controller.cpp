#include "controller.h"
#include "base/source/fstreamer.h"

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

tresult PLUGIN_API Controller::setComponentState(IBStream* state) {
    if (!state)
        return kResultFalse;

    IBStreamer streamer(state, kLittleEndian);

    float params[4];
    if (streamer.readFloat(params[0]) && 
        streamer.readFloat(params[1]) && 
        streamer.readFloat(params[2]) && 
        streamer.readFloat(params[3])) {
        mix = params[0];
        echoTime = params[1];
        feedback = params[2];
        mode = (int32_t)params[3];
        
        // Update parameters in the UI
        setParamNormalized(kMixId, mix);
        setParamNormalized(kEchoTimeId, echoTime);
        setParamNormalized(kFeedbackId, feedback);
        setParamNormalized(kModeId, mode);
        
        return kResultOk;
    }

    return kResultFalse;
}

}
