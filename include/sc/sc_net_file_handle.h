#pragma once

#include <gf/gf_file_io_handle.h>
#include <types.h>

// A file of a menu that is read when the scene starts (the handle is the only thing it holds).
struct scNetFileHandle : gfFileIOHandle {
    scNetFileHandle() { m_request = NULL; }
};
