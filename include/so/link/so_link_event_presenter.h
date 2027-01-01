#pragma once
// SHADOW of BrawlHeaders/so/link/so_link_event_presenter.h: addObserver is inline in the fighter RELs (FT_MODULE_BUILDER)

#include <StaticAssert.h>
#include <types.h>
#include <so/event/so_event_presenter.h>

class StageObject;
class soModuleAccesser;

struct soLinkEventArgs {
    // HYPOTHESIS: the capture module constructs the shared link event directly.
    friend class soCaptureModuleImpl;
    friend class wnPokeLizardonRock;
    friend class soPostureModuleImpl;
    friend class soLinkConnectionServer;
    friend class soItemManageModuleImpl;
    // HYPOTHESIS: Dedede constructs the shared link event directly.
    friend class ftDedede;
    friend class ftDededeTransactor;
    // HYPOTHESIS: the Yoshi egg status sends the unlink event directly.
    friend class ftStatusUniqProcessYoshiEgg;
#ifdef FT_FIGHTER_FIELDS
    friend class Fighter;
#endif
    int m_eventKind;
    bool _0x4;
#if defined(IT_ITEM_OBSERVER_CTORS) || defined(SO_LINK_EVENT_ARGS_FLAG5)
    bool unk5; // 0x5 BaseItem::notifyEventLink reads it for event 0x37
#endif
protected:
    inline soLinkEventArgs(int eventKind) : m_eventKind(eventKind), _0x4(false) {}
};
static_assert(sizeof(soLinkEventArgs) == 8, "Class is wrong size!");


class soLinkEventObserver : public soEventObserver<soLinkEventObserver> {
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

    soLinkEventObserver(short unitID) : soEventObserver<soLinkEventObserver>(unitID) {};
    // HYPOTHESIS: unit id 7 is the link observer slot of a StageObject; registers with the given manager right away.
#ifdef SO_STAGE_OBJECT_UNIT
    soLinkEventObserver(short manageId, s8 p2) : soEventObserver<soLinkEventObserver>(7) { initialize(manageId, p2); }
#else
    soLinkEventObserver(short manageId, s8 p2) : soEventObserver<soLinkEventObserver>(7) { addObserver(manageId, p2); }
#endif

#if defined(FT_MODULE_BUILDER) || defined(YK_STAGE_FULL) || defined(SO_EVENT_OBSERVER_INLINE) || defined(SO_EVENT_OBSERVER_ALL_INLINE)
    virtual void addObserver(short param1, s8 param2) { addObserverSub(param1, this, param2); } // BYTES: the owning unit's weak copy; the #else units call the sora_melee instance
#else
    virtual void addObserver(short param1, s8 param2);
#endif
#ifdef SO_STAGE_OBJECT_UNIT
    virtual void notifyEventLink(soLinkEventArgs* eventInfo, soModuleAccesser* moduleAccesser, StageObject*, int unk4) { }
#else
    virtual void notifyEventLink(soLinkEventArgs *eventInfo, soModuleAccesser* moduleAccesser, StageObject*, int unk4);
#endif
};
static_assert(sizeof(soLinkEventObserver) == 12, "Class is wrong size!");
