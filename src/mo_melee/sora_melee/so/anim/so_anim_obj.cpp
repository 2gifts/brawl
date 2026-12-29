#define NW4R_G3D_RESFILE_ANIM_INT // create calls the int-indexed animation getters
#include <so/anim/so_anim_obj.h>
#include <gf/gf_heap_manager.h>

soAnimObj::soAnimObj()
    : m_anmVisRes(NULL), m_anmMatClrRes(NULL), m_anmTexPatRes(NULL), m_anmTexSrtRes(NULL), m_anmShpRes(NULL),
      m_animFrame(0.0f), m_startFrame(0.0f), m_saveFrame(0.0f), m_rate(1.0f), m_loopFlag(false), m_reverseFlag(false),
      m_emptyFlag(true) {
}

soAnimObj::~soAnimObj() {
    destroy();
}

void soAnimObj::reset() {
    destroy();
    m_anmVisRes = 0;
    m_anmMatClrRes = 0;
    m_anmTexPatRes = 0;
    m_anmTexSrtRes = 0;
    m_anmShpRes = 0;
    m_animFrame = 0.0f;
    m_startFrame = 0.0f;
    m_saveFrame = 0.0f;
    m_rate = 1.0f;
    m_loopFlag = 0;
    m_reverseFlag = 0;
    m_emptyFlag = 1;
}

void soAnimObj::create(const nw4r::g3d::ResFile& resFile, const nw4r::g3d::ResMdl& resMdl, Heaps::HeapType heapType, const char* animationName) {
    MEMAllocator* allocator = gfHeapManager::getMEMAllocator(heapType);
    int instanceSize;
    if (resFile.IsValid()) {
        if (resFile.HasResAnmVis() == true) {
            nw4r::g3d::ResAnmVis anim = animationName == 0 ? resFile.GetResAnmVis(0) : resFile.GetResAnmVis(animationName);
            if (anim.IsValid()) {
                nw4r::g3d::AnmObjVisRes* anmObj = nw4r::g3d::AnmObjVisRes::Construct(allocator, &instanceSize, anim, resMdl);
                anmObj->Bind(resMdl);
                m_anmVisRes = anmObj;
                m_emptyFlag = 0;
            }
        }
        if (resFile.HasResAnmClr() == true) {
            nw4r::g3d::ResAnmClr anim = animationName == 0 ? resFile.GetResAnmClr(0) : resFile.GetResAnmClr(animationName);
            if (anim.IsValid()) {
                nw4r::g3d::AnmObjMatClrRes* anmObj = nw4r::g3d::AnmObjMatClrRes::Construct(allocator, &instanceSize, anim, resMdl, false);
                anmObj->Bind(resMdl);
                m_anmMatClrRes = anmObj;
                m_emptyFlag = 0;
            }
        }
        if (resFile.HasResAnmTexPat() == true) {
            nw4r::g3d::ResAnmTexPat anim = animationName == 0 ? resFile.GetResAnmTexPat(0) : resFile.GetResAnmTexPat(animationName);
            if (anim.IsValid()) {
                nw4r::g3d::AnmObjTexPatRes* anmObj = nw4r::g3d::AnmObjTexPatRes::Construct(allocator, &instanceSize, anim, resMdl, false);
                anmObj->Bind(resMdl);
                m_anmTexPatRes = anmObj;
                m_emptyFlag = 0;
            }
        }
        if (resFile.HasResAnmTexSrt() == true) {
            nw4r::g3d::ResAnmTexSrt anim = animationName == 0 ? resFile.GetResAnmTexSrt(0) : resFile.GetResAnmTexSrt(animationName);
            if (anim.IsValid()) {
                nw4r::g3d::AnmObjTexSrtRes* anmObj = nw4r::g3d::AnmObjTexSrtRes::Construct(allocator, &instanceSize, anim, resMdl, false);
                anmObj->Bind(resMdl);
                m_anmTexSrtRes = anmObj;
                m_emptyFlag = 0;
            }
        }
        if (resFile.HasResAnmShp() == true) {
            nw4r::g3d::ResAnmShp anim = animationName == 0 ? resFile.GetResAnmShp(0) : resFile.GetResAnmShp(animationName);
            if (anim.IsValid()) {
                nw4r::g3d::AnmObjShpRes* anmObj = nw4r::g3d::AnmObjShpRes::Construct(allocator, &instanceSize, anim, resMdl, false);
                anmObj->Bind(resMdl);
                m_anmShpRes = anmObj;
                m_emptyFlag = 0;
            }
        }
    }
}

void soAnimObj::set(nw4r::g3d::ScnMdl* model) {
    if (!m_emptyFlag) {
        // The NW4R headers declare the resource classes without their intermediate AnmObj base.
        if (m_anmVisRes) {
            model->SetAnmObj(reinterpret_cast<nw4r::g3d::AnmObj*>(m_anmVisRes), nw4r::g3d::ScnMdl::ANMOBJTYPE_NOT_SPECIFIED);
        }
        if (m_anmMatClrRes) {
            model->SetAnmObj(reinterpret_cast<nw4r::g3d::AnmObj*>(m_anmMatClrRes), nw4r::g3d::ScnMdl::ANMOBJTYPE_NOT_SPECIFIED);
        }
        if (m_anmTexPatRes) {
            model->SetAnmObj(reinterpret_cast<nw4r::g3d::AnmObj*>(m_anmTexPatRes), nw4r::g3d::ScnMdl::ANMOBJTYPE_NOT_SPECIFIED);
        }
        if (m_anmTexSrtRes) {
            model->SetAnmObj(reinterpret_cast<nw4r::g3d::AnmObj*>(m_anmTexSrtRes), nw4r::g3d::ScnMdl::ANMOBJTYPE_NOT_SPECIFIED);
        }
        if (m_anmShpRes) {
            model->SetAnmObj(reinterpret_cast<nw4r::g3d::AnmObj*>(m_anmShpRes), nw4r::g3d::ScnMdl::ANMOBJTYPE_NOT_SPECIFIED);
        }
    }
}

void soAnimObj::remove() {
    if (!m_emptyFlag) {
        if (m_anmVisRes) {
            m_anmVisRes->Release();
        }
        if (m_anmMatClrRes) {
            m_anmMatClrRes->Release();
        }
        if (m_anmTexPatRes) {
            m_anmTexPatRes->Release();
        }
        if (m_anmTexSrtRes) {
            m_anmTexSrtRes->Release();
        }
        if (m_anmShpRes) {
            m_anmShpRes->Release();
        }
    }
}

void soAnimObj::destroy() {
    if (!m_emptyFlag) {
        if (m_anmVisRes) {
            m_anmVisRes->Destroy();
            m_anmVisRes = NULL;
        }
        if (m_anmMatClrRes) {
            m_anmMatClrRes->Destroy();
            m_anmMatClrRes = NULL;
        }
        if (m_anmTexPatRes) {
            m_anmTexPatRes->Destroy();
            m_anmTexPatRes = NULL;
        }
        if (m_anmTexSrtRes) {
            m_anmTexSrtRes->Destroy();
            m_anmTexSrtRes = NULL;
        }
        if (m_anmShpRes) {
            m_anmShpRes->Destroy();
            m_anmShpRes = NULL;
        }
        m_emptyFlag = true;
    }
}

void soAnimObj::setFrame(float frame) {
    if (m_emptyFlag == 0) {
        if (m_anmVisRes) {
            m_anmVisRes->SetFrame(frame);
        }
        if (m_anmMatClrRes) {
            m_anmMatClrRes->SetFrame(frame);
        }
        if (m_anmTexPatRes) {
            m_anmTexPatRes->SetFrame(frame);
        }
        if (m_anmTexSrtRes) {
            m_anmTexSrtRes->SetFrame(frame);
        }
        if (m_anmShpRes) {
            m_anmShpRes->SetFrame(frame);
        }
        m_animFrame = frame;
    }
}

float soAnimObj::getEndFrame() const {
    if (!isEmpty()) {
        if (m_anmVisRes) {
            return (s32)m_anmVisRes->m_anmVisFile->m_animLength - 1.0f;
        }
        if (m_anmMatClrRes) {
            return (s32)m_anmMatClrRes->m_anmMatClrFile->m_animLength - 1.0f;
        }
        if (m_anmTexPatRes) {
            return (s32)m_anmTexPatRes->m_anmTexPatFile->m_animLength - 1.0f;
        }
        if (m_anmTexSrtRes) {
            return (s32)m_anmTexSrtRes->m_anmTexSrtFile->m_animLength - 1.0f;
        }
        if (m_anmShpRes) {
            return (s32)m_anmShpRes->m_anmShpFile->m_animLength - 1.0f;
        }
    }
    return 0.0f;
}

bool soAnimObj::isEnd() const {
    if (m_emptyFlag == 0 && m_loopFlag == 0 && m_animFrame >= getEndFrame()) {
        return true;
    }
    return false;
}

bool soAnimObj::isLooped() const {
    if (m_emptyFlag == 0 && m_loopFlag == 1 && m_animFrame >= 0.0f && m_animFrame < m_rate && m_animFrame < m_startFrame) {
        return true;
    }
    return false;
}

void soAnimObj::rewind() {
    m_saveFrame = m_animFrame;
    setFrame(m_startFrame);
}

void soAnimObj::turnBack() {
    setFrame(m_saveFrame);
}

void soAnimObj::setAnimObj(float startFrame, float rate, nw4r::g3d::ResFile resFile, nw4r::g3d::ResMdl resMdl, Heaps::HeapType heapType, bool loopFlag, bool reverseFlag, const char* animationName) {
    create(nw4r::g3d::ResFile(resFile), nw4r::g3d::ResMdl(resMdl), heapType, animationName);
    m_rate = rate;
    m_loopFlag = loopFlag;
    setFrame(startFrame);
    m_startFrame = startFrame;
    m_reverseFlag = reverseFlag;
}

// Advances the animation by its rate times the frame step: a looping animation wraps past the end, another one stops
// there, and a reversed one plays from the end backwards.
void soAnimObj::updateFrame(float rate) {
    if (isEmpty()) {
        return;
    }
    m_animFrame += m_rate * rate;
    if (m_animFrame >= getEndFrame()) {
        if (m_loopFlag == true) {
            m_animFrame -= getEndFrame();
        } else {
            m_animFrame = getEndFrame();
        }
    }
    if (!m_reverseFlag) {
        setFrame(m_animFrame);
    } else {
        setFrame(getEndFrame() - m_animFrame);
    }
}
