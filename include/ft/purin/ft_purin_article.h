#pragma once

#include <ft/builder/ft_dol_array_list.h>
#include <ft/builder/ft_builder_article.h>
#include <so/article/so_article_mediator.h>
#include <so/article/so_article_array.h>
#include <so/article/so_generate_article_manage_module.h>
#include <wn/wn_simple.h>
#include <ft/ft_common_data_accesser.h>

template <>
class soArrayVector<soArticleEventObserver, 2> : public soArrayVectorAbstract<soArticleEventObserver> {
    s32 m_topIndex : sizeof(bit_width<2>) + 1;
    s32 m_lastIndex : sizeof(bit_width<2>) + 1;
    s32 m_size : sizeof(bit_width<2>) + 1;
    u32 m_isFull : 1;
    struct ObserverSlot { soArticleEventObserver m_observer; u32 m_unkC; };
    ObserverSlot m_elements[2];
public:
    soArrayVector(s32 = 0);
    soArrayVector(s32 size, s32);
    soArrayVector(s32 size, const soArticleEventObserver& element, s32);
    virtual s32 size() const;
    virtual ~soArrayVector();
    virtual s32 capacity() const;
    virtual bool isFull() const;
    virtual soArticleEventObserver& atFastAbstractSub(s32 index) const;
    virtual soArticleEventObserver& getArrayValueConst(s32 index);
    virtual s32 getTopIndex() const;
    virtual s32 getLastIndex() const;
    virtual void setSize(s32 size);
    virtual void setTopIndex(s32 topIndex);
    virtual void setLastIndex(s32 lastIndex);
    virtual void onFull();
    virtual void offFull();
};
static_assert(sizeof(soArrayVector<soArticleEventObserver, 2>) == 0x2c, "Observer array layout is wrong!");
