#pragma force_active off
#include <so/so_array.h>
class ftEntryEventObserver;

// MATCH-ONLY: stand-ins give the compiler the class shape; their first virtual is defined nowhere, so vtables stay external.
template <class T>
class soInstanceUnitFullProperty;
typedef soInstanceUnitFullProperty<ftEntryEventObserver*> VelaElm;

template <>
class soArray<VelaElm> {
public:
    virtual void unitKey();
    virtual ~soArray();
};

soArray<VelaElm>::~soArray() { }
