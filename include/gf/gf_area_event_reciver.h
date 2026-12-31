#pragma once // needs gfArea: include gf/gf_area.h first

class gfAreaEventReciver {
public:
#ifdef GF_AREA_EVENT_RECIVER_PURE // BYTES: units that emit the vtable of this class themselves (it has no out-of-line member there)
    virtual void reciveEvent(const gfArea*, const gfArea*) = 0;
#else
    virtual void reciveEvent(const gfArea*, const gfArea*);
#endif
};

typedef gfAreaEventReciver gfAreaEventReceiver;

class gfAreaEventReciverNull : public gfAreaEventReciver {
public:
    virtual void reciveEvent(const gfArea*, const gfArea*) { }
};
