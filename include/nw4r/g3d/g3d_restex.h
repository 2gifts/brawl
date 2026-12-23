#pragma once

// Supersedes include/nw4r/include/nw4r/g3d/g3d_restex.h (shadows it via -I include).
// Adds the opt-in declarations behind NW4R_G3D_RES_TLUT_OBJ_DATA. Keep in sync.

#include <StaticAssert.h>
#include <nw4r/g3d/g3d_rescommon.h>
#include <nw4r/g3d/g3d_resmat.h>
#include <nw4r/g3d/g3d_resnode.h>
#include <types.h>

namespace nw4r {
    namespace g3d {

        // TEX0 header. HYPOTHESIS: the names, from the file format; soModelModuleImpl reads the data offset.
        struct ResTexData {
            u32 m_magic;
            u32 m_size;
            u32 m_version;
            s32 m_toResFile;
            s32 m_dataOffset; // 0x10
            s32 m_nameOffset;
            u32 m_flags; // 0x18, HYPOTHESIS: bit 0 = has palette
            u16 m_width; // 0x1C HYPOTHESIS: the size in pixels (as in the ogws TEX0 header)
            u16 m_height; // 0x1E
        };

        class ResTex : public ResCommon<ResTexData> {

            /* data */
            public:
                inline ResTex() : ResCommon() {}
                inline ResTex(void* data) : ResCommon(data) {}
#ifdef NW4R_G3D_RES_TLUT_OBJ_DATA
                bool GetTexObjParam(void** data, u16* width, u16* height, GXTexFmt* format, f32* minLod, f32* maxLod,
                                    GXBool* mipmap) const;
                bool GetTexObjCIParam(void** data, u16* width, u16* height, GXCITexFmt* format, f32* minLod, f32* maxLod,
                                      GXBool* mipmap) const;
#endif
        };

#ifdef NW4R_G3D_RES_TLUT_OBJ_DATA
        // Opt-in: PLT0 header and handle, the palette of a color indexed texture.
        struct ResPlttData {
            char _0[0x10];
            s32 m_dataOffset; // 0x10 where the colors are (relative to the palette)
            char _14[4];
            s32 m_format; // 0x18 format of the colors
            u16 m_numEntries; // 0x1C
            char _1e[2];
        };

        class ResPltt : public ResCommon<ResPlttData> {
        public:
            inline ResPltt() : ResCommon() {}
            inline ResPltt(void* data) : ResCommon(data) {}
        };
#endif

    } // namespace g3d
} // namespace nw4r
