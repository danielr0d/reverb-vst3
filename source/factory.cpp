#include "processor.h"
#include "controller.h"
#include "public.sdk/source/main/pluginfactory.h"

using namespace EchoVST3;

static const Steinberg::FUID processorUID(0x1234ABCDu, 0x56789EF0u, 0x11223344u, 0x55667788u);
static const Steinberg::FUID controllerUID(0x1234ABCDu, 0x56789EF0u, 0x11223344u, 0x55667789u);

BEGIN_FACTORY_DEF("kptan", "https://kptan.com", "support@kptan.com")

DEF_CLASS2(INLINE_UID_FROM_FUID(processorUID), 
    Steinberg::PClassInfo::kManyInstances,
    "Audio Module Class",
    "Echo VST3",
    Steinberg::Vst::kDistributable,
    "Fx|Delay",
    "1.0.0",
    "1.0.0",
    Processor::createInstance)

DEF_CLASS2(INLINE_UID_FROM_FUID(controllerUID),
    Steinberg::PClassInfo::kManyInstances,
    "Component Controller Class",
    "Echo VST3 Controller",
    0,
    "",
    "1.0.0",
    "1.0.0",
    Controller::createInstance)

END_FACTORY

