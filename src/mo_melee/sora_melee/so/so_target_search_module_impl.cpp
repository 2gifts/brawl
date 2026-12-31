#define SO_TARGET_SEARCH_RAY_CHECK_CACHE_REAL
#define MT_VEC3F_SUB_CONST // rayCheckCacheCheck subtracts through the const operator
#define MT_VEC3F_SUB_FRESH_REGS
#include <ac/ac_anim_cmd_impl.h>
#include <em/em_target_search_unit.h>
#include <so/so_module_accesser.h>
#include <so/so_target_search_module_impl.h>
#include <math.h>
#include <types.h>

// BYTES: the ray check expands the vector length in place (the shared definition stays out of line).
inline float Vec3f::lengthSq() const {
    return m_z * m_z + (m_x * m_x + m_y * m_y);
}

inline float Vec3f::length() {
    float lengthSquared = lengthSq();
    double absolute = __fabs(lengthSquared);
    float magnitude = absolute;
    if (magnitude <= 1.17549435e-38f) {
        return 0.0f;
    }
    return lengthSquared * rsqrtf(lengthSquared);
}

soTargetSearchModuleImpl::soTargetSearchModuleImpl(soModuleAccesser* moduleAccesser, emTargetSearchUnit* units, void* params,
                                                   int unitNum, soArray<soTargetSearchRayCheckCache>* rayCheckCacheArray) :
    soStatusEventObserver(static_cast<soEventManager&>(moduleAccesser->getEventManageModule()).getManageId(), -1),
    soAnimCmdEventObserver(static_cast<soEventManager&>(moduleAccesser->getEventManageModule()).getManageId(), (s8)-1),
    m_resetIntervalRequest(0), m_moduleAccesser(moduleAccesser), m_units(units), m_params(static_cast<UnkTargetSearchUnit*>(params)), m_unitNum(unitNum),
    m_rayCheckCacheArray(rayCheckCacheArray) {
    // HYPOTHESIS: the area module's first virtual (isNull), its result unused.
    moduleAccesser->getAreaModule().isNull();
}

soTargetSearchModuleImpl::~soTargetSearchModuleImpl() { }

void soTargetSearchModuleImpl::createTargetSearchUnitAll() {
    for (int i = 0; i < m_unitNum; i++) {
        m_units[i].createTargetSearchUnit(m_moduleAccesser, &m_params[i]);
    }
}

void soTargetSearchModuleImpl::initInterval(int index) {
    if (isInvalidUnitIndex(index) == true) {
        return;
    }
    if (index == ALL_UNITS) {
        for (int i = 0; i < m_unitNum; i++) {
            m_units[i].initInterval(m_moduleAccesser);
        }
    } else {
        m_units[index].initInterval(m_moduleAccesser);
    }
}

void soTargetSearchModuleImpl::resetIntervalCount(int index) {
    if (isInvalidUnitIndex(index) == true) {
        return;
    }
    if (index == ALL_UNITS) {
        for (int i = 0; i < m_unitNum; i++) {
            m_units[i].resetIntervalCount();
        }
    } else {
        m_units[index].resetIntervalCount();
    }
}

void soTargetSearchModuleImpl::activate() {
    initInterval(ALL_UNITS);
    resetIntervalCount(ALL_UNITS);
    rayCheckCacheInit();
}

bool soTargetSearchModuleImpl::isFoundTarget(int index, u32 target) {
    if (isInvalidUnitIndex(index) == true) {
        return false;
    }
    if (index == ALL_UNITS) {
        return false;
    }
    return m_units[index].isFoundTarget(m_moduleAccesser, target);
}

bool soTargetSearchModuleImpl::isLostTarget(int index, u32 target) {
    if (isInvalidUnitIndex(index) == true) {
        return false;
    }
    if (index == ALL_UNITS) {
        return false;
    }
    return m_units[index].isLostTarget(m_moduleAccesser, target);
}

void soTargetSearchModuleImpl::update() {
    if (m_resetIntervalRequest == 1) {
        resetIntervalCount(ALL_UNITS);
        m_resetIntervalRequest = 0;
    }
    for (int i = 0; i < m_unitNum; i++) {
        m_units[i].update();
    }
}

bool soTargetSearchModuleImpl::isObserv(char group) {
    return group == 0x16;
}

// Command 0 restarts the search interval of one unit (its argument is the index), or of all without an argument.
bool soTargetSearchModuleImpl::notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, s32 unk3) {
    s8 group = acmd->getGroup();
    if (!isObserv(group)) {
        return false;
    }
    s8 type = acmd->getType();
    s32 argNum = acmd->getArgNum();
    if (type <= -1 || type >= 1) {
        return false;
    }
    switch (type) {
    case 0: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        if (argNum == 0) {
            resetIntervalCount(ALL_UNITS);
        } else {
            resetIntervalCount(acGetCmdArg(args, 0).getIntData());
        }
        return true;
    }
    }
    return false;
}

void soTargetSearchModuleImpl::notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData,
                                                       soModuleAccesser* moduleAccesser) { }

void soTargetSearchModuleImpl::rayCheckCacheInit() {
    m_rayCheckCacheArray->clear();
}

// HYPOTHESIS: the cache holds the last ray (start, end) of a kind/flag pair with its hit position and normal; a
// query within 0.1 units of both end points returns the stored hit.
static inline bool isRayCacheHit(soTargetSearchRayCheckCache& cache, const Vec3f* start, const Vec3f* end, Vec3f* hitPos,
                                 Vec3f* hitNormal, u8 kind, bool isHit) {
    if (cache.unk31 != isHit) {
        return false;
    }
    if (cache.unk30 != kind) {
        return false;
    }
    if ((cache.unk0 - *start).length() > 0.1f) {
        return false;
    }
    if ((cache.unkc - *end).length() > 0.1f) {
        return false;
    }
    *hitPos = cache.unk18;
    *hitNormal = cache.unk24;
    return true;
}

bool soTargetSearchModuleImpl::rayCheckCacheCheck(const Vec3f* start, const Vec3f* end, Vec3f* hitPos, Vec3f* hitNormal, u8 kind,
                                                  bool isHit) {
    if (m_rayCheckCacheArray->size() <= 0) {
        return false;
    }
    for (s32 i = 0; i < m_rayCheckCacheArray->size(); i++) {
        if (isRayCacheHit(m_rayCheckCacheArray->at(i), start, end, hitPos, hitNormal, kind, isHit) == true) {
            return true;
        }
    }
    return false;
}

void soTargetSearchModuleImpl::rayCheckCacheSet(const Vec3f* start, const Vec3f* end, Vec3f* hitPos, Vec3f* hitNormal,
                                                u8 kind, bool isHit) {
    s32 capacity = m_rayCheckCacheArray->capacity();
    s32 size = m_rayCheckCacheArray->size();
    if (size >= capacity) {
        m_rayCheckCacheArray->shift();
    }
    soTargetSearchRayCheckCache cache;
    cache.set(*start, *end, *hitPos, *hitNormal, kind, isHit);
    m_rayCheckCacheArray->push(cache);
}
