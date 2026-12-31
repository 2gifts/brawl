#include <nw4r/g3d/g3d_resfile.h>
#include <nw4r/g3d/g3d_obj.h>
#include <gf/gf_heap_manager.h>
#include <nw4r/g3d/g3d_scnmdl.h>
#include <ty/ty_fig_listmng.h>
#include <gf/gf_file_io_handle.h>
#include <mu/menu.h>
#include <types.h>
#include <gf/gf_pad_system.h>
#include <mu/mu_prize_wnd.h>
#include <snd/snd_system.h>
#include <stdio.h>
#include <string.h>
#include <gm/gm_common.h>
#include <ty/ty_seal_listmng.h>
#include <ms/ms_message.h>

extern "C" int exchangeMuSelchkindToMuCharKind__6muMenuFiii(int selchKind);
extern "C" int getInfoMsgID__6muMenuFiii(int info);
extern "C" {
    void fn_800C11F0(muPrizeWndTask*);
    int fn_800C11F4(muPrizeWndTask*);
    void fn_800C137C(muPrizeWndTask*);
    int fn_800C1380(muPrizeWndTask*);
    void fn_800C15AC(muPrizeWndTask*);
    int fn_800C1890(muPrizeWndTask*);
}

typedef void (*PrizeInit)(muPrizeWndTask*);
typedef int (*PrizeMain)(muPrizeWndTask*);

struct PrizeStep {
    PrizeInit init;
    PrizeMain main;
};

static const PrizeStep s_steps[] = {
    {fn_800C11F0, fn_800C11F4},
    {fn_800C137C, fn_800C1380},
    {fn_800C15AC, muPrizeWndTask::mainStepAppearMain},
    {muPrizeWndTask::mainStepSelectingInit, muPrizeWndTask::mainStepSelectingMain},
    {muPrizeWndTask::mainStepLeaveInit, fn_800C1890},
    {NULL, NULL},
};

struct PrizeMusic {
    int unk0;
    int bgmId;
};

static const PrizeMusic s_music[] = {
    {4, 10344}, {4, 10344}, {4, 10344}, {4, 10344}, {4, 10344}, {4, 10344},
    {4, 10344}, {4, 10344}, {4, 10344}, {4, 10344}, {4, 10344}, {4, 10344},
    {4, 10344}, {4, 10344}, {3, 10347}, {3, 10347}, {3, 10347}, {3, 10347},
    {3, 10347}, {3, 10347}, {3, 10347}, {3, 10347}, {3, 10346}, {3, 10346},
    {3, 10346}, {3, 10346}, {2, 10344}, {2, 10344}, {2, 10346}, {2, 10346},
    {7, 10346}, {7, 10346}, {7, 10346}, {9, 10346}, {9, 10346}, {9, 10346},
    {9, 10346}, {9, 10346}, {9, 10346}, {8, 10346}, {8, 10346}, {8, 10346},
    {6, 10346}, {6, 10346}, {6, 10346}, {6, 10346}, {6, 10346}, {10, 10346},
    {10, 10346}, {10, 10346}, {10, 10346}, {10, 10346}, {10, 10346}, {10, 10346},
    {10, 10346}, {10, 10346}, {10, 10346}, {10, 10346}, {12, 10347}, {12, 10347},
    {13, 10346}, {13, 10346}, {13, 10346}, {13, 10346}, {13, 10346}, {13, 10346},
    {13, 10346}, {13, 10346}, {13, 10346}, {13, 10346}, {13, 10346}, {13, 10346},
    {13, 10346}, {13, 10346}, {13, 10346}, {11, 10346}, {11, 10347}, {11, 10346},
    {11, 10346}, {11, 10347}, {11, 10346}, {11, 10347}, {11, 10346}, {11, 10346},
    {11, 10346}, {11, 10346}, {11, 10346}, {11, 10347}, {11, 10347}, {11, 10347},
    {11, 10344}, {11, 10344}, {11, 10347}, {11, 10347}, {11, 10346}, {11, 10344},
    {11, 10346}, {11, 10344}, {12, 10344}, {12, 10344}, {12, 10344}, {12, 10344},
    {12, 10344}, {12, 10344}, {12, 10347}, {12, 10344}, {12, 10347}, {12, 10347},
    {12, 10347}, {13, 10346}, {13, 10346}, {13, 10346}, {13, 10346}, {13, 10347},
    {13, 10347}, {13, 10345}, {13, 10345}, {0, 10343}, {0, 10344}, {5, 10346},
    {5, 10346}, {1, 10346}, {1, 10346}, {5, 10346}, {5, 10347}, {5, 10344},
    {0, 10347}, {0, 10344}, {13, 10346}, {13, 10346}, {13, 10346}, {13, 10346},
    {13, 10346}, {13, 10346}, {13, 10346}, {13, 10346}, {13, 10346}, {13, 10346},
    {13, 10346}, {0, 10346}, {0, 10346},
};

static char s_taskName[] = "MuPrizeWnd";

struct PrizeModel {
    const char* name;
    u8 first;
    u8 end;
    u8 priority;
    u8 unk7;
};

static const PrizeModel s_models[] = {
    {"MenCmnPrize0000_TopN", 0, 0, 0, 0},
    {"MenCmnPrize0001_TopN", 1, 1, 2, 0},
    {"MenCmnPrize0002_TopN", 2, 2, 1, 0},
    {"MenCmnPrize0003_TopN", 3, 3, 1, 0},
    {"MenCmnPrize0004_TopN", 4, 4, 1, 0},
};

static const u8 s_visibleFrames[] = {0, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 0, 0};
extern "C" u8 s_sceneModel[4];

static char s_figureList[] = "/toy/fig/ty_fig_name_list.msbin";
static char s_sealList[] = "/toy/seal/ty_seal_name_list.msbin";
static char s_titleList[] = "/menu/msg/snd_title.msbin";
static char s_sealPath[] = "/toy/seal/%s";
static char s_bustPath[] = "/menu/common/char_bust_tex/MenSelchrFaceB%02d0.brres";

// TODO: clean up, give variables real names
namespace jj_800C001C {

extern "C" {
void* __ct__14muPrizeWndTaskFv(void*);
void fn_800B96E8(void*, int);
void createObjResFile__14muPrizeWndTaskFPCviPQ34nw4r3g3d7ResFilei(void*, void*, int, void*, int);
void fn_800C0670(void*, void*);
int changeAnimN__8MuObjectFiUlbb(void*, int, int, int, int);
}

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
extern "C" void* fn_800C001C(void* a0, void* a1, void* a2, int a3, void* a4, int a5)
{
    MEMAllocator* heap;
    unsigned char* tbl;
    int count;
    int i;
    char* obj = (char*)operator new(0x3D4, (Heaps::HeapType)0x2A);

    if (obj != 0) {
        obj = (char*)__ct__14muPrizeWndTaskFv(obj);
    }
    *(int*)(obj + 0x114) = a5;
    *(void**)(obj + 0x58) = a2;
    *(void**)(obj + 0x224) = a1;
    *(void**)(obj + 0x228) = a4;
    if (a4 != 0) {
        obj[0x2B4] = 1;
    }
    fn_800B96E8(obj + 0x60, 0xF0);
    createObjResFile__14muPrizeWndTaskFPCviPQ34nw4r3g3d7ResFilei(obj, (void*)s_models, 5, a0, a3);
    tbl = (unsigned char*)&s_sceneModel;
    heap = gfHeapManager::getMEMAllocator((Heaps::HeapType)0x2A);
    count = tbl[1] - tbl[0];
    if (count <= 0) {
        count = 1;
    }
    for (i = 0; i < count; i++) {
        void* model = ((void**)(obj + 0x40))[tbl[2] + i];
        void* r = nw4r::g3d::ScnMdlExpand::Construct(
            heap, 0, tbl[3], *(nw4r::g3d::ScnMdl**)((char*)model + 0x10));
        ((void**)(obj + 0x54))[tbl[0] + i] = r;
    }
    fn_800C0670(obj, a1);
    changeAnimN__8MuObjectFiUlbb(*(void**)(obj + 0x40), 2, 2, 0, 0);
    return obj;
}
}

// BYTES: MWCC folds the scene model loop away when the table is defined as const.
extern "C" __declspec(section ".sdata2") u8 s_sceneModel[] = {0, 0, 0, 2};

muPrizeWndTask::muPrizeWndTask()
    : gfTask(s_taskName, Category_Menu, 15, 8, true),
      unk58(NULL), unk5C(NULL), unk108(true), unk10C(5), unk110(6),
      unk114(0), unk118(0), unk21C(0), unk220(0), unk224(NULL), unk228(NULL),
      unk22C(0), unk230(0), unk2B4(false), unk2B8(NULL), unk2BC(NULL),
      unk2C0(NULL), unk344(NULL), unk348(NULL), unk3CC(-1), unk3D0(false) {
    unk2C_b1 = false;
    for (int i = 0; i < 5; i++) {
        unk40[i] = NULL;
    }
    unk54[0] = NULL;
    memset(unk11C, 0, sizeof(unk11C));
}

muPrizeWndTask7TexLoadFv::muPrizeWndTask7TexLoadFv() {}

muPrizeWndTask7TexLoadFv::~muPrizeWndTask7TexLoadFv() {}

namespace jj_800C0330 {
class MenuObject { char pad[0x5c]; public: virtual void method(int); };
extern "C" {
extern char __vt__14muPrizeWndTask[];
void __dt__21tySealListDataManagerFv(void*, int);
void __dt__5MuMsgFv(void*, int);
void __dt__24muPrizeWndTask7TexLoadFvFv(void*, int);
void __destroy_arr(void*, void (*)(void*, int), int, int);
void __dt__14gfFileIOHandleFv(void*, int);
void __dt__6gfTaskFv(void*, int);
void __dl__FPv(void*);
// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
void* __dt__14muPrizeWndTaskFv(unsigned char* self, int flag) {
 if (self) {
  *(void**)(self + 0x3c) = __vt__14muPrizeWndTask;
  if (!self[0x2b4]) {
   tyFigListDataManager* p = *(tyFigListDataManager**)(self + 0x228);
   if (p) delete p;
  }
  ((gfFileIOHandle*)(self + 0x22c))->cancelRequest();
  if (*(void**)(self + 0x230)) gfHeapManager::free(*(void**)(self + 0x230));
  int n;
  gfFileIOHandle* handle = (gfFileIOHandle*)(self + 0x234);
  unsigned char* cursor = self;
  for (int i = 0; i < 16; ++i, handle = (gfFileIOHandle*)((char*)handle + 8), cursor += 8) {
   handle->cancelRequest();
   if (*(void**)(cursor + 0x238)) gfHeapManager::free(*(void**)(cursor + 0x238));
  }
  if (*(void**)(self + 0x2b8)) __dt__21tySealListDataManagerFv(*(void**)(self + 0x2b8), 1);
  ((gfFileIOHandle*)(self + 0x2bc))->cancelRequest();
  if (*(void**)(self + 0x2c0)) gfHeapManager::free(*(void**)(self + 0x2c0));
  cursor = self + 0x2c4;
  handle = (gfFileIOHandle*)self;
  for (int j = 0; j < 16; ++j, cursor += 8, handle = (gfFileIOHandle*)((char*)handle + 8)) {
   ((gfFileIOHandle*)cursor)->cancelRequest();
   if (*(void**)((char*)handle + 0x2c8)) gfHeapManager::free(*(void**)((char*)handle + 0x2c8));
  }
  ((gfFileIOHandle*)(self + 0x344))->cancelRequest();
  if (*(void**)(self + 0x348)) gfHeapManager::free(*(void**)(self + 0x348));
  cursor = self;
  handle = (gfFileIOHandle*)(self + 0x34c);
  for (int k = 0; k < 16; ++k, handle = (gfFileIOHandle*)((char*)handle + 8), cursor += 8) {
   handle->cancelRequest();
   if (*(void**)(cursor + 0x350)) gfHeapManager::free(*(void**)(cursor + 0x350));
  }
  if (*(void**)(self + 0x5c)) __dt__5MuMsgFv(*(void**)(self + 0x5c), 1);
  nw4r::g3d::G3dObj* obj = *(nw4r::g3d::G3dObj**)(self + 0x54);
  if (obj) obj->Destroy();
  cursor = self;
  for (n = 0; n < 5; ++n, cursor += 4) {
   MenuObject* entry = *(MenuObject**)(cursor + 0x40);
   if (entry) { if (entry) entry->method(1); }
  }
  __destroy_arr(self + 0x34c, __dt__24muPrizeWndTask7TexLoadFvFv, 8, 16);
  __dt__14gfFileIOHandleFv(self + 0x344, -1);
  __destroy_arr(self + 0x2c4, __dt__24muPrizeWndTask7TexLoadFvFv, 8, 16);
  __dt__14gfFileIOHandleFv(self + 0x2bc, -1);
  __destroy_arr(self + 0x234, __dt__24muPrizeWndTask7TexLoadFvFv, 8, 16);
  __dt__14gfFileIOHandleFv(self + 0x22c, -1);
  __dt__6gfTaskFv(self, 0);
  if (flag > 0) __dl__FPv(self);
 }
 return self;
}
}
}

void muPrizeWndTask::createObjResFile(const void* models, int count,
                                     nw4r::g3d::ResFile* resFile, int priority) {
    int num;
    int i;
    int j;
    const PrizeModel* model =
        static_cast<const PrizeModel*>(models);
    for (i = 0; i < count; i++, model++) {
        num = 1;
        if (model->first < model->end) {
            num = model->end - model->first;
        }
        for (j = 0; j < num; j++) {
            MuObject* object = MuObject::create(resFile, model->name,
                model->priority + priority, NULL, Heaps::MenuInstance);
            unk40[model->first + j] = object;
            char animName[0x40];
            strcpy(animName, model->name);
            strcat(animName, "__0");
            object->changeAnimN(animName);
            if (object->m_modelAnim != NULL) {
                object->m_modelAnim->setUpdateRate(0.0f);
            }
        }
    }
}

namespace jj_800C0670 {
typedef unsigned char u8;
typedef unsigned int u32;

struct Inner { char pad[0x10]; void* m10; };
struct Self { char pad0[0x40]; Inner* p40; char pad1[0x18]; void* msg; };

extern "C" {
void* create__5MuMsgFUlQ25Heaps8HeapTypeUl(u32, u32, u32);
void allocMsgBuf__5MuMsgFUlUl(void*, u32, u32);
void setMsgData__5MuMsgFPv(void*, void*);
void attachScnMdlSimple__5MuMsgFUlPQ34nw4r3g3d12ScnMdlSimpleUlf(void*, u32, void*, u32, float);
void getWScale__5MuMsgFUlf(void*, u32, float);
void setFontColor__5MuMsgFUlUcUcUcUc(void*, u32, u8, u8, u8, u8);

// TODO: clean up, give variables real names
void fn_800C0670(Self* self, void* data) {
    Inner* p;
    void* msg = create__5MuMsgFUlQ25Heaps8HeapTypeUl(1, 0x2a, 0x2b);
    setMsgData__5MuMsgFPv(msg, data);
    self->msg = msg;
    allocMsgBuf__5MuMsgFUlUl(msg, 0x168, 4);
    p = self->p40;
    attachScnMdlSimple__5MuMsgFUlPQ34nw4r3g3d12ScnMdlSimpleUlf(msg, 0, p->m10, 0, 0.0625f);
    getWScale__5MuMsgFUlf(msg, 0, 48.0f);
    setFontColor__5MuMsgFUlUcUcUcUc(msg, 0, 0, 0, 0, 0xff);
    attachScnMdlSimple__5MuMsgFUlPQ34nw4r3g3d12ScnMdlSimpleUlf(msg, 1, p->m10, 1, 0.0625f);
    getWScale__5MuMsgFUlf(msg, 1, 48.0f);
    setFontColor__5MuMsgFUlUcUcUcUc(msg, 1, 0, 0, 0, 0xff);
    attachScnMdlSimple__5MuMsgFUlPQ34nw4r3g3d12ScnMdlSimpleUlf(msg, 2, p->m10, 2, 0.0625f);
    setFontColor__5MuMsgFUlUcUcUcUc(msg, 2, 0, 0, 0, 0xff);
    attachScnMdlSimple__5MuMsgFUlPQ34nw4r3g3d12ScnMdlSimpleUlf(msg, 3, p->m10, 3, 0.0625f);
    setFontColor__5MuMsgFUlUcUcUcUc(msg, 3, 0, 0, 0, 0xff);
}
}
}

namespace jj_800C07D0 {

extern "C" {
void* __nw__FUlQ25Heaps8HeapType(unsigned long, int);
void* __ct__20tyFigListDataManagerFb(void*, int);
void loadRequest__20tyFigListDataManagerFv(void*);
void readRequest__14gfFileIOHandleFPCcQ25Heaps8HeapTypeii(void* self, const char* name, int heap, int a, int b);
void* __ct__21tySealListDataManagerFb(void*, int);
void fn_800AD8F8(void*);
}

struct Elem {
    s32 id;
    u8 pad[0xC];
};

struct Self {
    u8 pad0[0x10C];
    s32 f10C;        // 0x10C
    u8 pad110[0xC];  // 0x110
    Elem elems[16];  // 0x11C
    s32 count;       // 0x21C
    u8 pad220[8];    // 0x220
    void* figManager; // 0x228
    gfFileIOHandle fh1; // 0x22C
    u8 pad230[0x84];    // 0x230
    u8 isLoaded;        // 0x2B4
    u8 pad2B5[3];
    void* obj2;         // 0x2B8
    gfFileIOHandle fh2; // 0x2BC
    u8 pad2C0[0x84];    // 0x2C0
    gfFileIOHandle fh3; // 0x344
};

static s32 hasId(const Self* s, s32 val) {
    for (s32 i = 0; i < s->count; i++) {
        if (s->elems[i].id == val) {
            return 1;
        }
    }
    return 0;
}

// TODO: clean up, give variables real names
extern "C" void fn_800C07D0(void* self) {
    Self* s = (Self*)self;

    if (hasId(s, 0)) {
        if (s->isLoaded == 0) {
            void* p = __nw__FUlQ25Heaps8HeapType(0x1468, 0x2A);
            if (p != 0) {
                p = __ct__20tyFigListDataManagerFb(p, 0);
            }
            s->figManager = p;
            loadRequest__20tyFigListDataManagerFv(p);
        }
        readRequest__14gfFileIOHandleFPCcQ25Heaps8HeapTypeii(&s->fh1, s_figureList, 0x2B, 0, 0);
    }

    if (hasId(s, 1)) {
        void* p = __nw__FUlQ25Heaps8HeapType(0x3EB4, 0x2A);
        if (p != 0) {
            p = __ct__21tySealListDataManagerFb(p, 0);
        }
        s->obj2 = p;
        fn_800AD8F8(p);
        readRequest__14gfFileIOHandleFPCcQ25Heaps8HeapTypeii(&s->fh2, s_sealList, 0x2B, 0, 0);
    }

    if (hasId(s, 2)) {
        readRequest__14gfFileIOHandleFPCcQ25Heaps8HeapTypeii(&s->fh3, s_titleList, 0x2B, 0, 0);
    }

    s->f10C = 0;
}
}

void muPrizeWndTask::processDefault() {
    fn_800B9984(&unk60);
    if (unk110 != unk10C) {
        if (s_steps[unk10C].init != NULL) {
            s_steps[unk10C].init(this);
        }
        unk110 = unk10C;
    }
    if (s_steps[unk10C].main != NULL) {
        unk10C = s_steps[unk10C].main(this);
    }
}

void muPrizeWndTask::openWnd(int index) {
    nw4r::g3d::ScnMdlExpand* group = unk54[0];
    muPrizeWndEntry& entry = prizeList[index];
    MuObject* window = unk40[0];
    int frameIndex;
    window->setFrameVisible(0.0f);
    window->setFrameMatCol(0.0f);
    group->Remove(unk40[1]->m_sceneModel);
    group->Remove(unk40[2]->m_sceneModel);
    group->Remove(unk40[3]->m_sceneModel);
    group->Remove(unk40[4]->m_sceneModel);
    unk5C->printf(0, "");
    unk5C->printf(1, "");
    unk5C->printf(2, "");
    unk5C->printf(3, "");
    switch (entry.unk0) {
    case 0:
        setWndFigurePrize(index);
        break;
    case 1:
        setWndSealPrize(index);
        break;
    case 2:
        setWndBGMPrize(index);
        break;
    case 3: {
        muPrizeWndTask7TexLoadFv& texture = unk34C[index];
        int characterKind;
        MuObject* character = unk40[4];
        characterKind = entry.unk8;
        nw4r::g3d::ScnMdlExpand* characterGroup = unk54[0];
        character->changeMaterialTex("Character_dammy_Mat", 0, &texture.unk4);
        character->changeMaterialTex("Character_dammy_shadow_Mat", 0, &texture.unk4);
        characterGroup->PushBack(character->m_sceneModel, "pos00");
        int menuKind = exchangeMuSelchkindToMuCharKind__6muMenuFiii(characterKind);
        int message = getInfoMsgID__6muMenuFiii(static_cast<u8>(gmRetIfKindMenukind(menuKind)));
        unk5C->printIndex(0, message, NULL);
        unk40[0]->setFrameVisible(6.0f);
        break;
    }
    case 4: {
        frameIndex = entry.unkC_word;
        unk5C->printIndex(0, entry.unk8, NULL);
        unk40[0]->setFrameVisible(s_visibleFrames[frameIndex]);
        break;
    }
    }
    if (entry.unk4 > 0) {
        g_sndSystem->stopBGM(0);
        g_sndSystem->playBGM(entry.unk4, 0, true);
    }
}


void muPrizeWndTask::setWndFigurePrize(int index) {
    // BYTES: these locals are declared (here and apart from their assignments) in the order of the native register and
    // stack assignment (declaration order, as wn_game_watch_octopus).
    nw4r::g3d::ScnMdlExpand* group;
    MuObject* figObj = unk40[2];
    u32 line;
    void* message;
    int pos;
    int end;
    u16 figId = prizeList[index].unk8_id;
    muPrizeWndTask7TexLoadFv& figTex = unk234[index];
    group = unk54[0];
    char texName[0x20];
    static_cast<tyFigListDataManager*>(unk228)->getBilTexNameFigId(figId, texName);
    figObj->changeMaterialTex(figObj->m_resMdl.GetResMat("Figure_dammy_Mat").ref().m_id, texName, &figTex.unk4);
    group->PushBack(unk40[1]->m_sceneModel, "pos00");
    group->PushBack(figObj->m_sceneModel, "pos00");
    nw4r::g3d::ResTex texture = static_cast<const nw4r::g3d::ResFile&>(figTex.unk4).GetResTex(texName);
    Vec2f texSize;
    texSize.m_x = 0.1f * (float)texture.ref().m_width;
    texSize.m_y = 0.1f * (float)texture.ref().m_height;
    tyFigListData* figData = static_cast<tyFigListDataManager*>(unk228)->getFigDataId(figId);
    const float* placement = reinterpret_cast<const float*>(figData->unk50); // HYPOTHESIS: offset (x, y) then scale (x, y)
    Vec2f offset;
    Vec2f scale(placement[2], placement[3]);
    Vec3f rotate;
    rotate.m_x = texSize.m_x * scale.m_x;
    rotate.m_y = texSize.m_y * scale.m_y;
    rotate.m_z = 1.0f;
    figObj->setRotate(&rotate);
    // BYTES: offset.y is read before offset.x and stored after it (in order, swapped and copy forms differ; as
    // hkAgent1nMachine_initInputAtTime).
    float offY = placement[1];
    offset.m_x = placement[0];
    offset.m_y = offY;
    Vec3f trans(offset.m_x, offset.m_y, 0.0f);
    figObj->setTrans(&trans);
    line = figData->unk14;
    message = unk230;
    int size;
    u32 textLength;
    char* text;
    char buffer[0x400];
    text = const_cast<char*>(unk5C->getMsgData(0x75, &size));
    memcpy(buffer, text, size);
    pos = size;
    Message::getPrintIndexData(message, line, &text, &textLength);
    memcpy(buffer + pos, text, textLength);
    end = pos + textLength;
    text = const_cast<char*>(unk5C->getMsgData(0x76, &size));
    memcpy(buffer + end, text, size);
    end += size;
    buffer[end] = 0;
    unk5C->printData(0, buffer, end + 1);
    unk40[0]->setFrameVisible(2.0f);
}


void muPrizeWndTask::setWndSealPrize(int index) {
    u16 sealId = prizeList[index].unk8_id;
    muPrizeWndTask7TexLoadFv& sealTex = unk2C4[index];
    MuObject* sealObj = unk40[3];
    // BYTES: the message locals are declared before group (native register assignment; declaration order).
    u32 line;
    void* message;
    int pos;
    int end;
    nw4r::g3d::ScnMdlExpand* group = unk54[0];
    sealObj->changeMaterialTex("Seal_dammy_Mat", 0, &sealTex.unk4);
    group->PushBack(sealObj->m_sceneModel, "pos00");
    nw4r::g3d::ResTex texture = static_cast<const nw4r::g3d::ResFile&>(sealTex.unk4).GetResTex(0);
    Vec3f rotate(0.1f * (float)texture.ref().m_width, 0.1f * (float)texture.ref().m_height, 1.0f);
    sealObj->setRotate(&rotate);
    void* sealData = static_cast<tySealListDataManager*>(unk2B8)->getSealDataId(sealId);
    line = static_cast<__typeof__(static_cast<tySealListDataManager*>(unk2B8)->unk0)>(sealData)->unkC;
    message = unk2C0;
    int size;
    u32 textLength;
    char* text;
    char buffer[0x400];
    text = const_cast<char*>(unk5C->getMsgData(0x77, &size));
    memcpy(buffer, text, size);
    pos = size;
    Message::getPrintIndexData(message, line, &text, &textLength);
    memcpy(buffer + pos, text, textLength);
    end = pos + textLength;
    text = const_cast<char*>(unk5C->getMsgData(0x78, &size));
    memcpy(buffer + end, text, size);
    end += size;
    buffer[end] = 0;
    unk5C->printData(0, buffer, end + 1);
    unk40[0]->setFrameVisible(1.0f);
}

#include <mu/mu_msg.h>
// TODO: clean up, give variables real names
namespace jj_800C1038 {
extern "C" {
extern char* lbl_805A01D8;
void* getBgmTitleDataPlayId__16sndBgmRateSystemFUl(void*, unsigned int);
void printData__5MuMsgFUlPCvi(MuMsg*, unsigned long, char*, unsigned long);
}
extern "C" void setWndBGMPrize__14muPrizeWndTaskFi(unsigned char* self, int index) {
    char buffer[1024];
    int size;
    unsigned long len;
    const char* text;
    unsigned long pos;
    unsigned char* p = self + index * 16;
    bool flag = p[0x128] != 0;
    void* message;
    unsigned long id = *(unsigned long*)((char*)getBgmTitleDataPlayId__16sndBgmRateSystemFUl(lbl_805A01D8, *(unsigned long*)(p + 0x124)) + 0x10);
    message = *(void**)(self + 0x348);
    text = (*(MuMsg**)(self + 0x5c))->getMsgData(0x79, &size);
    memcpy(buffer, text, (unsigned long)size);
    pos = (unsigned long)size;
    Message::getPrintIndexData(message, id, (char**)&text, &len);
    memcpy(buffer + pos, text, len);
    unsigned long end = pos + len;
    text = (*(MuMsg**)(self + 0x5c))->getMsgData(0x7a, &size);
    memcpy(buffer + end, text, (unsigned long)size);
    end += (unsigned long)size;
    buffer[end] = 0;
    printData__5MuMsgFUlPCvi(*(MuMsg**)(self + 0x5c), flag != 0, buffer, end + 1);
    if (flag) {
        (*(MuObject**)(self + 0x40))->setFrameMatCol(1.0f);
        (*(MuMsg**)(self + 0x5c))->printIndex(2, 0x8b, 0);
        (*(MuMsg**)(self + 0x5c))->printIndex(3, 0x8c, 0);
    }
    (*(MuObject**)(self + 0x40))->setFrameVisible(3.0f);
    if (flag) {
        float frame = 1.0f;
        (*(MuObject**)(self + 0x40))->setFrameMatCol(frame);
        self[0x108] = 1;
    }
}
}

bool muPrizeWndTask::appendPrizeList(const muPrizeWndEntry* entry) {
    if (unk21C >= 16) {
        return false;
    }
    prizeList[unk21C++] = *entry;
    return true;
}

// TODO: clean up, give variables real names
extern "C" void fn_800C11F0(muPrizeWndTask*) {}

namespace jj_800C11F4 {

extern "C" {
int isLoadFinish__21tySealListDataManagerFv(void*);
char* getSealDataId__21tySealListDataManagerFUl(void*, unsigned short);
}

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
extern "C" int fn_800C11F4(muPrizeWndTask* task)
{
    char* self = reinterpret_cast<char*>(task);
    if (*(tyFigListDataManager**)(self + 0x228) &&
        !(*(tyFigListDataManager**)(self + 0x228))->isLoadFinish()) {
        return *(int*)(self + 0x10c);
    }
    if (*(void**)(self + 0x2b8) &&
        !isLoadFinish__21tySealListDataManagerFv(*(void**)(self + 0x2b8))) {
        return *(int*)(self + 0x10c);
    }

    char names[0xa0];
    int i;
    char* entry = self + 0x11c;
    char* figHandle = self + 0x234;
    char* sealHandle = self + 0x2c4;
    char* faceHandle = self + 0x34c;
    i = 0;
    for (; i < *(int*)(self + 0x21c); ++i) {
        switch (*(int*)entry) {
        case 0: {
            (*(tyFigListDataManager**)(self + 0x228))->getBilTexFileNameFigId(
                *(unsigned short*)(entry + 8), names);
            ((gfFileIOHandle*)figHandle)->readRequest(names, (HeapType)0x2b, 0, 0);
            break;
        }
        case 1: {
            sprintf(names + 0x20, s_sealPath,
                *(char**)(getSealDataId__21tySealListDataManagerFUl(*(void**)(self + 0x2b8), *(unsigned short*)(entry + 8)) + 8));
            ((gfFileIOHandle*)sealHandle)->readRequest(names + 0x20, (HeapType)0x2b, 0, 0);
            break;
        }
        case 2:
            break;
        case 3: {
            sprintf(names + 0x60, s_bustPath, muMenu::exchangeGmCharacterKind2Something(
                muMenu::exchangeMuSelchkind2MuStockchkind(*(int*)(entry + 8))));
            ((gfFileIOHandle*)faceHandle)->readRequest(names + 0x60, (HeapType)0x2b, 0, 0);
            break;
        }
        }
        entry += 0x10;
        figHandle += 8;
        sealHandle += 8;
        faceHandle += 8;
    }
    return 1;
}
}

extern "C" void fn_800C137C(muPrizeWndTask*) {}

// TODO: clean up, give variables real names
namespace jj_800C1380 {

struct IOPair {
    gfFileIOHandle handle;
    void* buffer;
};

struct Entry {
    int type;
    char pad[0xC];
};

struct Self {
    char pad0[0x10C];
    int f10C;
    char pad110[0x11C - 0x110];
    Entry entries[16];
    int count21C;
    int index220;
    char pad224[0x22C - 0x224];
    IOPair single22C;
    IOPair arr234[17];
    IOPair single2BC;
    IOPair arr2C4[16];
    IOPair single344;
    IOPair arr34C[4];
};

// TODO: clean up, give variables real names
extern "C" int fn_800C1380(muPrizeWndTask* task) {
    Self* self = reinterpret_cast<Self*>(task);
    IOPair* p;
    int r0;
    int idx = self->index220;
    switch (self->entries[idx].type) {
    case 0:
        p = &self->arr234[idx];
        if (self->single22C.buffer == 0) {
            if (!self->single22C.handle.isReady()) { r0 = 0; goto done; }
            self->single22C.buffer = self->single22C.handle.getBuffer();
            self->single22C.handle.release();
        }
        if (p->buffer == 0) {
            if (!p->handle.isReady()) { r0 = 0; goto done; }
            p->buffer = p->handle.getBuffer();
            nw4r::g3d::ResFile::Init(&p->buffer);
            p->handle.release();
        }
        r0 = 1;
        break;
    case 1:
        p = &self->arr2C4[idx];
        if (self->single2BC.buffer == 0) {
            if (!self->single2BC.handle.isReady()) { r0 = 0; goto done; }
            self->single2BC.buffer = self->single2BC.handle.getBuffer();
            self->single2BC.handle.release();
        }
        if (p->buffer == 0) {
            if (!p->handle.isReady()) { r0 = 0; goto done; }
            p->buffer = p->handle.getBuffer();
            nw4r::g3d::ResFile::Init(&p->buffer);
            p->handle.release();
        }
        r0 = 1;
        break;
    case 2:
        if (self->single344.buffer == 0) {
            if (!self->single344.handle.isReady()) { r0 = 0; goto done; }
            self->single344.buffer = self->single344.handle.getBuffer();
            self->single344.handle.release();
        }
        r0 = 1;
        break;
    case 3:
        p = &self->arr34C[idx];
        if (p->buffer == 0) {
            if (!p->handle.isReady()) { r0 = 0; goto done; }
            p->buffer = p->handle.getBuffer();
            nw4r::g3d::ResFile::Init(&p->buffer);
            p->handle.release();
        }
        r0 = 1;
        break;
    default:
        r0 = 1;
        break;
    }
done:
    if (r0 != 0) {
        return 2;
    }
    return self->f10C;
}
}

namespace jj_800C15AC {

extern "C" void openWnd__14muPrizeWndTaskFi(void* self, int v);
extern "C" int changeAnimN__8MuObjectFiUlbb(void* p, int a, int b, int c, int d);

class VObj {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void target(void* a, void* b);
};

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
extern "C" void fn_800C15AC(muPrizeWndTask* task) {
    void* self = reinterpret_cast<void*>(task);
    char* s = (char*)self;
    *(int*)(s + 0x3cc) = g_sndSystem->getBGMId();
    openWnd__14muPrizeWndTaskFi(self, *(int*)(s + 0x220));
    {
        VObj* o = *(VObj**)(s + 0x58);
        o->target(*(void**)((char*)o + 0xe4), *(void**)(s + 0x54));
    }
    changeAnimN__8MuObjectFiUlbb(*(void**)(s + 0x40), 0, 1, 1, 0);
}
}

int muPrizeWndTask::mainStepAppearMain(muPrizeWndTask* task) {
    if (task->unk40[0]->isNodeAnimFinished()) {
        return 3;
    }
    return task->unk10C;
}

void muPrizeWndTask::mainStepSelectingInit(muPrizeWndTask* task) {
    task->unk118 = 0;
    task->unk3D0 = false;
}

int muPrizeWndTask::mainStepSelectingMain(muPrizeWndTask* task) {
    bool isYes = true;
    gfPadStatus pad;
    g_gfPadSystem->getSysPadStatus(0xF0, &pad);
    if (task->unk114 < 0) {
        return task->unk10C;
    }
    if (++task->unk118 < task->unk114) {
        return task->unk10C;
    }
    muPrizeWndEntry* entry = &task->prizeList[task->unk220];
    if (entry->unk0 == 2 && entry->unkC != 0) {
        bool old = task->unk108;
        bool selected = old;
        if (task->unk60.m_pressed & 1) {
            selected = true;
        }
        if (task->unk60.m_pressed & 2) {
            selected = false;
        }
        if (selected != old) {
            task->unk40[0]->setFrameMatCol(selected ? 1.0f : 2.0f);
            task->unk108 = selected;
            g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
        }
        isYes = !task->unk108;
    }
    if ((pad.m_buttonsPressedThisFrame.bits & 0x100) || (pad.m_buttonsPressedThisFrame.bits & 0x1000) || task->unk3D0) {
        if (isYes || task->unk3D0) {
            if (task->unk3CC != g_sndSystem->getBGMId()) {
                g_sndSystem->stopBGM(0);
            }
            return 4;
        }
        g_sndSystem->stopBGM(0);
        g_sndSystem->playBGM(entry->unk8, 0, true);
    }
    return task->unk10C;
}

void muPrizeWndTask::mainStepLeaveInit(muPrizeWndTask* task) {
    MuObject* object = task->unk40[0];
    char animName[0x40];
    const nw4r::g3d::ResMdlData& data = object->m_resMdl.ref();
    sprintf(animName, "%s__1", data.m_toName != 0 ? reinterpret_cast<const char*>(&data) + data.m_toName : NULL);
    object->changeNodeAnimN(animName);
    object->setFrameNode(0.0f);
    object->m_modelAnim->m_anmObjChrRes->SetUpdateRate(1.0f);
}

namespace jj_800C1890 {

extern "C" int isNodeAnimFinished__8MuObjectFv(void*);

class Object_vptr_0 {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13(void* p);
};

struct IOPair {
    gfFileIOHandle handle;
    void* buffer;
};

struct Entry {
    int type;
    char pad[0xC];
};

struct Self {
    char pad0[0x40];
    void* p40;
    char pad44[0x10];
    void* p54;
    Object_vptr_0* obj58;
    char pad5C[0x10C - 0x5C];
    int f10C;
    char pad110[0x11C - 0x110];
    Entry entries[16];
    int count21C;
    int index220;
    char pad224[0x22C - 0x224];
    IOPair single22C;
    IOPair arr234[17];
    IOPair single2BC;
    IOPair arr2C4[16];
    IOPair single344;
    IOPair arr34C[4];
};

// TODO: clean up, give variables real names
extern "C" int fn_800C1890(muPrizeWndTask* task) {
    Self* self = reinterpret_cast<Self*>(task);
    IOPair* p;
    int r0;

    if (isNodeAnimFinished__8MuObjectFv(self->p40) != 0) {
        self->obj58->slot13(self->p54);
        int idx = self->index220 + 1;
        self->index220 = idx;
        if (idx < self->count21C) {
            switch (self->entries[idx].type) {
            case 0:
                p = &self->arr234[idx];
                if (self->single22C.buffer == 0) {
                    if (!self->single22C.handle.isReady()) {
                        r0 = 0;
                        goto done;
                    }
                    self->single22C.buffer = self->single22C.handle.getBuffer();
                    self->single22C.handle.release();
                }
                if (p->buffer == 0) {
                    if (!p->handle.isReady()) {
                        r0 = 0;
                        goto done;
                    }
                    p->buffer = p->handle.getBuffer();
                    nw4r::g3d::ResFile::Init(&p->buffer);
                    p->handle.release();
                }
                r0 = 1;
                break;
            case 1:
                p = &self->arr2C4[idx];
                if (self->single2BC.buffer == 0) {
                    if (!self->single2BC.handle.isReady()) {
                        r0 = 0;
                        goto done;
                    }
                    self->single2BC.buffer = self->single2BC.handle.getBuffer();
                    self->single2BC.handle.release();
                }
                if (p->buffer == 0) {
                    if (!p->handle.isReady()) {
                        r0 = 0;
                        goto done;
                    }
                    p->buffer = p->handle.getBuffer();
                    nw4r::g3d::ResFile::Init(&p->buffer);
                    p->handle.release();
                }
                r0 = 1;
                break;
            case 2:
                if (self->single344.buffer == 0) {
                    if (!self->single344.handle.isReady()) {
                        r0 = 0;
                        goto done;
                    }
                    self->single344.buffer = self->single344.handle.getBuffer();
                    self->single344.handle.release();
                }
                r0 = 1;
                break;
            case 3:
                p = &self->arr34C[idx];
                if (p->buffer == 0) {
                    if (!p->handle.isReady()) {
                        r0 = 0;
                        goto done;
                    }
                    p->buffer = p->handle.getBuffer();
                    nw4r::g3d::ResFile::Init(&p->buffer);
                    p->handle.release();
                }
                r0 = 1;
                break;
            default:
                r0 = 1;
                break;
            }
done:
            int ret = 1;
            if (r0 != 0) {
                ret = 2;
            }
            return ret;
        } else {
            return 5;
        }
    } else {
        return self->f10C;
    }
}
}

void muPrizeWndTask::setBgmID(int index, muPrizeWndEntry* entry) {
    entry->unk4 = s_music[index].bgmId;
}

// TODO: clean up, give variables real names
namespace jj_800C1B20 {
extern "C" {


struct Entry {
    int pad[2];
    int key;   // 0x8
    int value; // 0xC
};

void fn_800C1B20(void* unused, Entry* p) {
    p->value = s_music[p->key].unk0;
}
}
}
