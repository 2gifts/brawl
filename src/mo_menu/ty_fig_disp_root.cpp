#include <gf/gf_camera.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_task.h>
#include <memory.h>
#include <types.h>
#include <nw4r/g3d/g3d_anmscn.h>
#include <nw4r/g3d/g3d_camera.h>
#include <nw4r/g3d/g3d_scnroot.h>

// The members of nw4r::g3d::ScnRoot that the shared header does not declare.
extern "C" void CalcVtx__Q34nw4r3g3d7ScnRootFv(nw4r::g3d::ScnRoot* root);
extern "C" void RemoveAnmScn__Q34nw4r3g3d7ScnRootFv(nw4r::g3d::ScnRoot* root);
extern "C" void G3DState_Invalidate__FUl(u32 flags);

// The root task of the figure display: it draws the two scene roots (the inner and the outer one).
class tyFigDisp1RootTask : public gfTask {
public:
    enum { RootNum = 2 };

    struct Entry {
        nw4r::g3d::ScnRoot* m_root;         // 0x0
        nw4r::g3d::AnmScnRes* m_anmScn;     // 0x4
    };

    Entry* m_entries;                       // 0x40

    tyFigDisp1RootTask(const char* name);
    virtual void renderPre();
    virtual void renderOpa();
    virtual void renderXlu();
    virtual ~tyFigDisp1RootTask();
    virtual void updateAnim();

    Entry* getEntry(int index) { return &m_entries[index]; }
    nw4r::g3d::ScnRoot* getRoot(int index) { return m_entries[index].m_root; }

    // Takes the scene animation of a root away.
    void removeScnAnm(int index) {
        Entry* entry = &m_entries[index];
        if (entry->m_anmScn != NULL) {
            RemoveAnmScn__Q34nw4r3g3d7ScnRootFv(entry->m_root);
            entry->m_anmScn->Destroy();
            entry->m_anmScn = NULL;
        }
    }

    // Destroys a root.
    void removeRoot(int index) {
        Entry* entry = &m_entries[index];
        if (entry->m_root != NULL) {
            entry->m_root->Destroy();
            entry->m_root = NULL;
        }
    }

    static tyFigDisp1RootTask* create();
    void setScnAnm(int index, void* anm);
    void addObj(int index, void* obj);
    void removeObj(int index, void* obj);
};
static_assert(sizeof(tyFigDisp1RootTask) == 0x44, "Class is wrong size!");

// The sizes that a scene root is made with.
struct tyFigRootSize {
    u32 m_objMax;       // the objects of the root itself
    u32 m_scnObjMax;    // the objects that can be drawn
};

static const tyFigRootSize s_rootSizes[tyFigDisp1RootTask::RootNum] = { { 10, 2000 }, { 3, 3 } };

// The camera of the camera manager that each scene root is seen through.
static const int s_rootCameras[tyFigDisp1RootTask::RootNum] = { 0, 5 };

inline tyFigDisp1RootTask::tyFigDisp1RootTask(const char* name) : gfTask(name, Category_Menu, 15, 8, true), m_entries(NULL) {
    unk2C_b1 = false;
    m_entries = static_cast<Entry*>(gfHeapManager::alloc(Heaps::MenuInstance, sizeof(Entry) * RootNum));
    int i;
    for (i = 0; i < RootNum; i++) {
        Entry* entry = getEntry(i);
        entry->m_root = NULL;
        entry->m_anmScn = NULL;
    }
    for (i = 0; i < RootNum; i++) {
        MEMAllocator* allocator = gfHeapManager::getMEMAllocator(Heaps::MenuInstance);
        Entry* entry = getEntry(i);
        entry->m_root = nw4r::g3d::ScnRoot::Construct(allocator, NULL, s_rootSizes[i].m_objMax, s_rootSizes[i].m_scnObjMax, 0x80, 0x80);
        entry->m_anmScn = NULL;
    }
}

tyFigDisp1RootTask* tyFigDisp1RootTask::create() {
    return new (Heaps::System) tyFigDisp1RootTask("FigDispRoot");
}

tyFigDisp1RootTask::~tyFigDisp1RootTask() {
    if (m_entries != NULL) {
        for (int i = 0; i < RootNum; i++) {
            removeScnAnm(i);
            removeRoot(i);
        }
        gfHeapManager::free(m_entries);
        m_entries = NULL;
    }
}

void tyFigDisp1RootTask::renderPre() {
    GXSetClipMode(GX_CLIP_ENABLE);
    for (int i = 0; i < RootNum; i++) {
        nw4r::g3d::ScnRoot* root = getRoot(i);
        if (root != NULL) {
            root->CalcWorld();
            root->CalcMaterial();
            CalcVtx__Q34nw4r3g3d7ScnRootFv(root);
            root->SetCurrentCamera(0);
            gfCamera* camera = gfCameraManager::getManager()->getCamera(s_rootCameras[i]);
            nw4r::g3d::Camera nwCamera = root->GetCamera(0);
            camera->setNwCamera(&nwCamera);
            root->CalcView();
            root->GatherDrawScnObj();
            root->ZSort();
        }
    }
    updateAnim();
}

void tyFigDisp1RootTask::renderOpa() {
    for (int i = 0; i < RootNum; i++) {
        nw4r::g3d::ScnRoot* root = getRoot(i);
        if (root != NULL) {
            G3DState_Invalidate__FUl(0x7FF);
            root->DrawOpa();
        }
    }
}

void tyFigDisp1RootTask::renderXlu() {
    for (int i = 0; i < RootNum; i++) {
        nw4r::g3d::ScnRoot* root = getRoot(i);
        if (root != NULL) {
            G3DState_Invalidate__FUl(0x7FF);
            root->DrawXlu();
        }
    }
}

void tyFigDisp1RootTask::updateAnim() {
    for (int i = 0; i < RootNum; i++) {
        Entry* entry = getEntry(i);
        if (entry->m_root != NULL) {
            entry->m_root->UpdateFrame();
        }
        if (entry->m_anmScn != NULL) {
            entry->m_anmScn->UpdateFrame();
        }
    }
}

void tyFigDisp1RootTask::setScnAnm(int index, void* anm) {
    Entry* entry;
    MEMAllocator* allocator = gfHeapManager::getMEMAllocator(Heaps::MenuInstance);
    entry = &m_entries[index];
    if (entry->m_anmScn != NULL) {
        RemoveAnmScn__Q34nw4r3g3d7ScnRootFv(entry->m_root);
        entry->m_anmScn->Destroy();
        entry->m_anmScn = NULL;
    }
    entry->m_anmScn = nw4r::g3d::AnmScnRes::Construct(allocator, NULL, *static_cast<nw4r::g3d::ResAnmScn*>(anm), false);
    nw4r::g3d::ScnRoot* root = entry->m_root;
    root->SetAnmScn(entry->m_anmScn);
    root->CalcWorld();
    if (index == 1) {
        gfCamera* camera = gfCameraManager::getManager()->getCamera(s_rootCameras[index]);
        camera->setFromNwCameraAllParam(&root->GetCamera(0));
        camera->calc();
        camera->setNwCamera(&root->GetCamera(0));
    }
}

void tyFigDisp1RootTask::addObj(int index, void* obj) {
    nw4r::g3d::ScnRoot* root = m_entries[index].m_root;
    root->Insert(root->Size(), static_cast<nw4r::g3d::ScnObj*>(obj));
}

void tyFigDisp1RootTask::removeObj(int index, void* obj) {
    m_entries[index].m_root->Remove(static_cast<nw4r::g3d::ScnObj*>(obj));
}

// Takes all objects out of a scene root.
extern "C" void fn_2_85EC(tyFigDisp1RootTask* task, int index) {
    nw4r::g3d::ScnRoot* root = task->m_entries[index].m_root;
    while (!root->Empty()) {
        root->PopBack();
    }
}
