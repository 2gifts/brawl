#pragma once
#include <StaticAssert.h>
#include <types.h>
// Local declaration shared by motion modules and abstract array instantiations.
class soMotionChangeParam {
public:
    int m_kind;
    float m_frame, m_rate;
    bool _12, _13, _14, _15; // soMotionModuleImpl::change tests them without narrowing
#ifdef SO_MOTION_MODULE_IMPL_UNIT
    ~soMotionChangeParam() { }
#elif defined(SO_MOTION_CHANGE_PARAM_DTOR)
    ~soMotionChangeParam(); // owned by another unit
#endif
#if defined(SO_MOTION_CHANGE_PARAM_DTOR) || defined(SO_MOTION_MODULE_IMPL_UNIT)
    // The motion module's constructor hands this constructor to __construct_array through __defctor__, whose body gives
    // the default values.
    soMotionChangeParam(int kind = -1, float frame = 0.0f, float rate = 1.0f, bool a = false, bool b = false, bool c = false, bool d = false) :
        m_kind(kind), m_frame(frame), m_rate(rate), _12(a), _13(b), _14(c), _15(d) { }
#elif defined(SO_MOTION_CHANGE_PARAM_CTOR_IN_CLASS)
    soMotionChangeParam() {}
    // The whole constructor in the class, without the default values of the motion module's form.
    soMotionChangeParam(int kind, float frame, float rate, bool a, bool b, bool c, bool d) :
        m_kind(kind), m_frame(frame), m_rate(rate), _12(a), _13(b), _14(c), _15(d) { }
#else
    soMotionChangeParam() {}
    soMotionChangeParam(int, float, float, bool, bool, bool, bool);
#endif
    void operator=(const soMotionChangeParam& other) {
        if (this != &other) {
            m_kind = other.m_kind;
            m_frame = other.m_frame;
            m_rate = other.m_rate;
            _12 = other._12; _13 = other._13; _14 = other._14; _15 = other._15;
        }
    }
};
static_assert(sizeof(soMotionChangeParam) == 16, "Class is wrong size!");
