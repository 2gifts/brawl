#pragma force_active off
#include <types.h>

class soDisposeInstanceEventObserver;
class ftOutsideEventObserver;

template <class T>
class soEventObserver {
public:
    virtual void addObserver(s16 manageId, s8 sendId);
};

extern "C" void fn_27_10E028() { }

template <>
void soEventObserver<soDisposeInstanceEventObserver>::addObserver(s16, s8) { }

template <>
void soEventObserver<ftOutsideEventObserver>::addObserver(s16, s8) { }
