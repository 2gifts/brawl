#define SO_INSTANCE_MANAGER_PROPERTY_FORWARDERS
#include <so/so_instance_manager.h>

class ftEntryEventObserver;

template <>
s32 soInstanceManagerFullProperty<ftEntryEventObserver*>::add(ftEntryEventObserver*& observer, s32 id) {
    return add(observer, id, soAttributeFlag(), -1);
}

template <>
ftEntryEventObserver*& soInstanceManagerFullProperty<ftEntryEventObserver*>::atIndexFast(s32 index) {
    return at(index);
}
