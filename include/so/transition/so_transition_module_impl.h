#pragma once

#include <StaticAssert.h>
#include <ac/ac_anim_cmd_impl.h>
#include <so/so_enable.h>
#include <so/so_instance_manager.h>
#include <types.h>

class soModuleAccesser;

class soGeneralTerm {
public:
    soArrayContractibleTable<const acCmdArgConv> m_animCmdTable;

    explicit soGeneralTerm(const soArrayContractibleTable<const acCmdArgConv>& args);
#ifdef SO_TEMPLATE_WEAK_775AC
    // HYPOTHESIS: names. The argument list is the anim cmd table without its first element (the term word).
    // The map name of the REL function is unknown here, so it keeps its placeholder; checkEstablishSub calls it out of line.
    acCmdArg getArg(int index) const __attribute__((never_inline));
    soArrayContractibleTable<const acCmdArgConv> getArgList() const;
    acCmdArgTermData getTermData() const;
    soGeneralTerm& operator=(const soGeneralTerm& other) {
        if (this != &other)
            m_animCmdTable = other.m_animCmdTable;
        return *this;
    }
#endif
#if defined(SO_GENERAL_TERM_GET_ARG) && !defined(SO_TEMPLATE_WEAK_775AC)
    // ft_general_term_decide_module_impl.cpp reads the term arguments through the same out-of-line accessor.
    acCmdArg getArg(int index) const;
#endif
#ifdef SO_GENERAL_TERM_MANAGER_IMPL
    // BYTES: the pool constructs and destroys its terms (so_general_term_manager.cpp); other units only copy them.
    soGeneralTerm();
#ifdef SO_MOTION_MODULE_IMPL_UNIT
    ~soGeneralTerm() { }
#else
    ~soGeneralTerm();
#endif
#endif
};
static_assert(sizeof(soGeneralTerm) == 0x10, "Class is wrong size!");

// HYPOTHESIS: name. The terms of all transitions; the free entries are linked through m_indices.
// BYTES: a base of the manager, whose arrays (m_generalTerms2, m_indices2) it is set up with.
class soGeneralTermPool {
public:
    soGeneralTerm* m_generalTerms;
    s16* m_indices;
    s16 m_freeIndex; // first free entry (-1: none)
    s16 m_numGeneralTerms;

#ifdef SO_GENERAL_TERM_MANAGER_IMPL
    soGeneralTermPool() : m_generalTerms(NULL), m_indices(NULL), m_freeIndex(0), m_numGeneralTerms(-1) { }
    void set(soGeneralTerm* terms, s16* indices, int num) {
        m_freeIndex = 0;
        m_generalTerms = terms;
        m_indices = indices;
        m_numGeneralTerms = num;
        for (s16 i = 0; i < m_numGeneralTerms - 1; i++) {
            m_indices[i] = i + 1;
        }
        m_indices[(s16)(m_numGeneralTerms - 1)] = -1;
    }
#endif
};

class soGeneralTermManager : public soGeneralTermPool {
public:
    soGeneralTerm* m_generalTerms2;
    s16* m_indices2;

#ifdef SO_GENERAL_TERM_MANAGER_IMPL // needs Heaps (memory.h), which this header does not include
    soGeneralTermManager() { }
    ~soGeneralTermManager();
    void initialize(int num, Heaps::HeapType heapType);
#endif
#ifdef SO_TEMPLATE_WEAK_775AC
    // HYPOTHESIS: names. The terms of one transition form a list through m_indices; the free ones hang off m_freeIndex.
    bool isValidIndex(s16 index) const;
    s16 allocate(s16 listIndex);
    void release(s16 index);
#endif
};
static_assert(sizeof(soGeneralTermManager) == 0x14, "Class is wrong size!");
extern soGeneralTermManager g_soGeneralTermManager;

class soGeneralTermCache
{
public:
    soGeneralTermCache();
    ~soGeneralTermCache();
    u32 m_flags;
    u32 m_flags2;
    u32 m_buttonOnMask;
    u32 m_buttonOnMask2;
    u32 m_buttonTriggerMask;
    u32 m_buttonTriggerMask2;

    void clearAll();
    void clearController();
    bool isFlag(u32 flagID, u8* resultOut);
    bool isButtonOn(u32 buttonID, u8* resultOut);
    bool isButtonTrigger(u32 buttonID, u8* resultOut);
    void setFlag(u32 flagID, bool saveToMask2);
    void setButtonOn(u32 buttonID, bool saveToMask2);
    void setButtonTrigger(u32 buttonID, bool saveToMask2);
};
static_assert(sizeof(soGeneralTermCache) == 0x18, "Class is wrong size!");
extern soGeneralTermCache g_soGeneralTermCache;

#include <so/transition/so_transition_info.h>

class soTransitionTerm {
public:
    typedef u16 AttributeMask;
    static const AttributeMask ATTRIBUTE_MASK_NONE = 0;
    struct AttributeFlag {
        union {
            struct {
                bool : 1;
                bool : 1;
                bool : 1;
                bool : 1;
                bool : 1;
                bool : 1;
                bool : 1;
                bool : 1;
                bool : 1;
                bool : 1;
                bool : 1;
                bool : 1;
                bool : 1;
                bool : 1;
                bool : 1;
                bool : 1;
            };
            AttributeMask m_mask;
        };
        inline AttributeFlag() : m_mask(ATTRIBUTE_MASK_NONE) {}
        inline AttributeFlag(AttributeMask bits) : m_mask(bits) {}
        inline ~AttributeFlag() {}

        AttributeFlag(soAttributeFlag f) : m_mask(f.m_mask) { }
        operator soAttributeFlag() { return soAttributeFlag(m_mask); }
    };

#ifdef SO_MOTION_MODULE_IMPL_UNIT
    // The default term enables its high bit while retaining the other flag bits.
    soTransitionTerm() : m_flags(1), m_targetKind(0), m_generalTermIndex(-1) { }
    u8 m_flags : 1;
    u8 : 7;
#elif defined(SO_TRANSITION_MODULE_IMPL_UNIT)
    // HYPOTHESIS: the term of an animation command is built in one expression, with the enabled bit set.
    soTransitionTerm() { }
    soTransitionTerm(s32 targetKind) : m_flags(1), m_targetKind(targetKind), m_generalTermIndex(-1) { }
    u8 m_flags : 1;
    u8 : 7;
#else
    u8 m_flags;
    u8 _pad01;
#endif
    u16 m_targetKind;
    s16 m_generalTermIndex;
#ifndef SO_MOTION_MODULE_IMPL_UNIT // six bytes: the locals of the motion module sit at 4-byte offsets
    u8 _pad06[2];
#endif

#ifdef SO_TRANSITION_TERM_GROUP_UNIT
    soTransitionTerm() { }
    // Out-of-line copy constructor (fn_27_7756C) used when the term groups copy a record by value.
    soTransitionTerm(const soTransitionTerm& other);
    soTransitionTerm& operator=(const soTransitionTerm& other);
#endif

    // Checks if term currently has all of its soGeneralTerms satisfied.
    // HYPOTHESIS: the cache parameter is mangled as void* (checkEstablish__16soTransitionTermFP16soModuleAccesserPUlPv).
    int checkEstablish(soModuleAccesser* accesserIn, u32* returnWord, void* generalTermCache);
    void addGeneralTerm(soGeneralTerm* termIn);
    void clearGeneralTerm();
};
#ifdef SO_MOTION_MODULE_IMPL_UNIT
static_assert(sizeof(soTransitionTerm) == 0x6, "Class is wrong size!");
#else
static_assert(sizeof(soTransitionTerm) == 0x8, "Class is wrong size!");
#endif

class soTransitionTermGroup {
public:
    soEnable m_enable;
    u8 _pad01[3];
    soInstanceManagerFullPropertyEccentric<soTransitionTerm> m_transitionTermInstanceManager;
    int m_unitID;

#if defined(FT_MODULE_BUILDER) || defined(WN_EM_SIMPLE_UNIT) || defined(IT_ITEM_OBSERVER_CTORS)
    // constructor / destructor live in sora_melee
    soTransitionTermGroup();
    soTransitionTermGroup(soArray<soInstanceUnitFullProperty<soTransitionTerm> >* terms);
#if defined(FT_MODULE_BUILDER) || defined(IT_ITEM_OBSERVER_CTORS)
    ~soTransitionTermGroup();
#endif
#endif

#ifdef SO_TRANSITION_TERM_GROUP_ASSIGN
    // Out-of-line assignment (fn_27_AB2E0) called by the soArrayVectorAbstract<soTransitionTermGroup> copies.
    soTransitionTermGroup& operator=(const soTransitionTermGroup&);
#endif

    // Checks if any of the terms within this group currently have all of their soGeneralTerms satisfied.
    u32 checkEstablish(soModuleAccesser* moduleAccesser, u32* targetKindOut, int* termIDOut, u32* returnWord, u16* attrMask, soGeneralTermCache* generalTermCache);
    // Creates a new empty term with the specified Unit ID, resetting any existing term if necessary.
    int addTerm(int unitId, s16 targetKind, soTransitionTerm* termIn, u16* attr);
    // Calls addGeneralTerm on registered transitionTerm whose UnitID matches the supplied value (or the last registered, if -1 is supplied).
    void addGeneralTerm(int unitID, soGeneralTerm termIn);
    // Calls addGeneralTerm on registered transitionTerm whoes ID matches m_unitID (or the last, if that value is -1);
    void addGeneralTermLastTerm(soGeneralTerm termIn);
    void enableTerm(int unitId);
    void unableTerm(int unitId);
    void clearTransitionTermAll();
    void enableTermAll();
    void unableTermAll();
    bool isFull();
};
static_assert(sizeof(soTransitionTermGroup) == 0x14, "Class is wrong size!");


// Opt-in per unit (SO_TRANSITION_MODULE_PURE, the Enemy): the original vtable of soTransitionModule has only its destructor slot
// filled, so the original header declared the other virtuals pure.
#ifdef SO_TRANSITION_MODULE_PURE
#define SO_TRANSITION_MODULE_PURE_SLOT = 0
#else
#define SO_TRANSITION_MODULE_PURE_SLOT
#endif
class soTransitionModule {
public:
    virtual int checkEstablish(soModuleAccesser* accesser, u32* targetKindOut, int groupID, u16* attrMask, soGeneralTermCache* generalTermCache) SO_TRANSITION_MODULE_PURE_SLOT;
    virtual void enableTerm(int unitID, int groupID) SO_TRANSITION_MODULE_PURE_SLOT;
    virtual void unableTerm(int unitID, int groupID) SO_TRANSITION_MODULE_PURE_SLOT;
    virtual void enableTermAll(int groupID) SO_TRANSITION_MODULE_PURE_SLOT;
    virtual void unableTermAll(int groupID) SO_TRANSITION_MODULE_PURE_SLOT;
    virtual void enableTermGroup(int groupID) SO_TRANSITION_MODULE_PURE_SLOT;
    virtual void unableTermGroup(int groupID) SO_TRANSITION_MODULE_PURE_SLOT;
    virtual bool isEnableTermGroup(int groupID) SO_TRANSITION_MODULE_PURE_SLOT;
    virtual int addTerm(int groupID, soTransitionTerm* term, int unitID, s16 targetKind, u16* option) SO_TRANSITION_MODULE_PURE_SLOT;
    virtual void addGeneralTerm(int groupID, int unitID, soGeneralTerm* term) SO_TRANSITION_MODULE_PURE_SLOT;
    virtual void addGeneralTermLastTerm(int groupID, soGeneralTerm* term) SO_TRANSITION_MODULE_PURE_SLOT;
    virtual void clearTransitionTermAll(int groupID) SO_TRANSITION_MODULE_PURE_SLOT;
#ifdef SO_STATUS_MODULE_IMPL_DEFINE_CTOR
    // BYTES: soStatusModuleImpl forwards the const list it gets from the anim cmd without a copy and returns the result as is.
    virtual bool notifyEventAnimCmd(int commandType, soArrayContractibleTable<const acCmdArgConv> commandArgList, const u8* option, soModuleAccesser* accesser) SO_TRANSITION_MODULE_PURE_SLOT;
#else
    virtual int notifyEventAnimCmd(int commandType, soArrayContractibleTable<const acCmdArgConv> commandArgList, const u8* option, soModuleAccesser* accesser) SO_TRANSITION_MODULE_PURE_SLOT;
#endif
    virtual soTransitionInfo* getLastTransitionInfo() SO_TRANSITION_MODULE_PURE_SLOT;
    virtual ~soTransitionModule() { }
};

class soTransitionModuleImpl : public soTransitionModule {
public:
    soArray<soTransitionTermGroup>* m_transitionTermGroupArray;
    int m_groupID;
    soTransitionInfo m_transitionInfo;
#if defined(FT_MODULE_BUILDER) || defined(WN_EM_SIMPLE_UNIT) || defined(IT_ITEM_OBSERVER_CTORS)
    // inlined into the builders
#if defined(FT_BUILDER_HELPERS_WEAK)
    // BYTES: opt-in (Fox, Falco, Wolf): a weak copy inside the builder's destructor tree, as in the original.
    soTransitionModuleImpl(soArray<soTransitionTermGroup>* groups) __attribute__((never_inline)) :
        m_transitionTermGroupArray(groups), m_groupID(0), m_transitionInfo(true) { }
#elif defined(WN_TRANSITION_CTOR_INLINE) || defined(IT_ITEM_OBSERVER_CTORS)
    // BYTES: units whose builder expands the transition setup need these field stores in the owning constructor.
    soTransitionModuleImpl(soArray<soTransitionTermGroup>* groups) :
        m_transitionTermGroupArray(groups), m_groupID(0), m_transitionInfo() { }
#else
    soTransitionModuleImpl(soArray<soTransitionTermGroup>* groups); // out of line (ft_builder_noinline.h)
#endif
#ifdef FT_MODULE_BUILDER
    soArray<soTransitionTermGroup>* getGroups() { return m_transitionTermGroupArray; }
#endif
#endif
    virtual int checkEstablish(soModuleAccesser* accesser, u32* targetKindOut, int groupID, u16* attrMask, soGeneralTermCache* generalTermCache);
    virtual void enableTerm(int unitID, int groupID);
    virtual void unableTerm(int unitID, int groupID);
    virtual void enableTermAll(int groupID);
    virtual void unableTermAll(int groupID);
    virtual void enableTermGroup(int groupID);
    virtual void unableTermGroup(int groupID);
    virtual bool isEnableTermGroup(int groupID);
    virtual int addTerm(int groupID, soTransitionTerm* term, int unitID, s16 targetKind, u16* option);
    virtual void addGeneralTerm(int groupID, int unitID, soGeneralTerm* term);
    virtual void addGeneralTermLastTerm(int groupID, soGeneralTerm* term);
    virtual void clearTransitionTermAll(int groupID);
#ifdef SO_STATUS_MODULE_IMPL_DEFINE_CTOR
    // BYTES: soStatusModuleImpl forwards the const list it gets from the anim cmd without a copy and returns the result as is.
    virtual bool notifyEventAnimCmd(int commandType, soArrayContractibleTable<const acCmdArgConv> commandArgList, const u8* option, soModuleAccesser* accesser);
#else
    virtual int notifyEventAnimCmd(int commandType, soArrayContractibleTable<const acCmdArgConv> commandArgList, const u8* option, soModuleAccesser* accesser);
#endif
#ifdef SO_TRANSITION_LAST_INFO_INLINE
    // Opt-in per unit (the Enemy): the vtable of its soTransitionModuleEntity points at a weak copy of this accessor,
    // so the original header defined it inline (sora_melee's so_transition_module_impl.cpp defines it out of line).
    virtual soTransitionInfo* getLastTransitionInfo() { return &m_transitionInfo; }
#else
    virtual soTransitionInfo* getLastTransitionInfo();
#endif
#if defined(FT_MODULE_BUILDER) || defined(IT_ITEM_OBSERVER_CTORS)
    virtual ~soTransitionModuleImpl() { }
#else
    virtual ~soTransitionModuleImpl();
#endif
};
static_assert(sizeof(soTransitionModuleImpl) == 0x18, "Class is wrong size!");

#ifdef IT_ITEM_OBSERVER_CTORS
// The transition module followed by its GroupNum term groups of TermCap terms each (the same class as in
// em/em_enemy_modules.h, which cannot be included here; opt-in for it_item.cpp).
template <int TermCap, int GroupNum>
class soTransitionModuleEntity : public soTransitionModuleImpl {
    soArrayVector<soTransitionTermGroup, GroupNum> m_groups;                                // +0x18
    soArrayVector<soInstanceUnitFullProperty<soTransitionTerm>, TermCap> m_terms[GroupNum]; // +0x38
public:
    soTransitionModuleEntity() : soTransitionModuleImpl(&m_groups) {
        for (u32 i = 0; i < GroupNum; i++) {
            soTransitionTermGroup group(&m_terms[i]);
            soArray<soTransitionTermGroup>* groups = &m_groups;
            groups->push(group);
        }
    }
    virtual ~soTransitionModuleEntity() { }
};
#endif
