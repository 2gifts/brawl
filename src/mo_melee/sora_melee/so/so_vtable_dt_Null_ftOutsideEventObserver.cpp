#pragma force_active off
class ftOutsideEventObserver;
// MATCH-ONLY: stand-in whose first virtual is defined nowhere, so the vtable stays external.
template <class T>
class soInstanceManagerFullPropertyNull;
template <>
class soInstanceManagerFullPropertyNull<ftOutsideEventObserver*> {
public:
    soInstanceManagerFullPropertyNull();
    virtual void unitKey();
    virtual ~soInstanceManagerFullPropertyNull();
};

soInstanceManagerFullPropertyNull<ftOutsideEventObserver*>::~soInstanceManagerFullPropertyNull() { }
