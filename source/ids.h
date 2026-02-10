#pragma once

namespace EchoVST3 {
    enum ParameterIDs {
        kMixId = 0,
        kEchoTimeId = 1,
        kFeedbackId = 2,
        kModeId = 3
    };
    
    const int kMaxDelayMs = 2000;
    const int kNumChannels = 2;
}
