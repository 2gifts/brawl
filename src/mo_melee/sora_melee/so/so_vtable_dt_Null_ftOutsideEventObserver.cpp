#define SO_INSTANCE_MANAGER_NULL_DTOR_OUT_OF_LINE
#include <so/so_instance_manager.h>

class ftOutsideEventObserver;

template <class T>
soInstanceManagerFullPropertyNull<T>::~soInstanceManagerFullPropertyNull() { }

template soInstanceManagerFullPropertyNull<ftOutsideEventObserver*>::~soInstanceManagerFullPropertyNull();
