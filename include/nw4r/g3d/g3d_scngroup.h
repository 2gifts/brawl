#pragma once

// Local BrawlHeaders shadow: ScnGroup derives from ScnObj (nw4r hierarchy), so game code can pass a group where a
// scene object is expected without a pointer cast.

#include <StaticAssert.h>
#include <nw4r/g3d/g3d_scnobj.h>
#include <types.h>

namespace nw4r {
namespace g3d {
class ScnGroup : public ScnObj {

public:
    // TODO
    virtual u32 IsDerivedFrom(int* unk1);
    virtual void G3dProc(int unk1, int unk2, int unk3);
    virtual ~ScnGroup();
    virtual void* GetTypeObj();
    virtual char* GetTypeName();
    virtual void ForEach();
#ifdef G3D_SCN_GROUP_SCN_OBJ_OPTION
    // The nw4r signature (opt-in, so the units that use the old declaration keep it).
    virtual bool SetScnObjOption(u32 option, u32 value);
#else
    virtual void SetScnObjOption();
#endif
    virtual int GetScnObjOption();
    virtual void GetValueForSortOpa();
    virtual void GetValueForSortXlu();
    virtual void CalcWorldMtx();
    virtual bool Insert(int sceneId, nw4r::g3d::ScnObj* scnObj);
    virtual void Remove(u32);
    virtual bool Remove(nw4r::g3d::ScnObj* obj);
    // 0xDC: first member after the ScnObj base
    char spacer2[0x8];
    int sceneItemsCount;

    u32 Size() const { return sceneItemsCount; }
    bool Empty() const { return Size() == 0; }
    // HYPOTHESIS: like the nw4r ScnGroup::PopBack (muProcMoviePlayer::init empties its group with it).
    void PopBack() {
        if (!Empty()) {
            Remove(Size() - 1);
        }
    }
#ifdef G3D_SCN_GROUP_CLEAR
    // As in the nw4r library (ogws g3d_scnobj.h).
    void Clear() {
        while (!Empty()) {
            PopBack();
        }
    }
#endif
};
}
}
// Size: 220
