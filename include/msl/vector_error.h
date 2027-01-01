#pragma once

#include <types.h>

struct _FILE;
typedef struct _FILE FILE;
extern "C" int fprintf(FILE* file, const char* format, ...);
extern "C" void abort();
// HYPOTHESIS: stderr is the third stream in the MSL table.
extern "C" u8 __files[];

namespace std {
// BYTES: the scene shadow list and the BGM list share this allocation error string.
inline void __vector_alloc_error() {
    fprintf(reinterpret_cast<FILE*>(__files + 0xA0), "Memory allocation failure");
    abort();
}
} // namespace std
