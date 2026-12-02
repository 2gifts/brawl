#pragma force_active off
#define SO_ARRAY_FIXED_EXTERNAL_IS_EMPTY
#include <so/templates/so_instance_manager.h>
#include <new>

class soLogEventObserver;
class soTurnEventObserver;
class soGimmickEventObserver;
class soDisposeInstanceEventObserver;
class soModelEventObserver;
class soItemManageEventObserver;
class soCollisionSearchEventObserver;
class soSituationEventObserver;
class soMotionEventObserver;
class soCollisionAbsorberEventObserver;
class soCollisionReflectorEventObserver;
class soCollisionShieldEventObserver;
class soStatusEventObserver;
class soCatchEventObserver;
class soCaptureEventObserver;
class soAnimCmdEventObserver;
class soLinkEventObserver;
class soDamageEventObserver;
class soCollisionCatchEventObserver;
class soCollisionHitEventObserver;
class soCollisionAttackEventObserver;
class soArticleEventObserver;

// MATCH-ONLY: constructing each null manager forces its vtable, which emits the inherited weak add / atIndexFast.
void vela_useLog(void* p) { new (p) soInstanceManagerFullPropertyNull<soLogEventObserver*>(); }
void vela_useTurn(void* p) { new (p) soInstanceManagerFullPropertyNull<soTurnEventObserver*>(); }
void vela_useGimmick(void* p) { new (p) soInstanceManagerFullPropertyNull<soGimmickEventObserver*>(); }
void vela_useDisposeInstance(void* p) { new (p) soInstanceManagerFullPropertyNull<soDisposeInstanceEventObserver*>(); }
void vela_useModel(void* p) { new (p) soInstanceManagerFullPropertyNull<soModelEventObserver*>(); }
void vela_useItemManage(void* p) { new (p) soInstanceManagerFullPropertyNull<soItemManageEventObserver*>(); }
void vela_useCollisionSearch(void* p) { new (p) soInstanceManagerFullPropertyNull<soCollisionSearchEventObserver*>(); }
void vela_useSituation(void* p) { new (p) soInstanceManagerFullPropertyNull<soSituationEventObserver*>(); }
void vela_useMotion(void* p) { new (p) soInstanceManagerFullPropertyNull<soMotionEventObserver*>(); }
void vela_useCollisionAbsorber(void* p) { new (p) soInstanceManagerFullPropertyNull<soCollisionAbsorberEventObserver*>(); }
void vela_useCollisionReflector(void* p) { new (p) soInstanceManagerFullPropertyNull<soCollisionReflectorEventObserver*>(); }
void vela_useCollisionShield(void* p) { new (p) soInstanceManagerFullPropertyNull<soCollisionShieldEventObserver*>(); }
void vela_useStatus(void* p) { new (p) soInstanceManagerFullPropertyNull<soStatusEventObserver*>(); }
void vela_useCatch(void* p) { new (p) soInstanceManagerFullPropertyNull<soCatchEventObserver*>(); }
void vela_useCapture(void* p) { new (p) soInstanceManagerFullPropertyNull<soCaptureEventObserver*>(); }
void vela_useAnimCmd(void* p) { new (p) soInstanceManagerFullPropertyNull<soAnimCmdEventObserver*>(); }
void vela_useLink(void* p) { new (p) soInstanceManagerFullPropertyNull<soLinkEventObserver*>(); }
void vela_useDamage(void* p) { new (p) soInstanceManagerFullPropertyNull<soDamageEventObserver*>(); }
void vela_useCollisionCatch(void* p) { new (p) soInstanceManagerFullPropertyNull<soCollisionCatchEventObserver*>(); }
void vela_useCollisionHit(void* p) { new (p) soInstanceManagerFullPropertyNull<soCollisionHitEventObserver*>(); }
void vela_useCollisionAttack(void* p) { new (p) soInstanceManagerFullPropertyNull<soCollisionAttackEventObserver*>(); }
void vela_useArticle(void* p) { new (p) soInstanceManagerFullPropertyNull<soArticleEventObserver*>(); }

class soAnimCmdAddressPackConv;
template bool soArrayFixed<soAnimCmdAddressPackConv>::isEmpty() const;
