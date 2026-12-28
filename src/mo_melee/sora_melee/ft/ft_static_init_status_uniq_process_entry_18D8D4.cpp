#include <types.h>

// MATCH-ONLY: stand-in base (no inline virtuals), so that nothing but the initialiser is emitted.
class soStatusUniqProcess {
public:
    soStatusUniqProcess() { }
    virtual ~soStatusUniqProcess();
};

// MATCH-ONLY: the static instance whose construction is this range; its vtable and destructor are external.
class ftStatusUniqProcessEntry : public soStatusUniqProcess {
public:
    virtual ~ftStatusUniqProcessEntry();
};

ftStatusUniqProcessEntry lbl_27_bss_4E9C;
