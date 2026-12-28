#include <gf/gf_heap_manager.h>
#include <gf/gf_task.h>
#include <if/if_mngr.h>
#include <memory.h>
#include <mu/mu_object.h>
#include <nw4r/g3d/g3d_resfile.h>
#include <nw4r/g3d/g3d_scngroup.h>
#include <nw4r/g3d/g3d_scnobj.h>
#include <types.h>

// Declaration-only call into the existing scene-group constructor.
extern "C" nw4r::g3d::ScnGroup* fn_801AB6CC(MEMAllocator* allocator, u32* size, u32 capacity);

// Final Smash window task for Pokemon Trainer, identified by its RTTI.
class IfPokemonFinalTask : public gfTask {
public:
    nw4r::g3d::ResFile m_resource;
    u32 unk44;
    nw4r::g3d::ScnGroup* m_group;
    MuObject* m_object[1];
    nw4r::g3d::ScnObj* m_sceneObject[1];

    IfPokemonFinalTask(void* resourceData);
    virtual ~IfPokemonFinalTask();
    virtual void processDefault();
    // MATCH-ONLY: create() calls this out of line; MWCC would otherwise inline it.
    void fn_27_38A09C(nw4r::g3d::ResFile* resource, int heap, int priority) __attribute__((never_inline));
    void fn_27_38A164(int index);
};
static_assert(sizeof(IfPokemonFinalTask) == 0x54, "Class is wrong size!");

struct PokemonFinalModelData {
    const char* name;
    u8 first;
    u8 end;
    u8 priority;
    u8 unk7;
};

static const PokemonFinalModelData s_pokemonFinalModelData[] = {
    { "InfWeapon0028_TopN", 0, 0, 0x80, 0 }
};

static MuAnimNameData s_pokemonFinalAnims[2] = {
    { 0.0f, 60.0f, 0, "InfWeapon0028_TopN__0", 3 },
    { 0.0f, 60.0f, 0, "InfWeapon0028_TopN__1", 3 },
};

// The original inlines the scene-group helpers of IfMngr into every caller.
inline void IfMngr::addGame2DObj(nw4r::g3d::ScnObj* object) {
    nw4r::g3d::ScnGroup* group = m_game2DGroup;
    group->Insert(group->sceneItemsCount, object);
}

inline void IfMngr::removeGame2DObj(nw4r::g3d::ScnObj* object) {
    if (m_game2DGroup != NULL) {
        m_game2DGroup->Remove(object);
    }
}

static char s_taskName[] = "IfPokemonFinal";

inline IfPokemonFinalTask::IfPokemonFinalTask(void* resourceData)
    : gfTask(s_taskName, Category_Info, 14, 6, true), m_resource(resourceData), unk44(0) {}

extern "C" IfPokemonFinalTask* fn_27_389E84(void* data, int heapType, int flag) {
    IfPokemonFinalTask* task = new (static_cast<Heaps::HeapType>(heapType)) IfPokemonFinalTask(data);
    nw4r::g3d::ResFile::Init(&task->m_resource);
    nw4r::g3d::ScnGroup* group = fn_801AB6CC(gfHeapManager::getMEMAllocator(static_cast<Heaps::HeapType>(heapType)), NULL, 1);
    task->unk2C_b1 = false;
    task->m_group = NULL;
    task->m_object[0] = NULL;
    task->m_sceneObject[0] = NULL;
    task->fn_27_38A09C(&task->m_resource, heapType, flag);
    task->m_group = group;
    nw4r::g3d::ScnObj* model = task->m_object[0]->m_sceneModel;
    group->Insert(group->sceneItemsCount, model);
    g_IfMngr->addGame2DObj(group);
    return task;
}

IfPokemonFinalTask::~IfPokemonFinalTask() {
    for (int i = 0; i < 1; i++) {
        if (m_sceneObject[i] != NULL) {
            m_sceneObject[i]->Destroy();
            m_sceneObject[i] = NULL;
        }
    }
    for (int i = 0; i < 1; i++) {
        if (m_object[i] != NULL) {
            delete m_object[i];
            m_object[i] = NULL;
        }
    }
    if (m_group != NULL) {
        g_IfMngr->removeGame2DObj(m_group);
        m_group->Destroy();
    }
}

void IfPokemonFinalTask::fn_27_38A09C(nw4r::g3d::ResFile* resource, int heap, int priority) {
    int i;
    int j;
    const PokemonFinalModelData* entry = s_pokemonFinalModelData;
    for (i = 0; i < 1; i++, entry++) {
        int count = entry->first < entry->end ? entry->end - entry->first : 1;
        for (j = 0; j < count; j++) {
            m_object[entry->first + j] = MuObject::create(resource, entry->name, entry->priority + priority, NULL, static_cast<Heaps::HeapType>(heap));
            m_object[entry->first + j]->m_modelAnim->setUpdateRate(0.0f);
        }
    }
}

void IfPokemonFinalTask::processDefault() {}

void IfPokemonFinalTask::fn_27_38A164(int index) {
    m_object[0]->setAnimName(&s_pokemonFinalAnims[index], true);
}
