#pragma once
#include <types.h>
// The capture module (soModuleAccesser slot captureModule): the slots the Enemy unit calls. Later slots are not needed here.
// HYPOTHESIS: the prefix mirrors soCatchModule (so/catch/so_catch_module.h); the Enemy constructor calls the fourth slot
// with (0, node, 0.0f) right after the catch module's setNodes. The other names come from what the Enemy's capture
// handlers (cutCapture, notifyEventCaptureStatus, notifyEventLink) do with them.
class StageObject;

class soCaptureModule {
public:
    virtual ~soCaptureModule();
    virtual void activate();
    virtual void deactivate();
    virtual void setNodes(int, int, float);
    virtual void initInfo();                          // 0x18
    virtual bool isCapture();                         // 0x1C
    virtual int getCatchTaskId();                     // 0x20
    virtual bool capture(int taskId, int node, bool); // 0x24
    virtual void unk28();
    virtual float getCatchPosY();                     // 0x2C
    virtual void captureCut(bool, bool constrained);  // 0x30
    virtual void unk34();
    virtual void unk38();
    virtual void unk3C();                             // link event 0xB (the capture ends)
    virtual bool isThrowCut();                        // 0x40
    virtual void unk44();
    virtual void cutConstraint();                     // 0x48
    virtual void throwCut(bool constrained);          // 0x4C
    // The name is soCaptureModuleNull's (check__19soCaptureModuleNullFv); the parameters are soCaptureModuleImpl's.
    // HYPOTHESIS: the parameter meanings. Asks the capture observers whether the target may capture this object (the
    // reaction flag is set when one accepts); refused while captured, while catching unless catching is ignored, and
    // through ground.
    virtual bool check(StageObject* target, int, int);
    virtual void unk54(int);                          // link event 0xA, (0) before the capture is cut
#ifdef SO_CAPTURE_MODULE_IMPL_FULL
    // BYTES: soCaptureModuleImpl's table (sora_melee data 0x7610) holds these right after unk54, before the presenter's
    // table, so the base declares them. Opt-in: soCaptureModuleNull declares other return types.
    virtual void setCatchNode(int node);
    virtual void setUpdatePos(bool updatePos);
    virtual bool isReaction();
    virtual int getMotionOffset();
    virtual void setIgnoreCatching(bool ignoreCatching);
    virtual bool isIgnoreCatching();
#endif
};
