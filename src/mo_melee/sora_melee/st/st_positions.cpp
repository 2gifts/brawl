#include <types.h>

#define ST_POSITIONS_IMPL
// MATCH-ONLY: the position sums keep their separate paired-single register lifetimes (see mt_vector.h).
#define MT_VEC3F_ADD_FRESH_REGS
#define MT_VEC3F_ADD_FRESH_REGS_LEFT_FIRST
#define MT_VEC3F_ADD_ASSIGN_IN_PLACE
#define MT_VEC3F_ADD_ASSIGN_FRESH_REGS 2 // BYTES: see mt_vector.h
#define NW4R_G3D_RESFILE_GETRESANMCHR_INT
#include <gf/gf_camera.h>
#include <gf/gf_heap_manager.h>
#include <gm/gm_global.h>
#include <math.h>
#include <mt/mt_matrix.h>
#include <mt/mt_prng.h>
#include <nw4r/g3d/g3d_anmchr.h>
#include <revolution/OS.h>
#include <st/stage.h>
#include <stdio.h>
#include <string.h>
#include <st/st_positions.h>

// TODO: clean up, give variables real names
namespace jj_225910 {
extern "C" void* __nw__FUlQ25Heaps8HeapType(unsigned long, int);
extern "C" void loadPositionData__11stPositionsFPQ34nw4r3g3d7ResFile(void*, void*);

extern "C" void* create__11stPositionsFQ34nw4r3g3d7ResFile(void** arg) {
    void* data;
    void* obj = __nw__FUlQ25Heaps8HeapType(0x64, 0xf);
    if (obj) {
        char* p = (char*)obj;
        *(void**)(p + 0) = 0;
        data = *arg;
        *(unsigned char*)(p + 4) = 1;
        *(void**)(p + 8) = data;
        *(int*)(p + 0x50) = 0;
        *(unsigned char*)(p + 0x62) = 0;
        *(void**)p = __nw__FUlQ25Heaps8HeapType(0xEC, 0xf);
        ((stPositions*)obj)->fn_27_225A14();
        void* resFile = data;
        loadPositionData__11stPositionsFPQ34nw4r3g3d7ResFile(obj, &resFile);
    }
    return obj;
}
}

// TODO: clean up, give variables real names
namespace jj_2259A4 {
extern "C" void* __nw__FUlQ25Heaps8HeapType(unsigned long, int);

extern "C" {
void* create__11stPositionsFv() {
    unsigned char* p = (unsigned char*)__nw__FUlQ25Heaps8HeapType(0x64, 0xf);
    if (p != 0) {
        *(unsigned int*)(p + 0x00) = 0;
        *(unsigned char*)(p + 0x04) = 0;
        *(unsigned int*)(p + 0x08) = 0;
        *(unsigned int*)(p + 0x50) = 0;
        *(unsigned char*)(p + 0x62) = 0;
        *(void**)(p + 0x00) = __nw__FUlQ25Heaps8HeapType(0xEC, 0xf);
        ((stPositions*)p)->fn_27_225A14();
    }
    return p;
}
}
}

// The positions used while no resource file is loaded.
static const stPositions::Block sDefaultPositions = {
    { { -100.0f, 100.0f, 100.0f, -20.0f }, { -150.0f, 150.0f, 150.0f, -70.0f } },
    { { { -40.0f, 22.0f, 0.0f }, { 20.0f, 2.0f, 0.0f }, { -20.0f, 2.0f, 0.0f }, { 30.0f, 2.0f, 0.0f } } },
    { { { -20.0f, 52.0f, -10.0f }, { -10.0f, 52.0f, -10.0f }, { -0.0f, 52.0f, -10.0f }, { 10.0f, 52.0f, -10.0f } } },
    { { { -40.0f, 22.0f, 0.0f }, { 20.0f, 2.0f, 0.0f }, { -20.0f, 2.0f, 0.0f }, { 30.0f, 2.0f, 0.0f } } },
    { { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } } },
};

// The same defaults in the adventure mode.
static const stPositions::Block sDefaultAdvPositions = {
    { { -4096.0f, 4096.0f, 4096.0f, -4096.0f }, { -4096.0f, 4096.0f, 4096.0f, -4096.0f } },
    { { { 0.0f, 2.0f, 0.0f }, { 20.0f, 2.0f, 0.0f }, { -20.0f, 2.0f, 0.0f }, { 30.0f, 2.0f, 0.0f } } },
    { { { -20.0f, 27.0f, 0.0f }, { 0.0f, 27.0f, 0.0f }, { 10.0f, 27.0f, 0.0f }, { 20.0f, 27.0f, 0.0f } } },
    { { { 0.0f, 2.0f, -10.0f }, { 20.0f, 2.0f, -10.0f }, { -20.0f, 2.0f, -10.0f }, { 30.0f, 2.0f, -10.0f } } },
    { { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } } },
};

void stPositions::fn_27_225A14() {
    Block* d = unk0;
    d->m_ranges = sDefaultPositions.m_ranges;
    d->m_playerStart = sDefaultPositions.m_playerStart;
    d->m_playerReStart = sDefaultPositions.m_playerReStart;
    d->m_trainerStart = sDefaultPositions.m_trainerStart;
    d->m_kirifuda = sDefaultPositions.m_kirifuda;
    unk4 = 0;
    m_scnMdl = 0;
    unk10 = 0;
    m_centerPos = Vec3f(0.0f, 0.0f, 0.0f);
    m_offsetPos = Vec3f(0.0f, 0.0f, 0.0f);
    m_0x2c = 0;
    memset(unk2E, 0, sizeof(unk2E));
    memset(unk32, 0, sizeof(unk32));
    memset(unk36, 0, sizeof(unk36));
    memset(unk3E, 0, sizeof(unk3E));
    memset(unk46, 0, sizeof(unk46));
    memset(unk56, 0, sizeof(unk56));
    unk50 = 0;
    m_itemPosCount = 0;
    unk60 = 0;
    unk61 = 0;
    unk62 = 1;
}

// The node names of the position model, in the order of the node index members.
static const char* sNodeNames[] = {
    "CamCntrN",      "CamLimit0N",    "CamLimit1N",    "Dead0N",        "Dead1N",    "Player0N",  "Player1N", "Player2N",
    "Player3N",      "Rebirth0N",     "Rebirth1N",     "Rebirth2N",     "Rebirth3N", "PokeTrainer0N", "PokeTrainer1N",
    "PokeTrainer2N", "PokeTrainer3N", "Lucario0N",     "Pikmin0N",      "Pikmin1N",  "Pikmin2N",  "Iceclimber0N",
};

void stPositions::loadPositionData(nw4r::g3d::ResFile* resFile) {
    if (unk4 == 1) {
        if (m_scnMdl) {
            m_scnMdl->Destroy();
        }
        if (unk10) {
            unk10->Destroy();
        }
    }
    // BYTES: the array is released with the scalar delete, here and in the destructor.
    if (unk50) {
        delete unk50;
    }
    fn_27_225A14();
    unk4 = 1;
    // MATCH-ONLY: the counters are declared here, and `j` serves every loop after the first, for the native register
    // assignment (found by compiling the declaration orders).
    u8 j;
    u8 i;
    u8 num;
    u8 count;
    MEMAllocator* allocator = gfHeapManager::getMEMAllocator(Heaps::StageInstance);
    resFile->Bind();
    nw4r::g3d::ResMdl resMdl = resFile->GetResMdl(0);
    m_scnMdl = nw4r::g3d::ScnMdlSimple::Construct(allocator, NULL, resMdl, 1);
    static_cast<nw4r::g3d::ScnObj*>(m_scnMdl)->G3dProc(1, 0, 0);
    if (resFile->HasResAnmChr()) {
        nw4r::g3d::ResAnmChr anmChr = resFile->GetResAnmChr(0);
        unk10 = nw4r::g3d::AnmObjChrRes::Construct(allocator, NULL, anmChr, resMdl, false);
        unk10->Bind(m_scnMdl->m_resMdl);
        m_scnMdl->SetAnmObj(static_cast<nw4r::g3d::AnmObj*>(static_cast<void*>(unk10)), nw4r::g3d::ScnMdlSimple::ANMOBJTYPE_CHR);
    }
    nw4r::g3d::ResNode node;
    if (nw4r::g3d::ResMdl(resMdl).GetResNode(sNodeNames[0]).IsValid()) {
        node = nw4r::g3d::ResMdl(resMdl).GetResNode(sNodeNames[0]);
        m_0x2c = node.IsValid() ? static_cast<u16>(node.GetID()) : 0;
    }
    node = nw4r::g3d::ResMdl(resMdl).GetResNode(sNodeNames[1]);
    unk2E[0] = node.IsValid() ? static_cast<u16>(node.GetID()) : 0;
    node = nw4r::g3d::ResMdl(resMdl).GetResNode(sNodeNames[2]);
    unk2E[1] = node.IsValid() ? static_cast<u16>(node.GetID()) : 0;
    node = nw4r::g3d::ResMdl(resMdl).GetResNode(sNodeNames[3]);
    unk32[0] = node.IsValid() ? static_cast<u16>(node.GetID()) : 0;
    node = nw4r::g3d::ResMdl(resMdl).GetResNode(sNodeNames[4]);
    unk32[1] = node.IsValid() ? static_cast<u16>(node.GetID()) : 0;
    for (j = 0; j < 4; j++) {
        node = nw4r::g3d::ResMdl(resMdl).GetResNode(sNodeNames[5 + j]);
        unk36[j] = node.IsValid() ? static_cast<u16>(node.GetID()) : 0;
    }
    for (j = 0; j < 4; j++) {
        node = nw4r::g3d::ResMdl(resMdl).GetResNode(sNodeNames[9 + j]);
        unk3E[j] = node.IsValid() ? static_cast<u16>(node.GetID()) : 0;
    }
    for (j = 0; j < 4; j++) {
        node = nw4r::g3d::ResMdl(resMdl).GetResNode(sNodeNames[13 + j]);
        unk46[j] = node.IsValid() ? static_cast<u16>(node.GetID()) : 0;
    }
    char safeNodeName[32];
    char nodeName[32];
    num = 0;
    count = 0;
    for (i = 0;; i++) {
        sprintf(nodeName, "Item%dN", i);
        sprintf(safeNodeName, "Item%dE", i);
        bool isFound = nw4r::g3d::ResMdl(resMdl).GetResNode(nodeName).IsValid() && nw4r::g3d::ResMdl(resMdl).GetResNode(safeNodeName).IsValid();
        if (!isFound) {
            break;
        }
        count++;
    }
    if (count != 0) {
        unk50 = new (Heaps::StageInstance) u16[count * 2];
        u8 itemPosCount = count;
        for (j = 0;; j++) {
            sprintf(nodeName, "Item%dN", j);
            sprintf(safeNodeName, "Item%dE", j);
            bool isFound = nw4r::g3d::ResMdl(resMdl).GetResNode(nodeName).IsValid() && nw4r::g3d::ResMdl(resMdl).GetResNode(safeNodeName).IsValid();
            if (isFound) {
                node = nw4r::g3d::ResMdl(resMdl).GetResNode(nodeName);
                unk50[num * 2] = node.IsValid() ? static_cast<u16>(node.GetID()) : 0;
                node = nw4r::g3d::ResMdl(resMdl).GetResNode(safeNodeName);
                unk50[num * 2 + 1] = node.IsValid() ? static_cast<u16>(node.GetID()) : 0;
                num++;
            }
            if (num == itemPosCount) {
                break;
            }
        }
    }
    m_itemPosCount = count;
    for (j = 0; j < 5; j++) {
        node = nw4r::g3d::ResMdl(resMdl).GetResNode(sNodeNames[17 + j]);
        unk56[j] = node.IsValid() ? static_cast<u16>(node.GetID()) : 0;
    }
    update();
}

stPositions::~stPositions() {
    if (unk50) {
        delete unk50;
    }
    if (unk4 == 1) {
        if (m_scnMdl) {
            m_scnMdl->Destroy();
        }
        if (unk10) {
            unk10->Destroy();
        }
    }
    if (unk0) {
        delete unk0;
    }
}

void stPositions::update() {
    if (m_scnMdl) {
        nw4r::g3d::AnmObjChrRes* anmObj = static_cast<nw4r::g3d::AnmObjChrRes*>(
            static_cast<void*>(m_scnMdl->GetAnmObj(nw4r::g3d::ScnMdlSimple::ANMOBJTYPE_CHR)));
        if (anmObj) {
            anmObj->SetUpdateRate(g_GameGlobal->m_stageData->m_motionRatio * g_GameGlobal->m_stageData->m_motionSubRatio);
        }
        static_cast<nw4r::g3d::ScnObj*>(m_scnMdl)->G3dProc(1, 0, 0);
        static_cast<nw4r::g3d::ScnObj*>(m_scnMdl)->G3dProc(8, 0, 0);
    }
}

// Componentwise minimum and maximum of two points with paired singles.
static inline void addCenter(Vec3f* pos, const Vec3f* center) {
    Vec3fAdd(pos, pos, center);
}

static inline void getNodePos(nw4r::g3d::ScnMdlSimple* mdl, u32 n, Vec3f* out, const Vec3f* c) {
 Matrix mtx(true);
 mdl->GetScnMtxPos(&mtx, nw4r::g3d::ScnObj::MTX_WORLD, n);
 mtx.getPosition(out);
 addCenter(out, c);
}

static inline void setRect(Rect2D* range, float left, float right, float up, float down) {
    range->m_left = left;
    range->m_right = right;
    range->m_up = up;
    range->m_down = down;
}

static inline void addOffset(Vec3f* pos, const Vec3f* offset) {
    Vec3f sum;
    Vec3fAdd(&sum, offset, pos);
    *pos = sum;
}

static inline void vec3fMin(register const Vec3f* a, register const Vec3f* b, register Vec3f* out) {
    register float aXY, bXY, aZ, bZ, dXY, dZ, rXY, rZ;
    asm {
        psq_l aXY, 0(a), 0, 0
        psq_l bXY, 0(b), 0, 0
        psq_l aZ, 8(a), 1, 0
        psq_l bZ, 8(b), 1, 0
        ps_sub dXY, aXY, bXY
        ps_sub dZ, aZ, bZ
        ps_sel rXY, dXY, bXY, aXY
        ps_sel rZ, dZ, bZ, aZ
        psq_st rXY, 0(out), 0, 0
        psq_st rZ, 8(out), 1, 0
    }
}

static inline void vec3fMax(register const Vec3f* a, register const Vec3f* b, register Vec3f* out) {
    register float aXY, bXY, aZ, bZ, dXY, dZ, rXY, rZ;
    asm {
        psq_l aXY, 0(a), 0, 0
        psq_l bXY, 0(b), 0, 0
        psq_l aZ, 8(a), 1, 0
        psq_l bZ, 8(b), 1, 0
        ps_sub dXY, aXY, bXY
        ps_sub dZ, aZ, bZ
        ps_sel rXY, dXY, aXY, bXY
        ps_sel rZ, dZ, aZ, bZ
        psq_st rXY, 0(out), 0, 0
        psq_st rZ, 8(out), 1, 0
    }
}

// HYPOTHESIS: the camera center is the scene-model node position plus the stage center, and the stage offset once
// the node has been found.
void stPositions::getCameraCenter(Vec3f* pos) {
    u32 found = 0;
    if (unk4 == 1) {
        Matrix mtx(true);
        found = m_scnMdl->GetScnMtxPos(&mtx, nw4r::g3d::ScnObj::MTX_WORLD, m_0x2c);
        mtx.getPosition(pos);
        Vec3fAdd(pos, pos, &m_centerPos);
        if (found == 1) {
            Vec3f sum = *pos + m_offsetPos;
            *pos = sum;
        }
    }
    if (found == 0) {
        pos->m_x = 0.0f;
        pos->m_y = 20.0f;
        pos->m_z = 0.0f;
    }
}

// TODO(match): the original takes the minimum and maximum of the two limits with paired singles (ps_sub / ps_sel), which
// the compiler does not emit from C++; the limits are compared as scalars here.
void stPositions::getCameraRange(Rect2D* range) {
    if (unk61 == 1) {
        const Rect2D& d = sDefaultAdvPositions.m_ranges.m_camera;
            setRect(range, d.m_left, d.m_right, d.m_up, d.m_down);
    } else if (unk4 == 1) {
        Vec3f limit0;
        Vec3f limit1;
        Vec3f lo;
        Vec3f hi;
        Vec3f center;
        center.m_x = center.m_y = center.m_z = 0.0f;
        Matrix limit0Mtx(true);
        m_scnMdl->GetScnMtxPos(&limit0Mtx, nw4r::g3d::ScnObj::MTX_WORLD, unk2E[0]);
        limit0Mtx.getPosition(&limit0);
        Vec3fAdd(&limit0, &limit0, &m_centerPos);
        Matrix limit1Mtx(true);
        m_scnMdl->GetScnMtxPos(&limit1Mtx, nw4r::g3d::ScnObj::MTX_WORLD, unk2E[1]);
        limit1Mtx.getPosition(&limit1);
        Vec3fAdd(&limit1, &limit1, &m_centerPos);
        getNodePos(m_scnMdl, m_0x2c, &center, &m_centerPos);
        vec3fMin(&limit0, &limit1, &lo);
        vec3fMax(&limit0, &limit1, &hi);
        setRect(range, lo.m_x - center.m_x, hi.m_x - center.m_x, hi.m_y - center.m_y, lo.m_y - center.m_y);
    } else {
        const Rect2D& d = sDefaultPositions.m_ranges.m_camera;
            setRect(range, d.m_left, d.m_right, d.m_up, d.m_down);
    }
}

// TODO(match): see getCameraRange.
void stPositions::getDeadRange(Rect2D* range) {
    if (unk61 == 1) {
        gfCameraManager* cameraManager = gfCameraManager::getManager();
        if (!unk62 && cameraManager != NULL) {
            gfCamera* camera = cameraManager->getCamera(0);
            float distance = camera->unkCC;
            float fov = camera->unkD0;
            float halfHeight = distance * static_cast<float>(tan(0.5f * fov));
            float aspect = camera->m_aspect;
            float halfWidth = halfHeight * aspect + 80.0f;
            unk0->m_ranges.m_dead.m_left = -halfWidth + m_centerPos.m_x;
            unk0->m_ranges.m_dead.m_right = halfWidth + m_centerPos.m_x;
            unk0->m_ranges.m_dead.m_up = (halfHeight + m_centerPos.m_y) + 100.0f;
            unk0->m_ranges.m_dead.m_down = (-halfHeight + m_centerPos.m_y) - 100.0f;
            const Rect2D& dead = unk0->m_ranges.m_dead;
            setRect(range, dead.m_left, dead.m_right, dead.m_up, dead.m_down);
        } else {
            const Rect2D& d = sDefaultAdvPositions.m_ranges.m_dead;
            setRect(range, d.m_left, d.m_right, d.m_up, d.m_down);
        }
    } else if (unk4 == 1) {
        Vec3f limit0;
        Vec3f limit1;
        Vec3f lo;
        Vec3f hi;
        Vec3f center;
        center.m_x = center.m_y = center.m_z = 0.0f;
        Matrix limit0Mtx(true);
        m_scnMdl->GetScnMtxPos(&limit0Mtx, nw4r::g3d::ScnObj::MTX_WORLD, unk32[0]);
        limit0Mtx.getPosition(&limit0);
        Vec3fAdd(&limit0, &limit0, &m_centerPos);
        Matrix limit1Mtx(true);
        m_scnMdl->GetScnMtxPos(&limit1Mtx, nw4r::g3d::ScnObj::MTX_WORLD, unk32[1]);
        limit1Mtx.getPosition(&limit1);
        Vec3fAdd(&limit1, &limit1, &m_centerPos);
        getNodePos(m_scnMdl, m_0x2c, &center, &m_centerPos);
        vec3fMin(&limit0, &limit1, &lo);
        vec3fMax(&limit0, &limit1, &hi);
        setRect(range, lo.m_x - center.m_x, hi.m_x - center.m_x, hi.m_y - center.m_y, lo.m_y - center.m_y);
    } else {
        const Rect2D& d = sDefaultPositions.m_ranges.m_dead;
            setRect(range, d.m_left, d.m_right, d.m_up, d.m_down);
    }
}

// TODO(match): see getCameraRange. The dead range in stage coordinates.
void stPositions::getCollisionRange(Rect2D* range) {
    if (unk61 == 1) {
        getDeadRange(range);
        Vec3f center;
        center.m_x = center.m_y = center.m_z = 0.0f;
        u32 found = 0;
        if (unk4 == 1) {
            Matrix mtx(true);
            found = m_scnMdl->GetScnMtxPos(&mtx, nw4r::g3d::ScnObj::MTX_WORLD, m_0x2c);
            mtx.getPosition(&center);
            Vec3fAdd(&center, &center, &m_centerPos);
            if (found == 1) {
                addOffset(&center, &m_offsetPos);
            }
        }
        if (found == 0) {
            center.m_x = 0.0f;
            center.m_y = 20.0f;
            center.m_z = 0.0f;
        }
        range->m_left += center.m_x;
        range->m_right += center.m_x;
        range->m_up += center.m_y;
        range->m_down += center.m_y;
    } else if (unk4 == 1) {
        Vec3f limit0;
        Vec3f limit1;
        Matrix limit0Mtx(true);
        m_scnMdl->GetScnMtxPos(&limit0Mtx, nw4r::g3d::ScnObj::MTX_WORLD, unk32[0]);
        limit0Mtx.getPosition(&limit0);
        Vec3fAdd(&limit0, &limit0, &m_centerPos);
        Matrix limit1Mtx(true);
        m_scnMdl->GetScnMtxPos(&limit1Mtx, nw4r::g3d::ScnObj::MTX_WORLD, unk32[1]);
        limit1Mtx.getPosition(&limit1);
        Vec3fAdd(&limit1, &limit1, &m_centerPos);
        Vec3f lo;
        Vec3f hi;
        vec3fMin(&limit0, &limit1, &lo);
        vec3fMax(&limit0, &limit1, &hi);
        setRect(range, lo.m_x, hi.m_x, hi.m_y, lo.m_y);
    } else {
        const Rect2D& d = sDefaultPositions.m_ranges.m_dead;
        setRect(range, d.m_left, d.m_right, d.m_up, d.m_down);
    }
}

void stPositions::getItemPos(u32 index, Vec3f* pos, Vec3f* safePos) {
    pos->m_x = pos->m_y = pos->m_z = 0.0f;
    safePos->m_x = safePos->m_y = safePos->m_z = 0.0f;
    if (index < m_itemPosCount && unk4 == 1) {
        u8 i = index;
        Matrix mtx(true);
        m_scnMdl->GetScnMtxPos(&mtx, nw4r::g3d::ScnObj::MTX_WORLD, unk50[i * 2]);
        mtx.getPosition(pos);
        Vec3fAdd(pos, pos, &m_centerPos);
        Matrix mtx2(true);
        m_scnMdl->GetScnMtxPos(&mtx2, nw4r::g3d::ScnObj::MTX_WORLD, unk50[i * 2 + 1]);
        mtx2.getPosition(safePos);
        Vec3fAdd(safePos, safePos, &m_centerPos);
    }
}

// HYPOTHESIS: an inline of the random choice (getItemPos itself takes the index as a word and checks it before the cast).
static inline void getItemPosAt(stPositions* positions, u8 index, Vec3f* pos, Vec3f* safePos) {
    pos->m_x = pos->m_y = pos->m_z = 0.0f;
    safePos->m_x = safePos->m_y = safePos->m_z = 0.0f;
    if (index < positions->m_itemPosCount && positions->unk4 == 1) {
        u8 i = index;
        Matrix mtx(true);
        positions->m_scnMdl->GetScnMtxPos(&mtx, nw4r::g3d::ScnObj::MTX_WORLD, positions->unk50[i * 2]);
        mtx.getPosition(pos);
        *pos += positions->m_centerPos;
        Matrix mtx2(true);
        positions->m_scnMdl->GetScnMtxPos(&mtx2, nw4r::g3d::ScnObj::MTX_WORLD, positions->unk50[i * 2 + 1]);
        mtx2.getPosition(safePos);
        *safePos += positions->m_centerPos;
    }
}

void stPositions::getRandItemPos(Vec3f* pos) {
    u8 count = m_itemPosCount;
    u8 index = count * randf();
    Vec3f itemPos;
    Vec3f safePos;
    getItemPosAt(this, index, &itemPos, &safePos);
    Vec3fBlend(pos, &itemPos, &safePos, randf());
}

// The advance mode test of ad_ft_event.cpp (same inline, compared as words here).
static inline bool isAdvModeNoStarWarp(gmAdvData* adv) {
    if (adv != NULL && (static_cast<u32>(adv->m_mode) == 1 || static_cast<u32>(adv->m_mode) == 2 || static_cast<u32>(adv->m_mode) == 3)) {
        return true;
    }
    return false;
}

void stPositions::getPlayerStartPos(int index, Vec3f* pos) {
    if (index < 0 || index > 3) {
        pos->m_x = pos->m_y = pos->m_z = 0.0f;
        return;
    }
    if (unk61 == 1 && !isAdvModeNoStarWarp(g_GameGlobal->m_advData)) {
        if (unk4 == 1) {
            Matrix mtx(true);
            m_scnMdl->GetScnMtxPos(&mtx, nw4r::g3d::ScnObj::MTX_WORLD, unk36[index]);
            mtx.getPosition(pos);
        } else {
            pos->m_x = sDefaultAdvPositions.m_playerStart.m_pos[index].m_x;
            pos->m_y = sDefaultAdvPositions.m_playerStart.m_pos[index].m_y;
            pos->m_z = sDefaultAdvPositions.m_playerStart.m_pos[index].m_z;
        }
    } else if (unk4 == 1) {
        Matrix mtx(true);
        m_scnMdl->GetScnMtxPos(&mtx, nw4r::g3d::ScnObj::MTX_WORLD, unk36[index]);
        mtx.getPosition(pos);
        Vec3fAdd(pos, pos, &m_centerPos);
    } else {
        pos->m_x = sDefaultPositions.m_playerStart.m_pos[index].m_x;
        pos->m_y = sDefaultPositions.m_playerStart.m_pos[index].m_y;
        pos->m_z = sDefaultPositions.m_playerStart.m_pos[index].m_z;
        OSReport("FighterStartPos is Dummy DATA!!!\n");
    }
}

void stPositions::getPlayerReStartPos(int index, Vec3f* pos) {
    if (index < 0 || index > 3) {
        pos->m_x = pos->m_y = pos->m_z = 0.0f;
        return;
    }
    bool isAdv = false;
    if (g_GameGlobal->m_advData->m_mode == 1 || g_GameGlobal->m_advData->m_mode == 2 || g_GameGlobal->m_advData->m_mode == 3) {
        isAdv = true;
    }
    if (unk61 == 1 && !isAdv) {
        if (unk4 == 1) {
            Matrix mtx(true);
            m_scnMdl->GetScnMtxPos(&mtx, nw4r::g3d::ScnObj::MTX_WORLD, unk3E[index]);
            mtx.getPosition(pos);
            Vec3fAdd(pos, pos, &m_centerPos);
        } else {
            pos->m_x = sDefaultAdvPositions.m_playerReStart.m_pos[index].m_x;
            pos->m_y = sDefaultAdvPositions.m_playerReStart.m_pos[index].m_y;
            pos->m_z = sDefaultAdvPositions.m_playerReStart.m_pos[index].m_z;
            Vec3f sum = *pos + m_centerPos;
            *pos = sum;
        }
    } else if (unk4 == 1) {
        Matrix mtx(true);
        m_scnMdl->GetScnMtxPos(&mtx, nw4r::g3d::ScnObj::MTX_WORLD, unk3E[index]);
        mtx.getPosition(pos);
        Vec3fAdd(pos, pos, &m_centerPos);
    } else {
        pos->m_x = sDefaultPositions.m_playerReStart.m_pos[index].m_x;
        pos->m_y = sDefaultPositions.m_playerReStart.m_pos[index].m_y;
        pos->m_z = sDefaultPositions.m_playerReStart.m_pos[index].m_z;
        OSReport("FighterReStartPos is Dummy DATA!!!\n");
    }
}

void stPositions::getTrainerStartPos(u32 trainerIndex, Vec3f* pos) {
    int index = trainerIndex;
    if (index < 0 || index > 3) {
        pos->m_x = pos->m_y = pos->m_z = 0.0f;
    } else if (unk61 == 1) {
        if (unk4 == 1) {
            Matrix mtx(true);
            m_scnMdl->GetScnMtxPos(&mtx, nw4r::g3d::ScnObj::MTX_WORLD, unk46[index]);
            mtx.getPosition(pos);
        } else {
            pos->m_x = sDefaultAdvPositions.m_trainerStart.m_pos[index].m_x;
            pos->m_y = sDefaultAdvPositions.m_trainerStart.m_pos[index].m_y;
            pos->m_z = sDefaultAdvPositions.m_trainerStart.m_pos[index].m_z;
        }
    } else if (unk4 == 1) {
        Matrix mtx(true);
        m_scnMdl->GetScnMtxPos(&mtx, nw4r::g3d::ScnObj::MTX_WORLD, unk46[index]);
        mtx.getPosition(pos);
        Vec3fAdd(pos, pos, &m_centerPos);
    } else {
        pos->m_x = sDefaultPositions.m_trainerStart.m_pos[index].m_x;
        pos->m_y = sDefaultPositions.m_trainerStart.m_pos[index].m_y;
        pos->m_z = sDefaultPositions.m_trainerStart.m_pos[index].m_z;
        OSReport("TrainerStartPos is Dummy DATA!!!\n");
    }
}

void stPositions::getKirifudaPos(u32 index, Vec3f* pos) {
    pos->m_x = pos->m_y = pos->m_z = 0.0f;
    if (index < 7) {
        switch (static_cast<int>(index)) {
        case 0:
        case 1:
            if (unk4 == 1) {
                Matrix mtx(true);
                m_scnMdl->GetScnMtxPos(&mtx, nw4r::g3d::ScnObj::MTX_WORLD, unk56[0]);
                mtx.getPosition(pos);
                Vec3fAdd(pos, pos, &m_centerPos);
            } else {
                pos->m_x = sDefaultPositions.m_kirifuda.m_pos[0].m_x;
                pos->m_y = sDefaultPositions.m_kirifuda.m_pos[0].m_y;
                pos->m_z = sDefaultPositions.m_kirifuda.m_pos[0].m_z;
            }
            break;
        case 2:
            if (unk4 == 1) {
                Matrix mtx(true);
                m_scnMdl->GetScnMtxPos(&mtx, nw4r::g3d::ScnObj::MTX_WORLD, unk56[1]);
                mtx.getPosition(pos);
                Vec3fAdd(pos, pos, &m_centerPos);
            } else {
                pos->m_x = sDefaultPositions.m_kirifuda.m_pos[1].m_x;
                pos->m_y = sDefaultPositions.m_kirifuda.m_pos[1].m_y;
                pos->m_z = sDefaultPositions.m_kirifuda.m_pos[1].m_z;
            }
            break;
        case 3:
            if (unk4 == 1) {
                Matrix mtx(true);
                m_scnMdl->GetScnMtxPos(&mtx, nw4r::g3d::ScnObj::MTX_WORLD, unk56[2]);
                mtx.getPosition(pos);
                Vec3fAdd(pos, pos, &m_centerPos);
            } else {
                pos->m_x = sDefaultPositions.m_kirifuda.m_pos[2].m_x;
                pos->m_y = sDefaultPositions.m_kirifuda.m_pos[2].m_y;
                pos->m_z = sDefaultPositions.m_kirifuda.m_pos[2].m_z;
            }
            break;
        case 4:
            if (unk4 == 1) {
                Matrix mtx(true);
                m_scnMdl->GetScnMtxPos(&mtx, nw4r::g3d::ScnObj::MTX_WORLD, unk56[3]);
                mtx.getPosition(pos);
                Vec3fAdd(pos, pos, &m_centerPos);
            } else {
                pos->m_x = sDefaultPositions.m_kirifuda.m_pos[3].m_x;
                pos->m_y = sDefaultPositions.m_kirifuda.m_pos[3].m_y;
                pos->m_z = sDefaultPositions.m_kirifuda.m_pos[3].m_z;
            }
            break;
        case 5:
            if (unk4 == 1) {
                Matrix mtx(true);
                m_scnMdl->GetScnMtxPos(&mtx, nw4r::g3d::ScnObj::MTX_WORLD, unk56[4]);
                mtx.getPosition(pos);
                Vec3fAdd(pos, pos, &m_centerPos);
            } else {
                pos->m_x = sDefaultPositions.m_kirifuda.m_pos[4].m_x;
                pos->m_y = sDefaultPositions.m_kirifuda.m_pos[4].m_y;
                pos->m_z = sDefaultPositions.m_kirifuda.m_pos[4].m_z;
            }
            break;
        case 6:
            if (g_Stage != NULL) {
                switch (g_Stage->m_stageKind) {
            case Stages::BattleField:
            case Stages::BattleFieldS:
                pos->set(0.0f, 0.0f, -1700.0f);
                break;
            case Stages::FinalDestination:
                pos->set(0.0f, 0.0f, -1700.0f);
                break;
            case Stages::DelfinoPlaza:
                pos->set(0.0f, 0.0f, -1700.0f);
                break;
            case Stages::LuigiMansion:
                pos->set(0.0f, 0.0f, -1700.0f);
                break;
            case Stages::MushroomyKingdom:
                pos->set(0.0f, 0.0f, -1700.0f);
                break;
            case Stages::MarioCircuit:
                pos->set(80.0f, 130.0f, -1350.0f);
                break;
            case Stages::_75m:
                pos->set(0.0f, 70.0f, -250.0f);
                break;
            case Stages::RumbleFalls:
                pos->set(0.0f, 0.0f, -1700.0f);
                break;
            case Stages::PirateShip:
                pos->set(0.0f, 0.0f, -1700.0f);
                break;
            case Stages::BridgeOfEldin:
                pos->set(0.0f, 100.0f, -3400.0f);
                break;
            case Stages::Norfair:
                pos->set(0.0f, 0.0f, -1500.0f);
                break;
            case Stages::FrigateOrpheon:
                pos->set(0.0f, 0.0f, -1700.0f);
                break;
            case Stages::YoshiIsland:
                pos->set(0.0f, 0.0f, -1700.0f);
                break;
            case Stages::Halberd:
                pos->set(0.0f, 0.0f, -1700.0f);
                break;
            case Stages::LylatCruise:
                pos->set(0.0f, 0.0f, -1700.0f);
                break;
            case Stages::PokemonStadium2:
                pos->set(0.0f, 0.0f, -1700.0f);
                break;
            case Stages::SpearPillar:
                pos->set(0.0f, 0.0f, -1700.0f);
                break;
            case Stages::PortTown:
                pos->set(0.0f, 0.0f, -1700.0f);
                break;
            case Stages::Summit:
                pos->set(0.0f, 0.0f, -1700.0f);
                break;
            case Stages::FlatZone2:
                pos->set(0.0f, 0.0f, -1700.0f);
                break;
            case Stages::CastleSiege:
                pos->set(0.0f, 0.0f, -1700.0f);
                break;
            case Stages::WarioWare:
                pos->set(0.0f, 0.0f, -1700.0f);
                break;
            case Stages::DistantPlanet:
                pos->set(0.0f, 0.0f, -1300.0f);
                break;
            case Stages::Skyworld:
                pos->set(0.0f, 0.0f, -1700.0f);
                break;
            case Stages::MarioBros:
                pos->set(0.0f, 60.0f, -420.0f);
                break;
            case Stages::NewPorkCity:
                pos->set(0.0f, 0.0f, -1700.0f);
                break;
            case Stages::Smashville:
                pos->set(0.0f, 60.0f, -1350.0f);
                break;
            case Stages::ShadowMoses:
                pos->set(0.0f, 0.0f, -1700.0f);
                break;
            case Stages::GreenHillZone:
                pos->set(0.0f, 0.0f, -1700.0f);
                break;
            case Stages::PictoChat:
                pos->set(0.0f, 0.0f, -1700.0f);
                break;
            case Stages::Hanenbow:
                pos->set(0.0f, 0.0f, -1700.0f);
                break;
            case Stages::RainbowCruise:
                pos->set(0.0f, 0.0f, -1700.0f);
                break;
            case Stages::JungleJapes:
                pos->set(0.0f, 90.0f, -900.0f);
                break;
            case Stages::Temple:
                pos->set(0.0f, 0.0f, -1700.0f);
                break;
            case Stages::Brinstar:
                pos->set(0.0f, 0.0f, -1700.0f);
                break;
            case Stages::YoshiIslandMelee:
                pos->set(0.0f, 40.0f, -210.0f);
                break;
            case Stages::GreenGreens:
                pos->set(0.0f, 0.0f, -1700.0f);
                break;
            case Stages::Corneria:
                pos->set(0.0f, 0.0f, -1700.0f);
                break;
            case Stages::PokemonStadium:
                pos->set(0.0f, 0.0f, -1700.0f);
                break;
            case Stages::BigBlue:
                pos->set(0.0f, 0.0f, -1700.0f);
                break;
            case Stages::Onett:
                pos->set(0.0f, 0.0f, -1700.0f);
                break;
            case Stages::Builder:
                pos->set(0.0f, 0.0f, -1700.0f);
                break;
                default:
                    break;
                }
            }
            break;
        default:
            break;
        }
    }
}

// TODO: clean up, give variables real names
namespace jj_227B68 {
extern "C" void Destroy__Q34nw4r3g3d6G3dObjFv(void*);
extern "C" void __dl__FPv(void*);

extern "C" void fn_27_227B68(void* this_, u8 arg) {
    u8* self = (u8*)this_;
    if (self[4] == 1) {
        if (*(void**)(self + 0x0C))
            Destroy__Q34nw4r3g3d6G3dObjFv(*(void**)(self + 0x0C));
        if (*(void**)(self + 0x10))
            Destroy__Q34nw4r3g3d6G3dObjFv(*(void**)(self + 0x10));
    }
    if (*(void**)(self + 0x50))
        __dl__FPv(*(void**)(self + 0x50));
    ((stPositions*)this_)->fn_27_225A14();
    self[0x62] = arg;
    self[0x61] = 1;
}
}

