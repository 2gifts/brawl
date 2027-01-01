#define SO_INSTANCE_MANAGER_ECCENTRIC_NATIVE
#define SO_INSTANCE_UNIT_CTOR_IN_CLASS
#define SO_ARRAY_VECTOR_NATIVE
#define SO_TRANSITION_TERM_GROUP_UNIT
#define SO_TRANSITION_TERM_GROUP_ASSIGN
#define FT_MODULE_BUILDER
#define SO_INSTANCE_UNIT_LOCAL_TEMPLATE
#define SO_INSTANCE_UNIT_GET_ATTRIBUTE_IN_CLASS
#define SO_INSTANCE_UNIT_DEFAULT_IN_CLASS
// BYTES: declared before the array templates, so its virtual functions are generated after the term list's destructor.
template <class T> class soInstanceManagerFullPropertyEccentric;
#include <so/transition/so_transition_module_impl.h>

typedef soInstanceUnitFullProperty<soTransitionTerm> TermUnit;
typedef soInstanceManagerFullPropertyEccentric<soTransitionTerm> TermManager;

// TODO: clean up -- view of the first flag bit of soTransitionTerm::m_flags (the "enabled" bit); soTransitionTerm should
// declare m_flags as a bitfield (or provide enable()/disable()) instead of this cast.
struct TermFlagBits {
    u8 enabled : 1;
    void disable() { enabled = 0; }
};

soTransitionTermGroup::soTransitionTermGroup() {
    m_transitionTermInstanceManager.m_array = 0;
    m_unitID = -1;
}

soTransitionTermGroup::soTransitionTermGroup(soArray<TermUnit>* terms) {
    m_transitionTermInstanceManager.m_array = terms;
    m_unitID = -1;
}

// The destructor and clearTransitionTermAll share this body.
static inline void clearTerm(soArray<TermUnit*>& units, s32 i) {
    if (units.at(i) != 0)
        units.at(i)->m_element.clearGeneralTerm();
}
static inline void clearTerms(soTransitionTermGroup* self) {
    soArrayVector<TermUnit*, 25> terms;
    self->m_transitionTermInstanceManager.getUnitArray(terms);
    for (s32 i = 0; i < terms.size(); i++) {
        clearTerm(terms, i);
    }
    self->m_transitionTermInstanceManager.m_array->clear();
    self->m_unitID = -1;
}

soTransitionTermGroup::~soTransitionTermGroup() {
    clearTerms(this);
}

// Only the term array pointer is copied (fn_27_AB2E0 in the original).
soTransitionTermGroup& soTransitionTermGroup::operator=(const soTransitionTermGroup& other) {
    if (this != &other)
        m_transitionTermInstanceManager.m_array = other.m_transitionTermInstanceManager.m_array;
    return *this;
}

// TODO: clean up -- the u16* attribute mask is read through an s16* cast and the target kind through (s16);
// the term fields should have the signed types, and the "enabled" test should go through a named accessor.
u32 soTransitionTermGroup::checkEstablish(soModuleAccesser* moduleAccesser, u32* targetKindOut, int* termIDOut, u32* returnWord, u16* attrMask, soGeneralTermCache* generalTermCache) {
    s32 count;
    soArray<TermUnit>* arr;
    bool skip;
    u32 word;
    s32 i;

    *targetKindOut = 0;
    *termIDOut = -1;
    arr = m_transitionTermInstanceManager.m_array;
    count = arr->size();
    for (i = 0; i < count; i++) {
        TermUnit& unit = arr->at(i);
        skip = false;
        if (*(s16*)attrMask != 0) {
            soAttributeFlag flag = unit.getAttribute();
            if ((flag.m_mask & *(s16*)attrMask) == 0)
                skip = true;
        }
        if (skip)
            continue;
        word = 0;
        if (((TermFlagBits*)&unit.m_element)->enabled) {
            if (static_cast<u32>(unit.m_element.checkEstablish(moduleAccesser, &word, generalTermCache)) == 1) {
                *targetKindOut = (s16)unit.m_element.m_targetKind;
                *termIDOut = unit.m_id;
                *returnWord = word;
                return 1;
            }
        }
    }
    return 0;
}

void soTransitionTermGroup::enableTerm(int unitId) {
    s32 idx = m_transitionTermInstanceManager.searchIndex(unitId);
    if (idx >= 0)
        m_transitionTermInstanceManager.m_array->at(idx).m_element.m_flags |= 0x80;
}

void soTransitionTermGroup::unableTerm(int unitId) {
    s32 idx = m_transitionTermInstanceManager.searchIndex(unitId);
    if (idx >= 0)
        ((TermFlagBits*)&m_transitionTermInstanceManager.m_array->at(idx).m_element)->disable();
}

void soTransitionTermGroup::enableTermAll() {
    s32 n = m_transitionTermInstanceManager.m_array->size();
    s32 i = 0;
    if (n > 0)
        for (; i < n; i++)
            m_transitionTermInstanceManager.m_array->at(i).m_element.m_flags |= 0x80;
}

void soTransitionTermGroup::unableTermAll() {
    s32 n = m_transitionTermInstanceManager.m_array->size();
    s32 i = 0;
    if (n > 0)
        for (; i < n; i++)
            ((TermFlagBits*)&m_transitionTermInstanceManager.m_array->at(i).m_element)->disable();
}

// TODO: clean up -- the attribute mask pointer is read through an s16* cast; the flag should come from a typed argument.
int soTransitionTermGroup::addTerm(int unitId, s16 priority, soTransitionTerm* termIn, u16* attr) {
    if (unitId > -1 && m_transitionTermInstanceManager.searchIndex(unitId) >= 0) {
        s32 idx = m_transitionTermInstanceManager.searchIndex(unitId);
        soTransitionTerm* term = &m_transitionTermInstanceManager.m_array->at(idx).m_element;
        term->clearGeneralTerm();
        *term = *termIn;
        ((TermFlagBits*)term)->enabled = true;
        m_unitID = unitId;
    } else {
        soAttributeFlag flag(*(s16*)attr);
        m_unitID = m_transitionTermInstanceManager.add(*termIn, unitId, flag, priority);
    }
    return m_unitID;
}

static inline void addGeneralTermTo(soTransitionTermGroup* group, int unitID, soGeneralTerm* term) {
    if (group->m_transitionTermInstanceManager.m_array->size() > 0) {
        if (unitID <= -1) {
            group->m_transitionTermInstanceManager.m_array->at(group->m_transitionTermInstanceManager.m_array->size() - 1).m_element.addGeneralTerm(term);
        } else {
            s32 idx = group->m_transitionTermInstanceManager.searchIndex(unitID);
            if (idx >= 0)
                group->m_transitionTermInstanceManager.m_array->at(idx).m_element.addGeneralTerm(term);
        }
    }
}

void soTransitionTermGroup::addGeneralTerm(int unitID, soGeneralTerm term) {
    addGeneralTermTo(this, unitID, &term);
}

void soTransitionTermGroup::addGeneralTermLastTerm(soGeneralTerm term) {
    addGeneralTermTo(this, m_unitID, &term);
}

void soTransitionTermGroup::clearTransitionTermAll() {
    clearTerms(this);
}

bool soTransitionTermGroup::isFull() {
    return m_transitionTermInstanceManager.m_array->isFull();
}
