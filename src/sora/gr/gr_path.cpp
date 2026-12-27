#include <StaticAssert.h>
#include <gr/gr_path.h>
#include <types.h>

void grFixedPathCollection::relocation() {
    Vec3f* data;
    u32 offset = 0;
    const u32 count = m_count;

    m_paths = m_pathData;
    data = reinterpret_cast<Vec3f*>(m_paths + m_count);
    for (u32 i = 0; i != count; i++) {
        grFixedPath* p = &m_paths[i];
        p->m_data = data + offset;
        offset += p->m_offsetToNextEntry;
    }
}
