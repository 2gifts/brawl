#include <so/damage/so_damage_module_impl.h>
#include <types.h>

// HYPOTHESIS: the gimmick's damage module is the shared one with the effector slot passed in as an untyped pointer; this unit
// declares its own view of the class (yk/yk_normal.h keeps it opaque for the gimmicks that embed it).
class ykDamageModuleImpl : public soDamageModuleImpl {
public:
    ykDamageModuleImpl(soModuleAccesser* moduleAccesser, soArray<soDamage>* damages, void* unk, soDamageTransactor* transactor,
                       soEventObserverRegistrationDesc* registrationDesc);
    virtual ~ykDamageModuleImpl();
};

ykDamageModuleImpl::ykDamageModuleImpl(soModuleAccesser* moduleAccesser, soArray<soDamage>* damages, void* unk,
                                       soDamageTransactor* transactor, soEventObserverRegistrationDesc* registrationDesc)
    : soDamageModuleImpl(moduleAccesser, damages, static_cast<soDamageEffector*>(unk), transactor, registrationDesc) { }

// TODO: clean up, give variables real names
namespace jj_26F128 {
extern "C" void* __dynamic_cast(void*, long, const void*, const void*, short);
extern "C" void fn_27_2636B4(void*, int, int, void*);
extern const char __RTTI__11StageObject[];
extern const char __RTTI__8Yakumono[];
extern const float lbl_27_rodata_43C8;

struct Result {
    int unk0;
    int unk4;
    float unk8;
    float unkC;
};

class Getter {
public:
    virtual void vf0();
    virtual Result* get();
};

class Caller {
public:
    virtual void vf0();
    virtual int get(int arg);
};

struct Mid {
    char pad0[8];
    void* unk8;
};

class Owner {
public:
    char pad0[0x3C];
    Mid* unk3C;
    Getter* unk40;
};

extern "C" int fn_27_26F128(Owner* self, int arg) {
    Result* r = self->unk40->get();
    if (r->unkC > lbl_27_rodata_43C8 || r->unk8 > lbl_27_rodata_43C8) {
        void* p = __dynamic_cast(self->unk3C->unk8, 0x3C, __RTTI__8Yakumono, __RTTI__11StageObject, 1);
        int v = reinterpret_cast<Caller*>(self->unk40)->get(arg);
        fn_27_2636B4(p, arg, v, (char*)self + 0x64);
        return 1;
    }
    return 0;
}
}

// TODO: clean up, give variables real names
namespace jj_26F1F8 {
extern "C" void __dt__18ykDamageModuleImplFv(void*);

extern "C" void fn_27_26F1F8(void* self) {
    __dt__18ykDamageModuleImplFv(reinterpret_cast<u8*>(self) - 0x24);
}
}

void operator delete(void*);
// TODO: clean up, give variables real names
namespace jj_26F0D0 {
extern "C" void* __dt__18soDamageModuleImplFv(void*, short);

extern "C" void* __dt__18ykDamageModuleImplFv(void* self, int flag) {
    if (self) {
        __dt__18soDamageModuleImplFv(self, 0);
        if (flag > 0) {
            operator delete(self);
        }
    }
    return self;
}
}

