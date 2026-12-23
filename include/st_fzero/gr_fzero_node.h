#pragma once

// grFzeroNode on its own (from gr_fzero.h): gr_fzero.h includes it before grFzeroCar unless the unit wants the
// original's class order (GR_FZERO_CAR_FIRST: grFzeroCar first, see gr_fzero_car.cpp).
#include <st_fzero/gr_fzero.h>

// The machine (race track) node: the models of the 15 machines parked beside the course ("FZmachine01".."FZmachine15")
// which change animation with the course section (HYPOTHESIS name for most fields).
class grFzeroNode : public grFzero {
    u8* m_sceneWork;           // 0x158
    float* m_frameSceneWork;   // 0x15C
    float m_motionTimer;       // 0x160 frames since the current animation was started
    u8* m_stateWork;           // 0x164
    u8* m_motionWork;          // 0x168 published copy of the current animation
    u8 m_motionId;             // 0x16C
    Matrix* m_mtxWork;         // 0x170
    Matrix* m_mtxGimmickWork;  // 0x174
    u32 m_node[15];            // 0x178 "FZmachine01".."FZmachine15"
    u8 m_animId;               // 0x1B4 current animation (5 = none)
    float m_animFrames;        // 0x1B8 frame count of the current animation
    u8 unk1BC[5];

public:
    grFzeroNode(const char* taskName);
    virtual ~grFzeroNode();
    virtual void processAnim();
    virtual void update(float deltaFrame);
    virtual bool setNode();
    static grFzeroNode* create(int mdlIndex, const char* nodeName, const char* taskName);
    virtual void updateActive(float deltaFrame);
    virtual void updateCallBack(float deltaFrame);
    virtual void setMotion(u32 animId, bool loop, bool force, float* frameCount);
    virtual void setSceneWork(u8* sceneWork) { m_sceneWork = sceneWork; }
    virtual void setFrameSceneWork(float* frameSceneWork) { m_frameSceneWork = frameSceneWork; }
    virtual void setStateWork(u8* stateWork) { m_stateWork = stateWork; }
    virtual void setMtxWork(Matrix* mtxWork) { m_mtxWork = mtxWork; }
    virtual void setMtxGimmickWork(Matrix* mtxGimmickWork) { m_mtxGimmickWork = mtxGimmickWork; }
    virtual void setMotionWork(u8* motionWork) { m_motionWork = motionWork; }
};
static_assert(sizeof(grFzeroNode) == 0x1C4, "grFzeroNode layout");
