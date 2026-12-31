#pragma once

#include <so/so_array.h>

#ifdef SO_ARRAY_CONTRACTIBLE_TABLE_ASSIGN_EXTERN
// BYTES: a unit whose original calls sora_melee's copy of the table assignment and emits none of its own (the Pikmin
// article, Dedede follower's activate).
#define FT_DOL_CONTRACTIBLE_TABLE_ASSIGN(T) soArrayContractibleTable& operator=(const soArrayContractibleTable& other);
#else
#define FT_DOL_CONTRACTIBLE_TABLE_ASSIGN(T)
#endif
// MATCH-ONLY: soArrayContractibleTable<T> instances whose constructor and destructor are in sora_melee.
#define FT_DOL_CONTRACTIBLE_TABLE(T)                                                           \
    template <>                                                                                \
    class soArrayContractibleTable<T> : public soArrayContractible<T>,                         \
                                        public soConnectable<soArrayContractibleTable<T> > {   \
        T* m_elements;                                                                         \
        s32 m_size;                                                                            \
    public:                                                                                    \
        soArrayContractibleTable();                                                                    soArrayContractibleTable(T* elements, s32 size);                                       \
        FT_DOL_CONTRACTIBLE_TABLE_ASSIGN(T)                                                    \
        virtual ~soArrayContractibleTable();                                                   \
        virtual T& at(s32 index);                                                              \
        virtual const T& at(s32 index) const;                                                  \
        virtual void shift();                                                                  \
        virtual void pop();                                                                    \
        virtual void clear();                                                                  \
        virtual s32 size() const;                                                              \
        virtual bool isNull() const;                                                           \
    };                                                                                         \
    static_assert(sizeof(soArrayContractibleTable<T>) == 0x10, "Class is wrong size!")
