#pragma once

#include <so/so_heap_module.h>

class ykHeapModuleImpl : public soHeapModule {
public:
    ykHeapModuleImpl() : soHeapModule(false) { }
    virtual ~ykHeapModuleImpl();
    virtual HeapType getInstanceHeap() const;
    virtual HeapType getNWModelInstanceHeap() const;
    virtual HeapType getNWMotionInstanceHeap() const;
    virtual u32 getSlotNo() const;
};

extern ykHeapModuleImpl lbl_27_bss_5BD0;
