// Local BrawlHeaders shadow: adds the static hit-stop frame helper that the Pikmin article calls.
#pragma once

#include <StaticAssert.h>
#include <types.h>
#include <so/anim/so_anim_cmd_event_presenter.h>

class soModuleAccesser;

class soStopModule {
public:
    virtual void setSpecialStop(u32 duration) = 0;
    virtual ~soStopModule();
    virtual void activate() = 0;
    virtual void end() = 0;
    virtual void setHitStop(float frame, int unk) = 0; // HYPOTHESIS: parameters (callers pass a frame count and 0); the callee is empty
    virtual void cancelHitStop() = 0;
    virtual void setOtherStop(u32 duration) = 0;
    virtual void cancelOtherStop() = 0;
    virtual void setLinkStop(u32 duration) = 0;
    virtual bool isStop() = 0;
    virtual bool isSpecialStop() = 0;
    virtual bool isHit() = 0;
    virtual bool isDamage() = 0;
    virtual void update() = 0;
    virtual s32 getHitStopFrame() = 0;
    virtual s32 getHitStopRealFrame() = 0;
    virtual void setHitStopFrame(u32 duration, bool allowSDI) = 0;
    virtual void setHitStopFrameFix(s32) = 0;
};
static_assert(sizeof(soStopModule) == 0x4, "Class is wrong size!");

// The hit stop counts m_hitStopRealFrame down, m_hitStopFrameFix holds the fixed hit-stop frames and m_otherStopFrame the
// frames of an "other" stop. The object stays stopped while any of the hit, other, link or special stops is active and the
// world is not paused; its link children and status module follow.
// HYPOTHESIS: the names of the flags and of m_otherStopFrame.
class soStopModuleImpl : public soStopModule, public soAnimCmdEventObserver {
    s32 m_hitStopRealFrame; // 0x10
    s32 m_hitStopFrameFix;  // 0x14
    s32 m_otherStopFrame;   // 0x18
    u8 m_isStop : 1;        // 0x1C
    u8 m_isHit : 1;
    u8 m_isDamage : 1;
    u8 m_isOtherStop : 1;
    u8 m_isLinkStop : 1;
    u8 m_isSpecialStop : 1;

    void updateStop(); // starts or ends the stop to match the active stop kinds
public:
    soModuleAccesser* m_moduleAccesser; // 0x20

    soStopModuleImpl(soModuleAccesser* acc);

    virtual void setSpecialStop(u32 duration);
    virtual ~soStopModuleImpl();
    virtual void activate();
    virtual void end();
    virtual void setHitStop(float frame, int unk) { }
    virtual void cancelHitStop();
    virtual void setOtherStop(u32 duration);
    virtual void cancelOtherStop();
    virtual void setLinkStop(u32 duration);
    virtual bool isStop() { return m_isStop != 0; }
    virtual bool isSpecialStop() { return m_isSpecialStop != 0; }
    virtual bool isHit() { return m_isHit != 0; }
    virtual bool isDamage() { return m_isDamage != 0; }
    virtual void update();
    virtual s32 getHitStopFrame();
    virtual s32 getHitStopRealFrame() { return m_hitStopRealFrame; }
    virtual void setHitStopFrame(u32 duration, bool allowSDI);
    virtual void setHitStopFrameFix(s32);

    virtual bool isObserv(char unk1);
    virtual bool notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, soAnimCmdEventS32 unk3);

    // HYPOTHESIS: hit-stop frames of a hit: power * mul + add, kept between the two bounds.
    static int calcHitStopFrame(float power, float mul, float add, float minFrame, float maxFrame);
};
static_assert(sizeof(soStopModuleImpl) == 0x24, "Class is wrong size!");
