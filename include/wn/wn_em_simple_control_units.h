#pragma once

// The animation command unit array of wn_em_simple.cpp (wn/wn_em_simple.h includes it in place); the unit includes it
// first, so the instance manager classes are defined before the engine classes (their type information ends its .data).
#include <so/so_array.h>
#include <so/so_instance_manager.h>
#include <so/anim/so_anim_cmd_control_unit.h>

// The same for the animation command units; the unit has its own copy of the unchecked accessor.
template <s32 C>
class soArrayVector<soInstanceUnitFullProperty<soAnimCmdControlUnit>, C> :
    public soArrayVectorAbstract<soInstanceUnitFullProperty<soAnimCmdControlUnit> > {
    s32 m_topIndex : sizeof(bit_width<C>) + 1;
    s32 m_lastIndex : sizeof(bit_width<C>) + 1;
    s32 m_size : sizeof(bit_width<C>) + 1;
    u32 m_isFull : 1;
    soInstanceUnitFullProperty<soAnimCmdControlUnit> m_elements[C];
public:
    soArrayVector(s32 = 0);
    virtual s32 size() const;
    virtual ~soArrayVector();
    virtual s32 capacity() const;
    virtual bool isFull() const;
    virtual soInstanceUnitFullProperty<soAnimCmdControlUnit>& atFastAbstractSub(s32 index) const;
    virtual soInstanceUnitFullProperty<soAnimCmdControlUnit>& getArrayValueConst(s32 index);
    virtual s32 getTopIndex() const;
    virtual s32 getLastIndex() const;
    virtual void setSize(s32 size);
    virtual void setTopIndex(s32 topIndex);
    virtual void setLastIndex(s32 lastIndex);
    virtual void onFull();
    virtual void offFull();
    soInstanceUnitFullProperty<soAnimCmdControlUnit>& atFast(s32 idx) const {
        s32 i = m_topIndex + idx;
        if (i >= C)
            i -= C;
        return const_cast<soInstanceUnitFullProperty<soAnimCmdControlUnit>&>(m_elements[i]);
    }
};
