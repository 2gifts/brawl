#include <so/so_array.h>
#include <types.h>

enum soCollisionHitStatus { soCollisionHitStatus_Unk0 };
struct acAnimCmdConv;
class wnPikminPikmin;

#pragma dont_inline on
void matchOnlyFt196664Ctors(soCollisionHitStatus* p, void* q) {
    soArrayContractibleNull<const acAnimCmdConv*> a;
    soArrayContractibleTable<const soCollisionHitStatus> b(p, 0);
}
void matchOnlyFt196664List() {
    soArrayList<wnPikminPikmin*, 10> list;
}
#pragma dont_inline reset
