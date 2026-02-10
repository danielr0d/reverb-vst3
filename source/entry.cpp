#include "processor.h"
#include "controller.h"
#include "public.sdk/source/main/pluginfactory.h"

using namespace Steinberg;
using namespace Steinberg::Vst;

namespace EchoVST3 {

static const FUID processorUID(0x1234ABCDu, 0x56789EF0u, 0x11223344u, 0x55667788u);
static const FUID controllerUID(0x1234ABCDu, 0x56789EF0u, 0x11223344u, 0x55667789u);

}

BEGIN_FACTORY("EchoVST3", "https://echovy3.com", "support@echovy3.com", 0)

DEF_CLASS2(INLINE_UID_FROM_FUID(EchoVST3::processorUID),
    PClassInfo::kManyInstances,
    kVstAudioEffectClass,
    "Echo VST3",
    kDistributable,
    "Fx|Delay",
    "1.0.0",
    kVstVersionString,
    EchoVST3::Processor::createInstance)

DEF_CLASS2(INLINE_UID_FROM_FUID(EchoVST3::controllerUID),
    PClassInfo::kManyInstances,
    kVstComponentControllerClass,
    "Echo VST3 Controller",
    0,
    "",
    "1.0.0",
    kVstVersionString,
    EchoVST3::Controller::createInstance)

END_FACTORY
