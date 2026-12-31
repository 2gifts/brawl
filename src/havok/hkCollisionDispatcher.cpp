// Havok translation unit hkCollisionDispatcher.o (main.dol 0x802CB630-0x802CD000).
// Functions in address order:
//   0x802CB630    16  create
//   0x802CB640     4  destroy
//   0x802CB644     8  process
//   0x802CB64C   708  resetCreationFunctions
//   0x802CB910  1424  __ct
//   0x802CBF2C    12  setEnableChecks
//   0x802CBF38   164  disableDebugging
//   0x802CBFDC   272  __dt
//   0x802CC0EC   296  registerCollisionAgent
//   0x802CC214   728  registerAgent3
//   0x802CC4EC   576  internalRegisterCollisionAgent
//   0x802CC72C   148  updateHasAlternateType
//   0x802CC7C0   284  registerAlternateShapeType
//   0x802CC8DC   288  registerContactMgrFactoryWithAll
//   0x802CC9FC   288  calcStatistics
//   0x802CCB1C  1252  initCollisionQualityInfo

#include <havok/hkCollisionDispatcher.h>
#include <havok/hkError.h>
#include <havok/hkNullAgent.h>
#include <havok/hkShapeType.h>
#include <havok/hkStatisticsCollector.h>
#include <havok/hkString.h>

// Null agent: a registration target that never produces contacts (the class is only used in this unit).
struct hkNullAgent3 {
    static void* create(void* unk0, u8* flag, void* agent);
    static void destroy(void* unk0);
    static void* process(void* unk0, void* unk1, void* agent);
};

// HYPOTHESIS: the first parameter is unused. Clears the flag byte and returns the agent.
void* hkNullAgent3::create(void* unk0, u8* flag, void* agent) {
    *flag = 0;
    return agent;
}

void hkNullAgent3::destroy(void* unk0) {}

void* hkNullAgent3::process(void* unk0, void* unk1, void* agent) {
    return agent;
}

// The pair and depth that last wrote a table entry (one per entry of a debug buffer, 32x32 of them).
// HYPOTHESIS: the names.
struct hkCollisionDispatcherDebugEntry {
    s8 m_typeA;
    s8 m_typeB;
    s8 m_depth;
};

// Registers the bridge that runs the old agents as agent3 (hkTypedBroadPhaseDispatcher.o).
struct hkAgent3Bridge {
    static void registerAgent3(hkCollisionDispatcher* dispatcher);
};

// The first registration (index 1) of both agent tables is the null agent, for every pair; with debug buffers every
// entry starts out as the least specialized one.
void hkCollisionDispatcher::resetCreationFunctions() {
    m_numAgents = 1;
    m_numAgent3Funcs = 1;
    for (int i = 0; i < 32; i++) {
        for (int j = 0; j < 32; j++) {
            if (m_buffers[0] != 0) {
                ((hkCollisionDispatcherDebugEntry (*)[32])m_buffers[0])[i][j].m_depth = 100;
                ((hkCollisionDispatcherDebugEntry (*)[32])m_buffers[1])[i][j].m_depth = 100;
                ((hkCollisionDispatcherDebugEntry (*)[32])m_buffers[2])[i][j].m_depth = 100;
                ((hkCollisionDispatcherDebugEntry (*)[32])m_buffers[3])[i][j].m_depth = 100;
            }
            m_lookup190[i][j] = 0;
            m_lookupE94[i][j] = 0;
            m_lookup590[i][j] = 0;
            m_lookup1294[i][j] = 0;
        }
    }
    m_agentFuncs[0].create = (hkAgentFunc)hkNullAgent::createNullAgent;
    m_agentFuncs[0].staticGetPenetrations = (hkAgentFunc)hkNullAgent::staticGetPenetrations;
    m_agentFuncs[0].staticGetClosestPoints = (hkAgentFunc)hkNullAgent::staticGetClosestPoints;
    m_agentFuncs[0].staticLinearCast = (hkAgentFunc)hkNullAgent::staticLinearCast;
    m_agentFuncs[0].symmetricA = false;
    m_agentFuncs[0].symmetricB = true;
    m_agent3Func[0].m_createFunc = (hkAgentFunc)hkNullAgent3::create;
    m_agent3Func[0].m_destroyFunc = (hkAgentFunc)hkNullAgent3::destroy;
    m_agent3Func[0].m_cleanupFunc = 0;
    m_agent3Func[0].m_removePointFunc = 0;
    m_agent3Func[0].m_commitPotentialFunc = 0;
    m_agent3Func[0].m_createZombieFunc = 0;
    m_agent3Func[0].m_updateFilterFunc = 0;
    m_agent3Func[0].m_sepNormalFunc = 0;
    m_agent3Func[0].m_invalidateTimFunc = 0;
    m_agent3Func[0].m_warpTimeFunc = 0;
    m_agent3Func[0].m_processFunc = (hkAgentFunc)hkNullAgent3::process;
    m_agent3Func[0].unk30 = 0;
    hkAgent3Bridge::registerAgent3(this);
    m_flagA = 0;
    if (m_buffers[2] != 0) {
        for (int i = 0; i < 32; i++) {
            for (int j = 0; j < 32; j++) {
                ((hkCollisionDispatcherDebugEntry (*)[32])m_buffers[2])[i][j].m_depth = 100;
                ((hkCollisionDispatcherDebugEntry (*)[32])m_buffers[3])[i][j].m_depth = 100;
            }
        }
    }
}

// The default contact manager factory goes into every response type pair (one reference each); every shape type can
// be treated as itself; the agent tables start out with the default creation functions.
hkCollisionDispatcher::hkCollisionDispatcher(CreateFunc defaultCreationFunction,
                                             hkContactMgrFactory* defaultContactMgrFactory)
    : unk8((int)defaultCreationFunction) {
    m_buffers[0] = 0;
    m_buffers[1] = 0;
    m_buffers[2] = 0;
    m_buffers[3] = 0;
    m_flagA = 0;
    m_enableChecks = true;
    m_numAgent3Funcs = 0;
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            m_contactMgrFactory[i][j] = defaultContactMgrFactory;
            if (defaultContactMgrFactory != 0) {
                defaultContactMgrFactory->addReference();
            }
        }
    }
    for (int i = 0; i < 32; i++) {
        m_hasAlternateType[i] = 1 << i;
    }
    resetCreationFunctions();
    m_agentEntrySize = 0x80;
    m_agentSectorSize = 0x200;
    m_flagB = 0;
}

void hkCollisionDispatcher::setEnableChecks(const hkBool& enable) {
    m_enableChecks = enable;
}

#pragma push
#pragma auto_inline off
void hkCollisionDispatcher::disableDebugging() {
    if (m_buffers[0] != 0) {
        hkMemory::getInstance().deallocate(m_buffers[0]);
        hkMemory::getInstance().deallocate(m_buffers[1]);
        hkMemory::getInstance().deallocate(m_buffers[2]);
        hkMemory::getInstance().deallocate(m_buffers[3]);
        m_buffers[0] = 0;
        m_buffers[1] = 0;
        m_buffers[2] = 0;
        m_buffers[3] = 0;
    }
}
#pragma pop

// Releases the debug buffers and the contact manager factories; the shape inheritance array frees itself.
hkCollisionDispatcher::~hkCollisionDispatcher() {
    disableDebugging();
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (m_contactMgrFactory[i][j] != 0) {
                m_contactMgrFactory[i][j]->removeReference();
            }
        }
    }
}

void hkCollisionDispatcher::registerCollisionAgent(hkAgentFuncs* funcs, int typeA, int typeB) {
    m_agentFuncs[m_numAgents] = *funcs;
    internalRegisterCollisionAgent(&m_lookupE94[0][0], 1, typeA, typeB, typeA, typeB, m_buffers[2], 0);
    internalRegisterCollisionAgent(&m_lookup190[0][0], m_numAgents, typeA, typeB, typeA, typeB, m_buffers[0], 0);
    if (funcs->symmetricB != 0) {
        internalRegisterCollisionAgent(&m_lookup1294[0][0], 1, typeA, typeB, typeA, typeB, m_buffers[3], 0);
        internalRegisterCollisionAgent(&m_lookup590[0][0], m_numAgents, typeA, typeB, typeA, typeB, m_buffers[1], 0);
    }
    m_numAgents++;
}

// Agent3 registrations use the 0x200-byte agent sectors with 0x80-byte entries. A pair of different types whose
// agent does not ignore the symmetric version first gets a flipped twin registration for (typeB, typeA).
void hkCollisionDispatcher::registerAgent3(hkAgent3Funcs& funcs, int typeA, int typeB) {
    Agent3FuncsIntern f;
    m_agentEntrySize = 0x80;
    m_agentSectorSize = 0x200;
    m_flagB = 1;
    (hkAgent3Funcs&)f = funcs;
    f.unk30 = 0;
    hkBool registerFlipped = false;
    if (typeA != typeB) {
        if (!funcs.m_ignoreSymmetricVersion) {
            registerFlipped = true;
        }
    }
    if (registerFlipped) {
        f.unk30 = 2;
        m_agent3Func[m_numAgent3Funcs] = f;
        internalRegisterCollisionAgent(&m_lookupE94[0][0], m_numAgent3Funcs, typeB, typeA, typeB, typeA, m_buffers[2], 0);
        if (f.m_isPredictive) {
            internalRegisterCollisionAgent(&m_lookup1294[0][0], m_numAgent3Funcs, typeA, typeB, typeA, typeB, m_buffers[3],
                                           0);
        }
        m_numAgent3Funcs++;
        f.unk30 = 1;
    }
    m_agent3Func[m_numAgent3Funcs] = f;
    internalRegisterCollisionAgent(&m_lookupE94[0][0], m_numAgent3Funcs, typeA, typeB, typeA, typeB, m_buffers[2], 0);
    if (f.m_isPredictive) {
        internalRegisterCollisionAgent(&m_lookup1294[0][0], m_numAgent3Funcs, typeA, typeB, typeA, typeB, m_buffers[3], 0);
    }
    m_numAgent3Funcs++;
}

// Writes value into the table entries of the pair (typeA, typeB); -1 stands for every shape type and counts as one
// level less specialized. Types that can be treated as typeA or typeB (m_shapeInheritance) are registered first, one
// level deeper. With a buffer, every entry remembers the pair and depth that wrote it; with checks enabled an entry
// written from a deeper (more specialized) registration is reported before it is overwritten.
void hkCollisionDispatcher::internalRegisterCollisionAgent(u8* table, int value, int typeA, int typeB, int typeA2,
                                                           int typeB2, void* buffer, int depth) {
    m_flagA = 1;
    for (int i = 0; i < m_shapeInheritance.m_size; i++) {
        ShapeInheritance& inheritance = m_shapeInheritance[i];
        int alternate = inheritance.m_alternateType;
        if (alternate == typeA || alternate == typeB) {
            if (alternate == typeA) {
                internalRegisterCollisionAgent(table, value, inheritance.m_primaryType, typeB, typeA2, typeB2, buffer,
                                               depth + 1);
            } else {
                internalRegisterCollisionAgent(table, value, typeA, inheritance.m_primaryType, typeA2, typeB2, buffer,
                                               depth + 1);
            }
        }
    }
    int level = depth;
    int startB = typeB;
    int startA = typeA;
    int endA = typeA + 1;
    int endB = typeB + 1;
    if (typeA == -1) {
        endA = 32;
        level++;
        startA = 1;
    }
    if (typeB == -1) {
        startB = 1;
        endB = 32;
        level++;
    }
    u8 (*rows)[32] = (u8 (*)[32])table;
    hkCollisionDispatcherDebugEntry (*dbg)[32] = (hkCollisionDispatcherDebugEntry (*)[32])buffer;
    for (int a = startA; a < endA; a++) {
        for (int b = startB; b < endB; b++) {
            rows[a][b] = value;
            hkCollisionDispatcherDebugEntry& entry = dbg[a][b];
            if (buffer != 0) {
                if (m_enableChecks && level > entry.m_depth) {
                    const char* oldA = hkGetShapeTypeName(entry.m_typeA);
                    const char* oldB = hkGetShapeTypeName(entry.m_typeB);
                    const char* newA = hkGetShapeTypeName(typeA);
                    char text[1024];
                    hkString::snprintf(text, 1000,
                                       "Agent handling types <%s-%s> would override more specialized agent <%s-%s>\n"
                                       "Maybe the order of registering your collision agent is wrong, make sure you "
                                       "register your alternate type agents first",
                                       newA, hkGetShapeTypeName(typeB), oldA, oldB);
                }
                entry.m_depth = level;
                entry.m_typeA = typeA2;
                entry.m_typeB = typeB2;
            }
        }
    }
}

// MATCH-ONLY: nothing calls it and the image does not have it, only its strings (between those of
// internalRegisterCollisionAgent and calcStatistics). HYPOTHESIS: the body (the section name, the title of the predictive
// table, the file name of the report call, the line format, the title of the other table, in this order).
void hkCollisionDispatcher::debugPrintTable() {
    hkError::getInstance().sectionBegin("hkCollisionDispatcher::debugPrintTable");
    char text[1024];
    hkError::getInstance().message(0, -1, "\nEntries for (continuous)", "hkCollisionDispatcher.cpp", 0);
    hkCollisionDispatcherDebugEntry* entry = (hkCollisionDispatcherDebugEntry*)m_buffers[1];
    for (int i = 0; i < 32 * 32; i++, entry++) {
        hkString::snprintf(text, 1000, "vs %30s <%i:%s-%s>", hkGetShapeTypeName(i % 32), entry->m_depth,
                           hkGetShapeTypeName(entry->m_typeA), hkGetShapeTypeName(entry->m_typeB));
    }
    hkError::getInstance().message(0, -1, "\nEntries for (discrete)", "hkCollisionDispatcher.cpp", 0);
    entry = (hkCollisionDispatcherDebugEntry*)m_buffers[0];
    for (int i = 0; i < 32 * 32; i++, entry++) {
        hkString::snprintf(text, 1000, "vs %30s <%i:%s-%s>", hkGetShapeTypeName(i % 32), entry->m_depth,
                           hkGetShapeTypeName(entry->m_typeA), hkGetShapeTypeName(entry->m_typeB));
    }
    hkError::getInstance().sectionEnd();
}

#pragma push
#pragma auto_inline off
void hkCollisionDispatcher::updateHasAlternateType(hkShapeType primaryType, hkShapeType alternateType, int depth) {
    m_hasAlternateType[primaryType] |= m_hasAlternateType[alternateType];
    for (int i = 0; i < m_shapeInheritance.getSize(); i++) {
        ShapeInheritance& si = m_shapeInheritance[i];
        if (si.m_alternateType == primaryType) {
            updateHasAlternateType(si.m_primaryType, si.m_alternateType, depth + 1);
        }
    }
}
#pragma pop

void hkCollisionDispatcher::registerAlternateShapeType(hkShapeType primaryType, hkShapeType alternateType) {
    for (int i = 0; i < m_shapeInheritance.getSize(); i++) {
        const ShapeInheritance& si = m_shapeInheritance[i];
        if (si.m_primaryType == primaryType && si.m_alternateType == alternateType) {
            m_shapeInheritance.removeAtAndCopy(i);
            i--;
        }
    }
    updateHasAlternateType(primaryType, alternateType, 0);
    ShapeInheritance& si = m_shapeInheritance.expandOne();
    si.m_primaryType = primaryType;
    si.m_alternateType = alternateType;
}

// Uses the factory for every pair with the response type (a reference for each table entry it replaces).
void hkCollisionDispatcher::registerContactMgrFactoryWithAll(hkContactMgrFactory* factory, int responseType) {
    for (int i = 0; i < 8; i++) {
        factory->addReference();
        m_contactMgrFactory[i][responseType]->removeReference();
        m_contactMgrFactory[i][responseType] = factory;
        factory->addReference();
        m_contactMgrFactory[responseType][i]->removeReference();
        m_contactMgrFactory[responseType][i] = factory;
    }
}

void hkCollisionDispatcher::calcStatistics(hkStatisticsCollector* collector) const {
    collector->beginObject(0, 2, this);
    if (m_buffers[0] != 0) {
        collector->addArray("DebugTable", 4, m_buffers[0], 0xC00, 0);
        collector->addArray("DebugTable", 4, m_buffers[1], 0xC00, 0);
        collector->addArray("DebugTable", 4, m_buffers[2], 0xC00, 0);
        collector->addArray("DebugTable", 4, m_buffers[3], 0xC00, 0);
    }
    collector->endObject();
}

// TODO: clean up -- the quality copies are made member by member in the image (float loads and stores, the values just
// set stay in registers), not as a block copy.
static inline void hkCollisionQualityInfo_copy(hkCollisionQualityInfo& d, const hkCollisionQualityInfo& s) {
    d.unk0[0] = s.unk0[0];
    d.unk0[1] = s.unk0[1];
    d.unk0[2] = s.unk0[2];
    d.unk0[3] = s.unk0[3];
    d.unk10 = s.unk10;
    d.unk14[0] = s.unk14[0];
    d.unk14[1] = s.unk14[1];
    d.unk14[2] = s.unk14[2];
    d.unk14[3] = s.unk14[3];
    d.unk14[4] = s.unk14[4];
    d.unk14[5] = s.unk14[5];
    d.unk14[6] = s.unk14[6];
    d.unk14[7] = s.unk14[7];
    d.unk14[8] = s.unk14[8];
    d.unk38 = s.unk38;
}

// Quality 1 (the default) keeps and creates contacts within the collision tolerance (optionally a negative manifold
// tim / create distance from the gravity drop over the minimum step) and runs without continuous physics; qualities
// 2..5 start as copies of it. With continuous collision detection, qualities 2, 3 and 4 get time-of-impact settings
// (separations scaled by the expected maximum velocity) and their constraint priorities. The quality index table
// pairs the object quality types.
// TODO: clean up -- the setting values are kept in locals (copy propagation is off in the image: every product of two
// constants is computed at run time).
void hkCollisionDispatcher::initCollisionQualityInfo(InitCollisionQualityInfo& input) {
    m_expectedMinPsiDeltaTime = input.m_minDeltaTime;
    m_expectedMaxLinearVelocity = input.m_maxLinearVelocity;
    hkReal gravityDistance = input.m_minDeltaTime * (0.5f * input.m_gravityLength * input.m_minDeltaTime);

    hkCollisionQualityInfo& sq = m_collisionQualityInfo[1];
    sq.unk0[0] = input.m_collisionTolerance;
    sq.unk0[1] = input.m_collisionTolerance;
    sq.unk0[3] = input.m_collisionTolerance;
    if (input.m_enableNegativeManifoldTims.m_bool) {
        sq.unk0[3] = -2.0f * gravityDistance;
    }
    sq.unk0[2] = input.m_collisionTolerance;
    if (input.m_enableNegativeToleranceToCreateNon4dContacts.m_bool) {
        sq.unk0[2] = -1.0f * gravityDistance;
    }
    {
        hkReal sep;
        sq.unk14[7] = 3.40282e38f; // HK_REAL_MAX
        hkReal unlimited = -1e20f;
        sq.unk10 = false;
        sq.unk38 = input.m_defaultConstraintPriority;
        sq.unk14[0] = 0.5f * unlimited;
        sq.unk14[1] = 0.5f * unlimited;
        sq.unk14[4] = 0.1f * unlimited;
        sq.unk14[5] = 0.1f * unlimited;
        sep = __fabs(0.05f * unlimited);
        sq.unk14[6] = sep;
        sq.unk14[2] = 1.0f;
        sq.unk14[3] = 1.0f;
        sq.unk14[8] = 1.0f;
    }
    hkCollisionQualityInfo_copy(m_collisionQualityInfo[5], sq);
    hkCollisionQualityInfo_copy(m_collisionQualityInfo[2], sq);
    hkCollisionQualityInfo_copy(m_collisionQualityInfo[3], sq);
    hkCollisionQualityInfo_copy(m_collisionQualityInfo[4], sq);
    m_collisionQualityInfo[5].unk0[3] = input.m_collisionTolerance;
    m_collisionQualityInfo[5].unk0[1] = input.m_collisionTolerance;
    m_collisionQualityInfo[5].unk0[2] = input.m_collisionTolerance;

    if (input.m_wantContinuousCollisionDetection.m_bool) {
        hkCollisionQualityInfo& q = m_collisionQualityInfo[2];
        q.unk14[0] = -0.6f;
        q.unk14[1] = -0.19999999f; // BYTES: one step below -0.2f
        q.unk14[4] = -0.3f;
        q.unk14[5] = -0.13999999f; // BYTES: one step below -0.14f
        q.unk14[6] = -0.3f * q.unk14[5];
        q.unk14[7] = -1.0f * q.unk14[1];
        q.unk14[2] = 5.0f / input.m_maxLinearVelocity;
        q.unk14[3] = 0.005f / input.m_maxLinearVelocity;
        q.unk14[8] = (-2.0f * q.unk14[1]) / input.m_maxLinearVelocity;
        q.unk38 = input.m_toiConstraintPriority;
        q.unk10 = true;
    }
    if (input.m_wantContinuousCollisionDetection.m_bool) {
        hkCollisionQualityInfo& q = m_collisionQualityInfo[3];
        q.unk14[0] = -0.5f;
        q.unk14[1] = -0.16666667f;
        q.unk14[4] = -0.25f;
        q.unk14[5] = -0.11666667f;
        q.unk14[6] = -0.3f * q.unk14[5];
        q.unk14[7] = -1.0f * q.unk14[1];
        q.unk14[2] = 5.0f / input.m_maxLinearVelocity;
        q.unk14[3] = 0.005f / input.m_maxLinearVelocity;
        q.unk14[8] = q.unk14[7] / input.m_maxLinearVelocity;
        q.unk38 = input.m_toiHigherConstraintPriority;
        q.unk10 = true;
    }
    m_collisionQualityInfo[4].unk0[0] = input.m_collisionTolerance;
    if (input.m_wantContinuousCollisionDetection.m_bool) {
        hkCollisionQualityInfo& q = m_collisionQualityInfo[4];
        q.unk14[0] = -0.4f;
        q.unk14[1] = -0.031578947f;
        q.unk14[4] = -0.2f;
        q.unk14[5] = -0.022105264f;
        q.unk14[6] = -0.3f * q.unk14[5];
        q.unk14[7] = -1.0f * q.unk14[1];
        q.unk14[2] = 5.0f / input.m_maxLinearVelocity;
        q.unk14[3] = 0.005f / input.m_maxLinearVelocity;
        q.unk14[8] = q.unk14[7] / input.m_maxLinearVelocity;
        q.unk38 = input.m_toiForcedConstraintPriority;
        q.unk10 = true;
    }

    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            m_collisionQualityIndex[i][j] = 1;
        }
    }
    m_collisionQualityIndex[1][1] = 0;
    m_collisionQualityIndex[1][2] = 0;
    m_collisionQualityIndex[1][8] = 2;
    m_collisionQualityIndex[1][3] = 1;
    m_collisionQualityIndex[1][4] = 3;
    m_collisionQualityIndex[1][5] = 4;
    m_collisionQualityIndex[1][6] = 3;
    m_collisionQualityIndex[2][1] = 0;
    m_collisionQualityIndex[2][2] = 0;
    m_collisionQualityIndex[2][8] = 2;
    m_collisionQualityIndex[2][3] = 1;
    m_collisionQualityIndex[2][4] = 2;
    m_collisionQualityIndex[2][5] = 2;
    m_collisionQualityIndex[2][6] = 2;
    m_collisionQualityIndex[8][1] = 2;
    m_collisionQualityIndex[8][2] = 2;
    m_collisionQualityIndex[8][8] = 2;
    m_collisionQualityIndex[8][3] = 1;
    m_collisionQualityIndex[8][4] = 2;
    m_collisionQualityIndex[8][5] = 2;
    m_collisionQualityIndex[8][6] = 2;
    m_collisionQualityIndex[3][1] = 1;
    m_collisionQualityIndex[3][2] = 1;
    m_collisionQualityIndex[3][8] = 1;
    m_collisionQualityIndex[3][3] = 1;
    m_collisionQualityIndex[3][4] = 1;
    m_collisionQualityIndex[3][5] = 1;
    m_collisionQualityIndex[3][6] = 2;
    m_collisionQualityIndex[4][1] = 3;
    m_collisionQualityIndex[4][2] = 2;
    m_collisionQualityIndex[4][8] = 2;
    m_collisionQualityIndex[4][3] = 1;
    m_collisionQualityIndex[4][4] = 1;
    m_collisionQualityIndex[4][5] = 2;
    m_collisionQualityIndex[4][6] = 2;
    m_collisionQualityIndex[5][1] = 4;
    m_collisionQualityIndex[5][2] = 2;
    m_collisionQualityIndex[5][8] = 2;
    m_collisionQualityIndex[5][3] = 1;
    m_collisionQualityIndex[5][4] = 2;
    m_collisionQualityIndex[5][5] = 2;
    m_collisionQualityIndex[5][6] = 2;
    m_collisionQualityIndex[6][1] = 3;
    m_collisionQualityIndex[6][2] = 2;
    m_collisionQualityIndex[6][8] = 2;
    m_collisionQualityIndex[6][3] = 2;
    m_collisionQualityIndex[6][4] = 2;
    m_collisionQualityIndex[6][5] = 2;
    m_collisionQualityIndex[6][6] = 2;
}
