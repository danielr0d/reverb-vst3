#include "processor.h"
#include "base/source/fstreamer.h"
#include "pluginterfaces/vst/ivstparameterchanges.h"
#include <algorithm>

namespace EchoVST3 {

Processor::Processor() {
    setControllerClass(FUID(0x1234ABCD, 0x56789EF0, 0x11223344, 0x55667789));
}

Processor::~Processor() {
}

tresult PLUGIN_API Processor::initialize(FUnknown* context) {
    tresult result = AudioEffect::initialize(context);
    if (result != kResultOk)
        return result;

    addAudioInput(STR16("Audio Input"), SpeakerArr::kStereo);
    addAudioOutput(STR16("Audio Output"), SpeakerArr::kStereo);

    // Initialize delay buffer with a default size
    updateDelayBufferSize();

    return kResultOk;
}

tresult PLUGIN_API Processor::terminate() {
    return AudioEffect::terminate();
}

void Processor::updateDelayBufferSize() {
    int32_t delaySamples = (int32_t)(echoTime * kMaxDelayMs * processSetup.sampleRate / 1000.0f);
    delaySamples = std::max(1, std::min(delaySamples, (int32_t)(kMaxDelayMs * processSetup.sampleRate / 1000.0f)));

    if ((int32_t)delayBuffer.L.size() != delaySamples) {
        delayBuffer.L.resize(delaySamples, 0.f);
        delayBuffer.R.resize(delaySamples, 0.f);
        delayBuffer.writePos = 0;
    }
    delayBuffer.sampleRate = processSetup.sampleRate;
}

void Processor::processStereoWide(float* inL, float* inR, float* outL, float* outR, int32_t numSamples) {
    int32_t bufferSize = (int32_t)delayBuffer.L.size();
    
    if (bufferSize <= 0) {
        // Safety check: if buffer not initialized, just copy input to output
        std::memcpy(outL, inL, numSamples * sizeof(float));
        std::memcpy(outR, inR, numSamples * sizeof(float));
        return;
    }
    
    for (int32_t i = 0; i < numSamples; ++i) {
        float delayedL = delayBuffer.L[delayBuffer.writePos];
        float delayedR = delayBuffer.R[delayBuffer.writePos];
        
        outL[i] = inL[i] * (1.f - mix) + delayedL * mix;
        outR[i] = inR[i] * (1.f - mix) + delayedR * mix;
        
        float feedbackL = delayedL * feedback;
        float feedbackR = delayedR * feedback;
        
        delayBuffer.L[delayBuffer.writePos] = inL[i] + feedbackL;
        delayBuffer.R[delayBuffer.writePos] = inR[i] + feedbackR;
        
        delayBuffer.writePos = (delayBuffer.writePos + 1) % bufferSize;
    }
}

void Processor::processPingPong(float* inL, float* inR, float* outL, float* outR, int32_t numSamples) {
    int32_t bufferSize = (int32_t)delayBuffer.L.size();
    
    if (bufferSize <= 0) {
        // Safety check: if buffer not initialized, just copy input to output
        std::memcpy(outL, inL, numSamples * sizeof(float));
        std::memcpy(outR, inR, numSamples * sizeof(float));
        return;
    }
    
    for (int32_t i = 0; i < numSamples; ++i) {
        float delayedL = delayBuffer.L[delayBuffer.writePos];
        float delayedR = delayBuffer.R[delayBuffer.writePos];
        
        outL[i] = inL[i] * (1.f - mix) + delayedL * mix;
        outR[i] = inR[i] * (1.f - mix) + delayedR * mix;
        
        float feedbackL = delayedL * feedback;
        float feedbackR = delayedR * feedback;
        
        delayBuffer.L[delayBuffer.writePos] = inL[i] + feedbackR;
        delayBuffer.R[delayBuffer.writePos] = inR[i] + feedbackL;
        
        delayBuffer.writePos = (delayBuffer.writePos + 1) % bufferSize;
    }
}

tresult PLUGIN_API Processor::process(ProcessData& data) {
    if (data.inputParameterChanges) {
        int32_t paramCount = data.inputParameterChanges->getParameterCount();
        for (int32_t i = 0; i < paramCount; ++i) {
            IParamValueQueue* paramQueue = data.inputParameterChanges->getParameterData(i);
            if (paramQueue) {
                int32_t sampleOffset = 0;
                ParamValue value = 0;
                
                if (paramQueue->getPoint(paramQueue->getPointCount() - 1, sampleOffset, value) == kResultOk) {
                    switch (paramQueue->getParameterId()) {
                        case kMixId:
                            mix = (float)value;
                            break;
                        case kEchoTimeId:
                            echoTime = (float)value;
                            updateDelayBufferSize();
                            break;
                        case kFeedbackId:
                            feedback = (float)value;
                            break;
                        case kModeId:
                            mode = (int32_t)(value * 1.f);
                            break;
                    }
                }
            }
        }
    }

    if (data.numInputs > 0 && data.numOutputs > 0 && data.numSamples > 0) {
        AudioBusBuffers& inBus = data.inputs[0];
        AudioBusBuffers& outBus = data.outputs[0];
        
        float* inL = (float*)inBus.channelBuffers32[0];
        float* inR = inBus.numChannels > 1 ? (float*)inBus.channelBuffers32[1] : inL;
        
        float* outL = (float*)outBus.channelBuffers32[0];
        float* outR = outBus.numChannels > 1 ? (float*)outBus.channelBuffers32[1] : outL;

        if (inL && outL) {
            if (mode == 0) {
                processStereoWide(inL, inR, outL, outR, data.numSamples);
            } else {
                processPingPong(inL, inR, outL, outR, data.numSamples);
            }
        }
    }

    return kResultOk;
}

tresult PLUGIN_API Processor::setState(IBStream* state) {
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
        updateDelayBufferSize();
        return kResultOk;
    }

    return kResultFalse;
}

tresult PLUGIN_API Processor::getState(IBStream* state) {
    if (!state)
        return kResultFalse;

    IBStreamer streamer(state, kLittleEndian);

    float params[4] = {mix, echoTime, feedback, (float)mode};
    if (streamer.writeFloat(params[0]) && 
        streamer.writeFloat(params[1]) && 
        streamer.writeFloat(params[2]) && 
        streamer.writeFloat(params[3])) {
        return kResultOk;
    }

    return kResultFalse;
}

}
