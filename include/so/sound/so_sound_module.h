#pragma once

#include <StaticAssert.h>
#include <mt/mt_vector.h>
#include <types.h>

// Split out of so_sound_module_impl.h so that its own unit can declare soSoundModule before the observer classes
// (the declaration order sets the vtable order in .data).
#ifdef SO_SOUND_MODULE_PURE
#define SO_SOUND_PURE = 0
#else
#define SO_SOUND_PURE
#endif

class soSoundModule {
public:
    class SoundIdList {
    public:
        SndID* sndIDs;
        u32 numSndIDs;
    };

    class SoundIdData {
    public:
        SoundIdList* soundIdLists;
        u32 numSoundIdLists;
    };

    // TODO: Verify params
    #ifdef SO_SOUND_MODULE_PURE
    virtual ~soSoundModule() { } // BYTES: weak copy right after the constructor (so_sound_module_impl unit)
#else
    virtual ~soSoundModule();
#endif
    virtual void update(Vec3f* pos) SO_SOUND_PURE;
    virtual void deactivate() SO_SOUND_PURE;
    virtual void activate(Vec3f* pos) SO_SOUND_PURE;
    virtual void setPos(Vec3f* pos, int) SO_SOUND_PURE;
    // HYPOTHESIS: bool spelling; both controls are tested against true by the
    // implementation (pitch scaling and selection of the default sound source).
    virtual int playSE(SndID sndId, bool, bool, int) SO_SOUND_PURE;
    virtual int playSENo3d(SndID sndId, bool) SO_SOUND_PURE;
    virtual int playSEPos(SndID sndId, Vec3f* pos, bool, bool, int) SO_SOUND_PURE;
    virtual int playStatusSE(SndID sndId, bool, int) SO_SOUND_PURE;
    virtual void stopStatusSE() SO_SOUND_PURE;
    virtual void setPlayHitSEFlag(bool) SO_SOUND_PURE;
    virtual bool getPlayHitSEFlag() SO_SOUND_PURE;
    virtual void playHitSE(float, void*) SO_SOUND_PURE;
    virtual void playDamageSE(u32 index1, u32 index2) SO_SOUND_PURE;
    virtual void setSEVol(int handle, float volume, int) SO_SOUND_PURE; // HYPOTHESIS: order from the argument evaluation in Ike Quick Draw.
    virtual float getSEVol(int) SO_SOUND_PURE;
    virtual void setSEPitch(float) SO_SOUND_PURE;
#if defined(FT_FIGHTER_FIELDS) || defined(SO_SOUND_SEPITCH_FLOAT)
    virtual void setSEPitch(u32, float) SO_SOUND_PURE; // HYPOTHESIS: the callers in Fighter load a float constant (lfs).
#else
    virtual void setSEPitch(u32, double) SO_SOUND_PURE;
#endif
    virtual float getSEPitch() SO_SOUND_PURE;
    virtual void stopSE(int, int) SO_SOUND_PURE;
    virtual void stopSEHandle(int, int) SO_SOUND_PURE;
    virtual void setSESpeed(int, float) SO_SOUND_PURE;
    virtual void playLandingSE() SO_SOUND_PURE;
    virtual void setSoundIdData(SoundIdData*) SO_SOUND_PURE;
    virtual SoundIdData* getSoundIdData() SO_SOUND_PURE;
    virtual void setFixGeneratorStatus() SO_SOUND_PURE;
    virtual void setCheckSoundGroup(int) SO_SOUND_PURE;
    virtual int getCheckSoundGroup() SO_SOUND_PURE;
    virtual bool isPlay(int) SO_SOUND_PURE;
};
static_assert(sizeof(soSoundModule) == 4, "Class is wrong size!");
