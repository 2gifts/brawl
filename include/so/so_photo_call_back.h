#pragma once

// Local shadow of BrawlHeaders: restore the photo-controller callback slots.
#include <StaticAssert.h>
#include <ut/ut_list.h>

class cmPhotoCallBack : public utListNode {
public:
    cmPhotoCallBack();
#if (defined(FT_MARTH_PHOTO_CALLBACK_NOINLINE) && defined(FT_REL_LINK_EXTERN)) || \
    defined(CM_PHOTO_CALL_BACK_IMPL) || defined(CM_PHOTO_CALL_BACK_EXTERNAL_DTOR)
    virtual ~cmPhotoCallBack(); // BYTES: use the out-of-line destructor from cm_controller_photo.cpp.
#else
    virtual ~cmPhotoCallBack()
#ifdef FT_MARTH_PHOTO_CALLBACK_NOINLINE
        __attribute__((never_inline)) // BYTES: Marth tears down the photo base out of line.
#endif
    { }
#endif
#if defined(FT_MARTH_PHOTO_CALLBACK_NOINLINE) && defined(FT_REL_LINK_EXTERN)
    // MATCH-ONLY/HYPOTHESIS: pure in the REL (the weak soPhotoCallBack vtable has zero words in both slots).
    virtual void photoMoved() = 0;
    virtual void photoExit() = 0;
#elif defined(CM_PHOTO_CALL_BACK_IMPL)
    // HYPOTHESIS: the controller passes the address of a flag to both (see below); the unit that defines them
    // declares the argument.
    virtual void photoMoved(bool* moved);
    virtual void photoExit(bool* show);
#else
    virtual void photoMoved();
#ifdef SO_PHOTO_CALL_BACK_EXIT_ARG
    // HYPOTHESIS: the controller passes a flag to photoExit (the item callback shows its item again only when it is
    // set); the fighters' overrides ignore it.
    // TODO: clean up: declare the argument for every user once the fighter overrides are renamed with it.
    virtual void photoExit(bool* show);
#else
    virtual void photoExit();
#endif
#endif
};

class soPhotoCallBack : public cmPhotoCallBack {
public:
#ifdef FT_LINK_ORDER
    // BYTES, link order: declared again ahead of the destructor, which puts the destructor's thunk before theirs.
    virtual void photoMoved() = 0;
    virtual void photoExit() = 0;
#endif
    virtual ~soPhotoCallBack() { }
    void addCallback();
    void removeCallBack();
};
static_assert(sizeof(soPhotoCallBack) == 0xc, "Class is the wrong size!");
