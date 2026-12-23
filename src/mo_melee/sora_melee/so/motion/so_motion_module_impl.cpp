#define SO_MOTION_MODULE_IMPL_UNIT
#define SO_MOTION_MODULE_IMPL_PART3_UNIT // the out-of-line constructor and destructor of soAnimCmdAddressPack
#define SO_MOTION_NODE_ANIM_DECLS
#define SO_MOTION_DATA_FLAGS
#define SO_LINK_MOTION_MODULE_ARGS
#define NW4R_G3D_RESFILE_GETRESANMCHR_INT
#define SO_ANIM_CMD_MODULE_IMPL_UNIT
#define SO_ATTRIBUTE_FLAG_TRIVIAL_DTOR
#define MT_VEC3F_DIV_SCALE
#define MT_VEC3F_DIV_CONST
#define MT_VEC3F_SCALE_FRESH_REGS
#define MT_VEC3F_MUL_INLINE
#define MT_VEC3F_ADD_OPERAND_ORDER_REGS
#define NW4R_G3D_CHR_ANM_RESULT_FIELDS
#include <gf/gf_heap_manager.h>
#include <nw4r/g3d/g3d_calcworld.h>
#include <nw4r/g3d/g3d_resfile.h>
#include <so/anim/so_anim_cmd_module_impl.h>
#include <so/motion/so_motion_module_impl.h>
#include <so/resource/so_resource_module_impl.h>
#include <so/so_common_data_accesser.h>
#include <so/so_heap_module.h>
#include <so/slow/so_slow_module_simple.h>
#include <so/so_module_accesser.h>
#include <so/model/so_model_module_simple.h>
#include <so/posture/so_posture_module_simple.h>

namespace {

class soMotionAnimObjCacheModuleIface {
public:
    virtual bool isNull();
    virtual nw4r::g3d::AnmObjChrRes* unk0C(s32 kind); // HYPOTHESIS: the cached animation of the motion, or NULL
    virtual bool setCacheAnimChr(s32 kind, nw4r::g3d::AnmObjChrRes* animObj, u32 cacheSize);
    virtual bool isCached(s32 kind);
    virtual void destroyAnimChrAll();
};

class AnmObjChrResView {
public:
    virtual void v08();
    virtual void v0c();
    virtual ~AnmObjChrResView();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual void v34();
    virtual const nw4r::g3d::ChrAnmResult* GetResult(nw4r::g3d::ChrAnmResult* result, u32 idx); // 0x38
    virtual void v3c();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4c();
    virtual int Bind(nw4r::g3d::ResMdl mdl, u32 target, int option);              // 0x50
    virtual void Release(nw4r::g3d::ResMdl mdl, u32 target, int option);          // 0x54
};

inline AnmObjChrResView* anmChrView(nw4r::g3d::AnmObjChrRes* p) {
    return reinterpret_cast<AnmObjChrResView*>(p);
}

struct MotionExt {
    void* termPacks;                                // 0x140
    void* partialCancelNodeData;                    // 0x144
    soMotionAnimObjCacheModuleIface* animObjCache;  // 0x148
    float shareAdjustNodeVal;                       // 0x14c
    void* shareAdjustNodePtr;                       // 0x150
    soArray<u32>* shareCancelNodes;                 // 0x154
};

struct MotionFlags {
    u8 transMove : 1;               // 0x164 bit 0 (0x80)
    u8 transMoveSpeedNoScale : 1;   // 0x164 bit 1 (0x40)
    u8 unk356_2 : 2;                // 0x164 bits 2..3
    u8 processFixPositionDone : 1;  // 0x164 bit 4 (0x08)
    u8 secondaryTransMove : 1;      // 0x164 bit 5 (0x04)
    u8 onlyChr : 1;                 // 0x164 bit 6 (0x02)
    u8 enablePartialCancelNode : 1; // 0x164 bit 7 (0x01)

    u8 noComp : 1;                         // 0x165 bit 0 (0x80)
    u8 unk357_1 : 1;                       // 0x165 bit 1 (0x40)
    u8 postModeMain : 2;                   // 0x165 bits 2..3 (0x30)
    u8 postModePartial : 2;                // 0x165 bits 4..5 (0x0c)
    u8 forceImmediatelyStatusInterpret : 1;// 0x165 bit 6 (0x02)
    u8 unk357_7 : 1;                       // 0x165 bit 7 (0x01)
};

inline MotionExt* motionExt(soMotionModuleImpl* self) {
    return reinterpret_cast<MotionExt*>(self->unk320);
}

inline MotionFlags* motionFlags(soMotionModuleImpl* self) {
    return reinterpret_cast<MotionFlags*>(&self->m_shareAnimObjPartialSlot + 1);
}

} // namespace

soPartialAnim::soPartialAnim() : m_kind(-1), m_secondaryKind(-1) {}
soPartialAnim::~soPartialAnim() {}
soOtherAnim::soOtherAnim() : m_kind(-1) {}
soOtherAnim::~soOtherAnim() {}
soMotionModule::~soMotionModule() {}

void soMotionModuleImpl::setData(void* data) {
    m_dataAccesser.setData(static_cast<soSet<const soMotionData>*>(data));
}
void soMotionModuleImpl::updateFrame(float rate) {
    rate *= m_moduleAccesser->getSlowModule().getRate();
    m_mainAnim.updateFrame(rate);
    if (m_anmObjChrBlend != NULL) {
        int size = m_partialAnims->size();
        soPartialAnim* partial;
        for (int i = 0; i < size; i++) {
            partial = &m_partialAnims->at(i);
            if (partial->m_kind != -1) partial->m_anim.updateFrame(rate);
            if (partial->m_secondaryKind != -1) partial->m_secondaryAnim.updateFrame(rate);
        }
        if (m_secondaryKind != -1) {
            float weight = m_weight;
            m_secondaryAnim.updateFrame(rate);
            if (motionFlags(this)->unk357_1 == 1) {
                weight += m_weightRate;
            } else {
                weight += m_weightRate * rate;
            }
            if (weight > 1.0f) {
                weight = 1.0f;
            } else if (weight < 0.0f) {
                weight = 0.0f;
            }
            setWeight(weight);
        }
    }
    int size = m_otherAnims->size();
    for (int i = 0; i < size; i++) {
        soOtherAnim& other = m_otherAnims->at(i);
        if (other.m_kind != -1) other.m_anim.updateFrame(rate);
    }
    if (m_mainAnim.m_anmChrRes) m_moduleAccesser->m_enumerationStart->m_modelModule->clearSetUpMtx();
    m_otherAnim.setFrame(m_mainAnim.m_animFrame);
    unk356_4 = false;
    motionFlags(this)->postModeMain = 0;
    motionFlags(this)->postModePartial = 0;
}
int soMotionModuleImpl::getKind() { return m_kind; }
float soMotionModuleImpl::getRate() { return m_mainAnim.m_rate; }
void soMotionModuleImpl::setRate(float rate) { m_mainAnim.m_rate = rate; }
void soMotionModuleImpl::setLoopFlag(bool loop) { m_mainAnim.m_loopFlag = loop; }
bool soMotionModuleImpl::isLoopFlag() { return m_mainAnim.m_loopFlag; }
float soMotionModuleImpl::getFrame() { return m_mainAnim.m_animFrame; }
bool soMotionModuleImpl::isEnd() { return m_mainAnim.isEnd(); }
bool soMotionModuleImpl::isLooped() { return m_mainAnim.isLooped(); }
void soMotionModuleImpl::setWeightRate(float rate) { m_weightRate = rate; }
void soMotionModuleImpl::disableNode(int node) { m_mainAnim.disableNode(node); }
float soMotionModuleImpl::getEndFrame() { return m_mainAnim.getEndFrame(m_mainAnim.m_anmChrRes); }
void soMotionEventObserver::notifyEventChangeMotion(int, int, void*, soModuleAccesser*) {}
void soMotionModuleImpl::setShareAnimObjPartialInfo(int kind, int slot) {
    m_shareAnimObjPartialKind = kind;
    m_shareAnimObjPartialSlot = slot;
}
void soMotionModuleImpl::set2ndRate(float rate) { m_secondaryAnim.m_rate = rate; }
float soMotionModuleImpl::get2ndFrame() { return m_secondaryAnim.m_animFrame; }
bool soMotionModuleImpl::is2ndEnd() { return m_secondaryAnim.isEnd(); }
void soMotionModuleImpl::setPartialRate(float rate, int part) { m_partialAnims->at(part).m_anim.m_rate = rate; }
int soMotionModuleImpl::getOtherAnimSize() { return m_otherAnims->size(); }
float soMotionModuleImpl::getPartialRate(int part) const { return m_partialAnims->at(part).m_anim.m_rate; }
float soMotionModuleImpl::getPartialFrame(int part) const { return m_partialAnims->at(part).m_anim.m_animFrame; }
float soMotionModuleImpl::getPartialEndFrame(int part) const {
    const soAnimChr& anim = m_partialAnims->at(part).m_anim;
    return anim.getEndFrame(anim.m_anmChrRes);
}
int soMotionModuleImpl::getOtherAnimKind(int part) const { return m_otherAnims->at(part).m_kind; }
Vec3f soMotionModuleImpl::getTransMoveSpeed() const {
    if (!unk356_1) {
        return m_transMoveSpeed;
    }
    return m_transMoveSpeed / m_moduleAccesser->m_enumerationStart->m_postureModule->getScale();
}
Vec3f soMotionModuleImpl::getTransNTranslate() const {
    if (m_mainAnim.m_anmChrRes != NULL) {
        soModelModule* model = m_moduleAccesser->m_enumerationStart->m_modelModule;
        u32 nodeId = model->getRealNodeId(model->getTransNNodeId());
        if (nodeId != -1) {
            nw4r::g3d::ChrAnmResult tmp;
            const nw4r::g3d::ChrAnmResult* res = anmChrView(m_mainAnim.m_anmChrRes)->GetResult(&tmp, nodeId);
            if (res != &tmp) {
                tmp = *res;
                res = &tmp;
            }
            Vec3f trans;
            res->GetTranslate(reinterpret_cast<nw4r::math::VEC3*>(&trans));
            float modelScale = m_moduleAccesser->m_enumerationStart->m_modelModule->getScale();
            float postureScale = m_moduleAccesser->m_enumerationStart->m_postureModule->getScale();
            trans = trans * modelScale * postureScale;
            return trans;
        }
    }
    return Vec3f(0.0f, 0.0f, 0.0f);
}
Vec3f soMotionModuleImpl::get2ndTransNTranslate() const {
    if (m_secondaryAnim.m_anmChrRes != NULL) {
        soModelModule* model = m_moduleAccesser->m_enumerationStart->m_modelModule;
        u32 nodeId = model->getRealNodeId(model->getTransNNodeId());
        if (nodeId != -1) {
            nw4r::g3d::ChrAnmResult tmp;
            const nw4r::g3d::ChrAnmResult* res = anmChrView(m_secondaryAnim.m_anmChrRes)->GetResult(&tmp, nodeId);
            if (res != &tmp) {
                tmp = *res;
                res = &tmp;
            }
            Vec3f trans;
            res->GetTranslate(reinterpret_cast<nw4r::math::VEC3*>(&trans));
            model = m_moduleAccesser->m_enumerationStart->m_modelModule;
            soPostureModule* posture = m_moduleAccesser->m_enumerationStart->m_postureModule;
            trans = trans * (model->getScale() * posture->getScale());
            return trans;
        }
    }
    return Vec3f(0.0f, 0.0f, 0.0f);
}
Vec3f soMotionModuleImpl::get2ndTransMoveSpeed() const {
    if (!unk356_1) {
        return m_secondaryTransMoveSpeed;
    }
    return m_secondaryTransMoveSpeed / m_moduleAccesser->m_enumerationStart->m_postureModule->getScale();
}
Vec3f soMotionModuleImpl::getBlendTransMoveSpeed() const {
    Vec3f mainSpeed(0.0f, 0.0f, 0.0f);
    Vec3f secondarySpeed(0.0f, 0.0f, 0.0f);
    float secondaryWeight = 1.0f - m_weight;
    // The trans move flags are read through the non-const virtual accessors.
    soMotionModuleImpl* self = const_cast<soMotionModuleImpl*>(this);
    if (self->isTransMove() == true) {
        mainSpeed = getTransMoveSpeed() * m_weight;
    }
    if (self->is2ndTransMove() == true) {
        secondarySpeed = get2ndTransMoveSpeed() * secondaryWeight;
    }
    return mainSpeed + secondarySpeed;
}
bool soMotionModuleImpl::isTransMove() { return m_transMove; }
Vec3f soMotionModuleImpl::getNodeRotate(int nodeId) const {
    nw4r::g3d::ChrAnmResult tmp;
    const nw4r::g3d::ChrAnmResult* res = anmChrView(m_mainAnim.m_anmChrRes)->GetResult(&tmp, m_moduleAccesser->m_enumerationStart->m_modelModule->getRealNodeId(nodeId));
    if (res != &tmp) {
        tmp = *res;
        res = &tmp;
    }
    Vec3f rot;
    res->GetRotateDeg(reinterpret_cast<nw4r::math::VEC3*>(&rot));
    return rot;
}
Vec3f soMotionModuleImpl::getNodeTranslate(int nodeId, bool scaled) const {
    nw4r::g3d::ChrAnmResult tmp;
    const nw4r::g3d::ChrAnmResult* res = anmChrView(m_mainAnim.m_anmChrRes)->GetResult(&tmp, m_moduleAccesser->m_enumerationStart->m_modelModule->getRealNodeId(nodeId));
    if (res != &tmp) {
        tmp = *res;
        res = &tmp;
    }
    Vec3f trans;
    res->GetTranslate(reinterpret_cast<nw4r::math::VEC3*>(&trans));
    if (scaled == true) {
        soModelModule* model = m_moduleAccesser->m_enumerationStart->m_modelModule;
        soPostureModule* posture = m_moduleAccesser->m_enumerationStart->m_postureModule;
        Vec3fScale(&trans, &trans, model->getScale() * posture->getScale());
    }
    return trans;
}
bool soMotionModuleImpl::is2ndTransMove() { return m_secondaryTransMove; }
bool soMotionModuleImpl::isObserv(char event) { return event == 4; }

char* soMotionModuleImpl::getName(int kind, bool useOffset) {
    return m_dataAccesser.get(kind, useOffset).m_name;
}
void soMotionModuleImpl::removeOtherAnim(int part) {
    soOtherAnim& anim = m_otherAnims->at(part);
    anim.m_anim.reset();
    anim.m_kind = -1;
}

void soMotionModuleImpl::setOtherAnimRate(int part, float rate) {
    if (!m_otherAnims->at(part).m_anim.m_emptyFlag)
        m_otherAnims->at(part).m_anim.m_rate = rate;
}
void soMotionModuleImpl::setOtherAnimFrame(float frame, int part) {
    if (!m_otherAnims->at(part).m_anim.m_emptyFlag)
        m_otherAnims->at(part).m_anim.setFrame(frame);
}

void soMotionModuleImpl::setFrame(float frame) {
    m_mainAnim.setFrame(frame);
    if (m_mainAnim.m_anmChrRes)
        m_moduleAccesser->m_enumerationStart->m_modelModule->clearSetUpMtx();
    m_otherAnim.setFrame(frame);
}
void soMotionModuleImpl::setPartialFrame(float frame, int part) {
    m_partialAnims->at(part).m_anim.setFrame(frame);
    if (m_partialAnims->at(part).m_anim.m_anmChrRes)
        m_moduleAccesser->m_enumerationStart->m_modelModule->clearSetUpMtx();
}


void soMotionModuleImpl::setShareAnimObjKind(int kind) {
    if (kind == -1 && unk357_7 == 1) {
        removePartialAnimChr(m_shareAnimObjPartialSlot);
        unk357_7 = false;
    }
    m_shareAnimObjKind = kind;
}
void soMotionModuleImpl::begin() {
    m_mainAnim.m_startFrame = m_mainAnim.m_animFrame;
    if (m_secondaryKind != -1) {
        m_secondaryAnim.m_startFrame = m_secondaryAnim.m_animFrame;
        m_prevWeight = m_weight;
    }
    int size = m_partialAnims->size();
    for (int i = 0; i < size; i++) {
        soPartialAnim& anim = m_partialAnims->at(i);
        if (anim.m_kind != -1) anim.m_anim.m_startFrame = anim.m_anim.m_animFrame;
    }
    size = m_otherAnims->size();
    for (int i = 0; i < size; i++) {
        soOtherAnim& anim = m_otherAnims->at(i);
        if (anim.m_kind != -1) anim.m_anim.m_startFrame = anim.m_anim.m_animFrame;
    }
    unk356_4 = false;
    unk357_6 = false;
}
void soMotionModuleImpl::rewind() {
    m_mainAnim.rewind();
    if (m_secondaryKind != -1) {
        m_secondaryAnim.rewind();
        m_saveWeight = m_weight;
        setWeight(m_prevWeight);
    }
    int size = m_partialAnims->size();
    for (int i = 0; i < size; i++) {
        if (m_partialAnims->at(i).m_kind != -1) m_partialAnims->at(i).m_anim.rewind();
    }
    size = m_otherAnims->size();
    for (int i = 0; i < size; i++) {
        if (m_otherAnims->at(i).m_kind != -1) m_otherAnims->at(i).m_anim.rewind();
    }
}
void soMotionModuleImpl::turnBack() {
    m_mainAnim.turnBack();
    if (m_secondaryKind != -1) {
        m_secondaryAnim.turnBack();
        setWeight(m_saveWeight);
    }
    int size = m_partialAnims->size();
    for (int i = 0; i < size; i++) {
        if (m_partialAnims->at(i).m_kind != -1) m_partialAnims->at(i).m_anim.turnBack();
    }
    size = m_otherAnims->size();
    for (int i = 0; i < size; i++) {
        if (m_otherAnims->at(i).m_kind != -1) m_otherAnims->at(i).m_anim.turnBack();
    }
    if (m_mainAnim.m_anmChrRes)
        m_moduleAccesser->m_enumerationStart->m_modelModule->clearSetUpMtx();
}
void soMotionModuleImpl::setWeight(float weight) {
    m_weight = weight;
    float secondaryWeight = 1.0f - weight;
    m_anmObjChrBlend->SetWeight(0, weight);
    m_anmObjChrBlend->SetWeight(1, secondaryWeight);
    int size = m_partialAnims->size();
    for (int i = 0; i < size; i++) {
        if (m_partialAnims->at(i).m_secondaryKind != -1) {
            if (m_partialAnims->at(i).unk44 == 1)
                m_anmObjChrBlend->SetWeight(i + 2, 1.0f);
            else
                m_anmObjChrBlend->SetWeight(i + 2, secondaryWeight);
        }
    }
    m_moduleAccesser->m_enumerationStart->m_modelModule->clearSetUpMtx();
}

bool soMotionModuleImpl::isAnimCmd(int kind) {
    soAttributeFlag flag(2);
    return m_moduleAccesser->getAnimCmdModule().isInterpreterAnimCmd(flag, kind);
}

void soMotionModuleImpl::activate() {
    clearAnim();
    m_transitionModule->clearTransitionTermAll(-1);
    *reinterpret_cast<s32*>(reinterpret_cast<u8*>(&m_dataAccesser) + 4) = 0;
    unk356_1 = false;
}

void soMotionModuleImpl::deactivate() {
    clearAnim();
    m_transitionModule->clearTransitionTermAll(-1);
    motionExt(this)->animObjCache->destroyAnimChrAll();
    m_motionChangeParamArray.clear();
}

// HYPOTHESIS: the motion's resource file (the link parent's for the flagged motions), bound again unless unk16C is set. An inline
// of its own: the original repeats this sequence in every function that opens a motion.
static inline nw4r::g3d::ResFile getResFileData(soMotionModuleImpl* self, int kind, bool useOffset) {
    u8 flags = self->m_dataAccesser.get(kind, useOffset).unk1;
    int fileIndex = !self->unk16C ? kind : 0;
    void* data;
    if ((flags & 8) && self->m_moduleAccesser->getLinkModule().getParent(0) != NULL) {
        data = self->m_moduleAccesser->getLinkModule().getParentAnmFile(0, fileIndex);
    } else {
        data = self->getResFileData(fileIndex, kind);
    }
    nw4r::g3d::ResFile resFile(data);
    if (!self->unk16C) {
        self->bindResFile(&resFile);
    }
    return resFile;
}
static inline nw4r::g3d::ResAnmChr GetResAnmChr(soMotionModuleImpl* self, const nw4r::g3d::ResFile& resFile, int kind, bool useOffset) {
    return !self->unk16C ? resFile.GetResAnmChr(0) : resFile.GetResAnmChr(self->getName(kind, useOffset));
}

nw4r::g3d::AnmObjChrRes* soMotionModuleImpl::createNodeAnim(int kind, int nodeId, bool bind, u32* size, bool useOffset) {
    nw4r::g3d::ResMdl resMdl = m_moduleAccesser->getModelModule().getScnMdl()->GetResMdl();
    nw4r::g3d::AnmObjChrRes* animObj = NULL;
    if (nodeId == 0xFFFFFFFF) {
        animObj = motionExt(this)->animObjCache->unk0C(kind);
    }
    if (animObj == NULL) {
        nw4r::g3d::ResFile resFile = ::getResFileData(this, kind, useOffset);
        if (resFile.IsValid() && resFile.HasResAnmChr() == true) {
            MEMAllocator* allocator = gfHeapManager::getMEMAllocator(m_moduleAccesser->getHeapModule().getNWMotionInstanceHeap());
            nw4r::g3d::ResAnmChr anim = GetResAnmChr(this, resFile, kind, useOffset);
            animObj = nw4r::g3d::AnmObjChrRes::Construct(allocator, static_cast<int*>(static_cast<void*>(size)), anim, resMdl, false);
            if (animObj == NULL) {
                return NULL;
            }
            if (bind == true) {
                if (nodeId == 0xFFFFFFFF) {
                    animObj->Bind(resMdl);
                } else {
                    anmChrView(animObj)->Bind(resMdl, nodeId, 1);
                }
            }
        }
    }
    return animObj;
}

Vec3f soMotionModuleImpl::calcNode(int kind, int nodeId) {
    soArrayVector<int, 1> nodeIds;
    soArrayVector<Vec3f, 1> outPos;
    nodeIds.push(nodeId);
    outPos.push(Vec3f(0.0f, 0.0f, 0.0f));
    calcNode(kind, &nodeIds, &outPos);
    return outPos.at(0);
}

void soMotionModuleImpl::calcNode(int kind, void* nodeIds, void* outPos) {
    nw4r::g3d::AnmObjChrRes* animObj = createNodeAnim(kind, -1, true, NULL, true);
    if (animObj != NULL) {
        if (m_anmObjChrBlend != NULL) {
            m_anmObjChrBlend->Attach(0, animObj);
            m_anmObjChrBlend->SetWeight(0, 1.0f);
            m_anmObjChrBlend->SetWeight(1, 0.0f);
            m_moduleAccesser->getModelModule().setAnmObj(static_cast<nw4r::g3d::AnmObj*>(static_cast<void*>(m_anmObjChrBlend)));
        } else {
            m_moduleAccesser->getModelModule().setAnmObj(static_cast<nw4r::g3d::AnmObj*>(static_cast<void*>(animObj)));
        }
        m_moduleAccesser->getModelModule().clearSetUpMtx();
        soArray<int>* ids = static_cast<soArray<int>*>(nodeIds);
        soArray<Vec3f>* positions = static_cast<soArray<Vec3f>*>(outPos);
        int size = ids->size();
        for (int i = 0; i < size; i++) {
            const int& nodeId = ids->at(i);
            Vec3f pos = m_moduleAccesser->getModelModule().getNodeGlobalPosition(nodeId, false);
            positions->at(i) = pos;
        }
        animObj->Destroy();
        m_moduleAccesser->getModelModule().removeAnmObj(nw4r::g3d::ScnMdlSimple::ANMOBJTYPE_CHR);
    }
}

void soMotionModuleImpl::detachPartialAnimChr(u32 part, bool rebind) {
    soPartialAnim& anim = m_partialAnims->at(part);
    if (anim.m_kind != -1 || anim.m_secondaryKind != -1) {
        if (m_anmObjChrBlend != NULL) {
            m_anmObjChrBlend->Detach(part + 2);
        }
        if (rebind == true && m_mainAnim.m_anmChrRes != NULL) {
            nw4r::g3d::ScnMdl* scnMdl = m_moduleAccesser->getModelModule().getScnMdl();
            anmChrView(m_mainAnim.m_anmChrRes)->Bind(scnMdl->GetResMdl(), anim.unk40, 1);
            if (m_secondaryAnim.m_anmChrRes != NULL) {
                anmChrView(m_secondaryAnim.m_anmChrRes)->Bind(scnMdl->GetResMdl(), anim.unk40, 1);
            }
        }
    }
}

void soMotionModuleImpl::attachPartialAnimChr(u32 part) {
    soPartialAnim& anim = m_partialAnims->at(part);
    if (anim.m_kind != -1 || anim.m_secondaryKind != -1) {
        if (m_mainAnim.m_anmChrRes != NULL) {
            nw4r::g3d::ScnMdl* scnMdl = m_moduleAccesser->getModelModule().getScnMdl();
            anmChrView(m_mainAnim.m_anmChrRes)->Release(scnMdl->GetResMdl(), anim.unk40, 1);
            if (m_secondaryAnim.m_anmChrRes != NULL) {
                anmChrView(m_secondaryAnim.m_anmChrRes)->Release(scnMdl->GetResMdl(), anim.unk40, 1);
            }
        }
        if (anim.m_kind != -1) {
            m_anmObjChrBlend->Attach(part + 2, anim.m_anim.m_anmChrRes);
        } else {
            m_anmObjChrBlend->Attach(part + 2, anim.m_secondaryAnim.m_anmChrRes);
        }
        m_anmObjChrBlend->SetWeight(part + 2, 1.0f);
    }
}

void soMotionModuleImpl::removeAnimChr(bool resetFlag) {
    if (!motionExt(this)->animObjCache->isCached(m_kind)) {
        if (resetFlag == true) {
            m_mainAnim.reset();
        } else {
            m_mainAnim.destroyAnimObj();
        }
    } else {
        int size = m_partialAnims->size();
        for (int i = 0; i < size; i++) {
            soPartialAnim& anim = m_partialAnims->at(i);
            bool active = false;
            if (anim.m_kind != -1 || anim.m_secondaryKind != -1) {
                active = true;
            }
            if (active && m_mainAnim.m_anmChrRes != NULL) {
                soPartialAnim& anim2 = m_partialAnims->at(i);
                nw4r::g3d::ScnMdl* scnMdl = m_moduleAccesser->getModelModule().getScnMdl();
                anmChrView(m_mainAnim.m_anmChrRes)->Bind(scnMdl->GetResMdl(), anim2.unk40, 1);
            }
        }
        m_mainAnim.relinquishAnimObj();
    }
    m_kind = -1;
}



bool soMotionModuleImpl::isEndPartial(int part) {
    if (m_partialAnims->at(part).m_anim.m_anmChrRes == NULL)
        return false;
    return m_partialAnims->at(part).m_anim.isEnd();
}
bool soMotionModuleImpl::isLoopedPartial(int part) {
    if (m_partialAnims->at(part).m_anim.m_anmChrRes == NULL)
        return false;
    return m_partialAnims->at(part).m_anim.isLooped();
}


float soMotionModuleImpl::getOtherAnimRate(int part) {
    return m_otherAnims->at(part).m_anim.m_emptyFlag == 0 ? m_otherAnims->at(part).m_anim.m_rate : 1.0f;
}
float soMotionModuleImpl::getOtherAnimFrame(int part) {
    return m_otherAnims->at(part).m_anim.m_emptyFlag == 0 ? m_otherAnims->at(part).m_anim.m_animFrame : 0.0f;
}
float soMotionModuleImpl::getOtherAnimEndFrame(int part) {
    return m_otherAnims->at(part).m_anim.m_emptyFlag == 0 ? m_otherAnims->at(part).m_anim.getEndFrame() : 0.0f;
}
bool soMotionModuleImpl::isEndOtherAnim(int part) {
    return m_otherAnims->at(part).m_anim.m_emptyFlag == 0 ? m_otherAnims->at(part).m_anim.isEnd() : false;
}
bool soMotionModuleImpl::isLoopedOtherAnim(int part) {
    return m_otherAnims->at(part).m_anim.m_emptyFlag == 0 ? m_otherAnims->at(part).m_anim.isLooped() : false;
}


void soMotionModuleImpl::clearAnim() {
    removeAnimChr(true);
    m_weight = 1.0f;
    m_prevWeight = 1.0f;
    m_weightRate = 0.0f;
    motionFlags(this)->transMove = false;
    motionFlags(this)->unk356_2 = 0;
    motionFlags(this)->enablePartialCancelNode = false;
    motionFlags(this)->unk357_1 = false;
    motionFlags(this)->unk357_7 = false;
    m_shareAnimObjKind = -1;
    m_otherAnim.remove();
    m_otherAnim.destroy();
    if (m_anmObjChrBlend != NULL) {
        m_anmObjChrBlend->Detach(0);
        remove2ndAnimChr();
    }
    int size = m_partialAnims->size();
    for (int i = 0; i < size; i++)
        removePartialAnimChr(i);
    size = m_otherAnims->size();
    for (int i = 0; i < size; i++)
        removeOtherAnim(i);
    m_moduleAccesser->m_enumerationStart->m_modelModule->removeAnmObj(nw4r::g3d::ScnMdlSimple::ANMOBJTYPE_CHR);
}


void soMotionModuleImpl::setFrameSyncAnimCmd(float frame) {
    setFrame(frame);
    int kind = m_kind;
    syncAnimCmdInterpreterMain(kind, 1, soAttributeFlag(0x2), false, frame);
    soAttributeFlag postFlag(0x40);
    syncAnimCmdInterpreterMain(kind, 0, postFlag, false, frame);
    motionFlags(this)->postModeMain = 1;
}

void soMotionModuleImpl::setPartialFrameSyncAnimCmd(float frame, int part) {
    setPartialFrame(frame, part);
    int kind = m_partialAnims->at(part).m_kind;
    syncPartialAnimCmdInterpreterMain(part, kind, true, soAttributeFlag(0x20), false, frame);
    soAttributeFlag postFlag(0x80);
    syncPartialAnimCmdInterpreterMain(part, kind, false, postFlag, false, frame);
    motionFlags(this)->postModePartial = 1;
}

void soMotionModuleImpl::compRemovePartialAnimChr(int part) {
    soPartialAnim& anim = m_partialAnims->at(part);
    int kind = anim.m_kind;
    if (kind != -1) {
        if (anim.m_secondaryKind == -1) {
            anim.m_secondaryKind = kind;
            anim.m_kind = -1;
            syncPartialAnimCmdInterpreterMain(part, -1, true, soAttributeFlag(0x20), false, 0.0f);
            soAttributeFlag postFlag(0x80);
            syncPartialAnimCmdInterpreterMain(part, -1, false, postFlag, false, 0.0f);
            motionFlags(this)->postModePartial = 1;
        } else {
            removePartialAnimChr(part);
        }
    }
}

void soMotionModuleImpl::removePartialAnimChr(int part) {
    soPartialAnim& anim = m_partialAnims->at(part);
    if (anim.m_kind != -1 || anim.m_secondaryKind != -1) {
        detachPartialAnimChr(part, true);
        anim.m_anim.reset();
        anim.m_kind = -1;
        anim.m_secondaryAnim.reset();
        anim.m_secondaryKind = -1;
        m_moduleAccesser->m_enumerationStart->m_modelModule->clearSetUpMtx();
        syncPartialAnimCmdInterpreterMain(part, -1, true, soAttributeFlag(0x20), false, 0.0f);
        soAttributeFlag postFlag(0x80);
        syncPartialAnimCmdInterpreterMain(part, -1, false, postFlag, false, 0.0f);
        motionFlags(this)->postModePartial = 1;
    }
}

void soMotionModuleImpl::remove2ndAnimChr() {
    if (m_anmObjChrBlend != NULL)
        m_anmObjChrBlend->Detach(1);
    if (!motionExt(this)->animObjCache->isCached(m_secondaryKind)) {
        m_secondaryAnim.reset();
    } else {
        int size = m_partialAnims->size();
        for (int i = 0; i < size; i++) {
            soPartialAnim& anim = m_partialAnims->at(i);
            bool active = false;
            if (anim.m_kind != -1 || anim.m_secondaryKind != -1) {
                active = true;
            }
            if (active && m_secondaryAnim.m_anmChrRes != NULL) {
                soPartialAnim& anim2 = m_partialAnims->at(i);
                nw4r::g3d::ScnMdl* scnMdl = m_moduleAccesser->getModelModule().getScnMdl();
                anmChrView(m_secondaryAnim.m_anmChrRes)->Bind(scnMdl->GetResMdl(), anim2.unk40, 1);
            }
        }
        m_secondaryAnim.relinquishAnimObj();
    }
    m_secondaryKind = -1;
    m_moduleAccesser->m_enumerationStart->m_modelModule->clearSetUpMtx();
    m_secondaryTransMove = false;
    m_secondaryTransMoveSpeed = Vec3f(0.0f, 0.0f, 0.0f);
    m_secondaryTransNTranslate = Vec3f(0.0f, 0.0f, 0.0f);
}

void soMotionModuleImpl::syncAnimCmdInterpreterMain(int kind, bool runNow, const soAttributeFlag& attr, bool addAhead, float frame) {
    u8 flags = m_dataAccesser.get(kind, true).unk1;
    if (kind == -1) {
        m_moduleAccesser->getAnimCmdModule().resetInterpreter(attr, m_moduleAccesser, -1, false, 0.0f);
    } else {
        if ((flags & 8) && m_moduleAccesser->getLinkModule().isLink(0) == true) {
            m_moduleAccesser->getLinkModule().getParentTaskId(0);
            soArrayVector<soAnimCmdAddressPack, 20> packs;
            m_moduleAccesser->getLinkModule().getCmdAddressPackParents(0, &packs, kind, &attr.m_mask);
            packs.isEmpty();
            m_moduleAccesser->getAnimCmdModule().resetInterpreter(static_cast<const soArray<soAnimCmdAddressPackConv>*>(static_cast<const void*>(&packs)), m_moduleAccesser, attr);
        } else {
            if (addAhead == true && m_mainAnim.m_anmChrRes != NULL) {
                frame = m_mainAnim.m_animFrame;
                frame -= getRate() * m_moduleAccesser->getSlowModule().getRate();
            }
            m_moduleAccesser->getAnimCmdModule().resetInterpreter(attr, m_moduleAccesser, kind, false, frame);
        }
        if (runNow == true) {
            soAttributeFlag flag(attr.m_mask);
            m_moduleAccesser->getAnimCmdModule().interpretCmd(m_moduleAccesser, flag, 0.0f);
            checkTransition(m_moduleAccesser);
        }
    }
}

template class soEventPresenter<soMotionEventObserver>;

namespace {
class soResourceModuleTexView {
    u32 pad[2];
public:
    virtual ~soResourceModuleTexView();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void* getTexFile(int fileIndex, u32 texResId); // 0x24
};
} // namespace

void soMotionModuleImpl::bindResFile(nw4r::g3d::ResFile* resFile) {
    if (resFile->IsValid()) {
        resFile->Release();
        nw4r::g3d::ResFile::Init(resFile);
        resFile->Bind();
        if (!motionFlags(this)->onlyChr && resFile->HasResAnmTexPat() == 1) {
            void* data = reinterpret_cast<soResourceModuleTexView*>(&m_moduleAccesser->getResourceModule())->getTexFile(0, 0xFFFF);
            if (data) {
                nw4r::g3d::ResFile texFile(data);
                nw4r::g3d::ResFile::Init(&texFile);
                resFile->Bind(texFile);
            }
        }
    }
}
