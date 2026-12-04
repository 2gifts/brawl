#pragma force_active off
#define SO_MOTION_CACHE_NULL_DTOR
#include <so/so_array.h>
#include <so/so_array_vector_abstract_null.h>
#include <so/posture/so_posture_module_impl.h>
#include <so/damage/so_damage.h>
#include <so/status/so_status_module_impl.h>
#include <so/null/so_motion_anim_obj_cache_module_null.h>
#include <so/anim/so_anim_cmd_module_impl.h>
#include <so/collision/so_collision.h>
#include <new>

class acAnimCmdConv;

template <class T> class soGeneralFlag;
class soOtherAnim;
class soPartialAnim;
class soCameraSubject;
class soControllerClatter;
class soControllerImpl;
class soTransitionTermPack;
class soEffectContinual;
class soDamage;

#pragma dont_inline on
void so82584_use0(soStatusUniqProcessNull* p) { p->soStatusUniqProcessNull::~soStatusUniqProcessNull(); }
void so82584_use1(soMotionAnimObjCacheModuleNull* p) { p->soMotionAnimObjCacheModuleNull::~soMotionAnimObjCacheModuleNull(); }
void so82584_use2(void* p) { new (p) soArrayVectorAbstractNull<clTarget>(); }
void so82584_use3(void* p) { new (p) soArrayContractibleNull<const acAnimCmdConv*>(); }
void so82584_use4(void* p) { new (p) soArrayFixedNull<soAnimCmdAddressPackConv>(); }
void so82584_use5(void* p) { new (p) soArrayFixedNull<const acAnimCmdConv*>(); }
void so82584_use6(void* p) { new (p) soArrayNull<Vec3f>(); }
void so82584_d0(soArrayNull<int>* p) { p->soArrayNull<int>::~soArrayNull(); }
void so82584_d1(soArrayNull<soInterpolation<Vec3f> >* p) { p->soArrayNull<soInterpolation<Vec3f> >::~soArrayNull(); }
void so82584_d2(soArrayNull<soOtherAnim>* p) { p->soArrayNull<soOtherAnim>::~soArrayNull(); }
void so82584_d3(soArrayNull<soPartialAnim>* p) { p->soArrayNull<soPartialAnim>::~soArrayNull(); }
void so82584_d4(soArrayNull<soCameraSubject>* p) { p->soArrayNull<soCameraSubject>::~soArrayNull(); }
void so82584_d5(soArrayNull<soControllerClatter>* p) { p->soArrayNull<soControllerClatter>::~soArrayNull(); }
void so82584_d6(soArrayNull<soControllerImpl>* p) { p->soArrayNull<soControllerImpl>::~soArrayNull(); }
void so82584_d7(soArrayNull<soTransitionTermPack>* p) { p->soArrayNull<soTransitionTermPack>::~soArrayNull(); }
void so82584_d8(soArrayNull<soEffectContinual>* p) { p->soArrayNull<soEffectContinual>::~soArrayNull(); }
void so82584_d9(soArrayNull<soDamage>* p) { p->soArrayNull<soDamage>::~soArrayNull(); }
void so82584_d10(soArrayNull<soGeneralFlag<long> >* p) { p->soArrayNull<soGeneralFlag<long> >::~soArrayNull(); }
#pragma dont_inline reset
