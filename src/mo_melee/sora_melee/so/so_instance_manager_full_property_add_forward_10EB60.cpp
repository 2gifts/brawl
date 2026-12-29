#define SO_INSTANCE_MANAGER_PROPERTY_FORWARDERS
#include <so/so_instance_manager.h>

class ftOutsideEventObserver;

template <>
s32 soInstanceManagerFullProperty<ftOutsideEventObserver*>::add(ftOutsideEventObserver*& observer, s32 id) {
    return add(observer, id, soAttributeFlag(), -1);
}

template <>
ftOutsideEventObserver*& soInstanceManagerFullProperty<ftOutsideEventObserver*>::atIndexFast(s32 index) {
    return at(index);
}
