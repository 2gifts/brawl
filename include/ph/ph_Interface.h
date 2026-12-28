#pragma once

#include <gf/gf_heap_manager.h>
#include <gf/gf_task.h>
#include <havok/hkArray.h>
#include <ph/ph_2ndary_controller.h>

class ph2ndaryWorld;
struct hkThreadMemory;
struct hkWorld;
class phIKController; // HYPOTHESIS: IK controller class, owned by the ph_ik_* units

// Physics system task (gfTask, category Physics). Singleton behind s_instance.
// Storage of a controller list; released with the task. HYPOTHESIS: an hkArray whose constructor is not used.
struct phControllerArray : hkArrayBase {
    ~phControllerArray() {
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            hkThreadMemory::s_instance->deallocateChunk(m_data, getCapacity() * sizeof(void*), 0x15);
        }
    }
    int getCapacity() const {
        return m_capacityAndFlags & CAPACITY_MASK;
    }
};

// Settings bytes of the physics task; destroying them clears the instance pointer.
struct phInterfaceFlags {
    u8 m_values[8];
    inline ~phInterfaceFlags(); // defined in ph_Interface.cpp, the only unit that destroys the task
};

class phInterface : public gfTask {
public:
    phInterface();
    ~phInterface();

    void deleteInstance();
    void init();
    void removeHavokSystem();
    void initialize();
    void processDefault();
    void renderDebug();
    static void notifiAllEndCalcWorldTimingC(); // HYPOTHESIS: static, gfSceneRoot::renderPre calls it without an instance

    // Memory hooks handed to Havok; defined in the class (they are emitted after init, which takes their addresses).
    static void* sysAlloc(size_t a, size_t b) {
        return gfHeapManager::alloc((Heaps::HeapType)0xd, a + b);
    }
    static void gfMemFree(void* p) {
        gfHeapManager::free(p);
    }
    static void errorReport(const char* msg);

    static ph2ndaryController* get2ndaryController(void* owner, int a, int b);
    static ph2ndary2Controller* get2ndary2Controller(void* a, void* b);
    static phIKController* getIKController(void* owner, int a);

    hkArray<ph2ndaryController*>* getArray2ndaryController();
    hkArray<phIKController*>* getArrayIKController();

    // Copies the lines of from into to in reverse order (tip and root swapped) and marks to as freshly copied.
    static void copy2ndaryMatrix(ph2ndaryController* from, ph2ndaryController* to);
    static void copy2ndaryMatrix2(ph2ndaryController* from, ph2ndaryController* to);

    ph2ndaryWorld* create2ndaryWorld();
    void delete2ndaryWorld();
    void delete2ndaryController();

    static phInterface* s_instance;


    phInterfaceFlags m_flags40;                         // 0x40..0x47
    hkThreadMemory* unk48;                               // 0x48
    void* unk4C;                               // 0x4C
    int unk50;                               // 0x50
    hkWorld* unk54;                               // 0x54
    ph2ndaryWorld* m_2ndaryWorld;            // 0x58
    u8 m_worldFlag;                          // 0x5C
    // Raw array headers (hkArrayBase layout); the constructor writes them in body order.
    phControllerArray m_2ndaryControllers;         // 0x60
    phControllerArray m_ikControllers;             // 0x6C
    u8 unk78;                                // 0x78
    u8 unk79[0x84 - 0x79];                   // 0x79..0x83
    int unk84[10];                           // 0x84..0xA8
};
