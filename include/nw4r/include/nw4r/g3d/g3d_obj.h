#pragma once

#include <StaticAssert.h>

#if defined(GR_YAKUMONO_UNIT) || defined(GR_G3D_DYNAMIC_CAST) || defined(G3D_OBJ_TYPEOBJ_EQ)
extern int TYPE_NAME__Q34nw4r3g3d6ScnMdl[];
#endif

namespace nw4r {
    namespace g3d {
        class G3dObj {
        public:
            void Destroy();
            G3dObj* DetachFromParent();

            virtual u32 IsDerivedFrom(int* unk1);
            virtual void G3dProc(int unk1, int unk2, int unk3);
            virtual ~G3dObj();

#if defined(GR_YAKUMONO_UNIT) || defined(GR_G3D_DYNAMIC_CAST) || defined(G3D_OBJ_TYPEOBJ_EQ)
            struct TypeObj {
                int* m_typeInfo;
                TypeObj(int* typeInfo) : m_typeInfo(typeInfo) { }
#ifdef G3D_OBJ_TYPEOBJ_EQ
                bool operator==(const TypeObj& other) const { return m_typeInfo == other.m_typeInfo; }
#endif
            };
            static inline u32 IsDerivedFromTypeObj(G3dObj* pObj, const TypeObj& type) {
                return pObj->IsDerivedFrom((int*)&type);
            }
            template <typename TTo>
            static inline TTo DynamicCast(G3dObj* pObj) {
                return (pObj != 0 && IsDerivedFromTypeObj(pObj, TypeObj(TYPE_NAME__Q34nw4r3g3d6ScnMdl))) ? static_cast<TTo>(pObj) : 0;
            }
#endif
        };
    }
}