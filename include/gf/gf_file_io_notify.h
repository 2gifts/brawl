#pragma once

#include <types.h>

class gfFileIORequest;

// The request manager checks the state at offset 0 and the vtable at offset 4.
class gfFileIONotify {
public:
    gfFileIONotify() : m_state(0x10000000) { }
    ~gfFileIONotify() { m_state = 0x20000000; }
    u32 m_state;
    virtual void notify(gfFileIORequest* request);
};
