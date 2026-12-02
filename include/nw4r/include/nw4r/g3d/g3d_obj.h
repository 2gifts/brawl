#pragma once

#include <StaticAssert.h>

#ifdef GR_YAKUMONO_UNIT
extern int lbl_8040ABD8[];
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

#ifdef GR_YAKUMONO_UNIT
            struct TypeObj {
                int* m_typeInfo;
                TypeObj(int* typeInfo) : m_typeInfo(typeInfo) { }
            };
            static inline u32 IsDerivedFromTypeObj(G3dObj* pObj, const TypeObj& type) {
                return pObj->IsDerivedFrom((int*)&type);
            }
            template <typename TTo>
            static inline TTo DynamicCast(G3dObj* pObj) {
                return (pObj != 0 && IsDerivedFromTypeObj(pObj, TypeObj(lbl_8040ABD8))) ? static_cast<TTo>(pObj) : 0;
            }
#endif
        };
    }
}