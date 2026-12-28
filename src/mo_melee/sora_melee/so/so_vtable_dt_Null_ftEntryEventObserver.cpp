#pragma force_active off
class ftEntryEventObserver;
// MATCH-ONLY: stand-in whose first virtual is defined nowhere, so the vtable stays external.
template <class T>
class soInstanceManagerFullPropertyNull;
template <>
class soInstanceManagerFullPropertyNull<ftEntryEventObserver*> {
public:
    soInstanceManagerFullPropertyNull();
    virtual void unitKey();
    virtual ~soInstanceManagerFullPropertyNull();
};

soInstanceManagerFullPropertyNull<ftEntryEventObserver*>::~soInstanceManagerFullPropertyNull() { }
