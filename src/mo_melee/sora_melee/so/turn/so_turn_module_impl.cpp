#define SO_TURN_MODULE_IMPL_FULL
#define SO_EVENT_PRESENTER_UNIT_ID_ACCESSOR
#include <so/turn/so_turn_module_impl.h>
#include <so/so_module_accesser.h>
#include <so/posture/so_posture_module_simple.h>
#include <types.h>
#include <so/damage/so_damage_module_impl.h>
#include <so/event/so_event_system.h>
#include <math.h>

inline soTurnModule::~soTurnModule() { }

// The turn presenter caches the observer list after looking up its event unit.
template <>
inline soEventPresenter<soTurnEventObserver>::soEventPresenter(s16 manageId, s16 unitId)
    : m_manageID(manageId), m_unitID(unitId), m_obsrvrList(nullptr) {
    if (m_manageID > 0) {
        lookupObserverList();
    }
}

soTurnModuleImpl::soTurnModuleImpl(soModuleAccesser* acc)
    : soAnimCmdEventObserver(static_cast<soEventManager&>(acc->getEventManageModule()).getManageId(), (s8)-1),
      soEventPresenter<soTurnEventObserver>(static_cast<soEventManager&>(acc->getEventManageModule()).getManageId(), (s16)0x12),
      m_moduleAccesser(acc), m_turnData(NULL), unk24(0), m_lr(0.0f), m_rotY(0.0f), unk30(0.0f),
      m_state(0), m_changeLr(0), m_lrReversed(0), m_isExtern(0), m_omitIntermediate(0) { }

soTurnModuleImpl::~soTurnModuleImpl() { }

void soTurnModuleImpl::activate() {
    end();
}

void soTurnModuleImpl::set(const soTurnData* data, bool changeLr, bool isExtern, float lr) {
    m_state = 1;
    m_turnData = data;
    m_changeLr = changeLr;
    unk24 = 0;
    m_lrReversed = false;
    m_lr = lr;
    m_isExtern = isExtern;
}

void soTurnModuleImpl::end() {
    m_state = 0;
    m_rotY = unk30 = 0.0f;
    Vec3f rot(0.0f, 0.0f, 0.0f);
    m_moduleAccesser->getPostureModule().setRot(&rot, 0);
    m_isExtern = 0;
}

// Steps the turn one frame: the y rotation follows the turn data, the facing is reversed once the rotation passes
// 90 degrees (or at the end), and the turn observers are told of the new facing.
void soTurnModuleImpl::update(bool active) {
    if (!isTurn()) {
        return;
    }
    Vec3f rot = m_moduleAccesser->getPostureModule().getRot(0);
    if (active == true) {
    float lr = m_moduleAccesser->getPostureModule().getLr();
    float angle = m_turnData->angles[unk24];
    m_rotY = angle;
    unk24++;
    if (m_state == 1 && (float)fabs(angle) >= 90.0f) {
        m_state = 2;
        if (m_changeLr == true && !m_moduleAccesser->getPostureModule().isRotYLrDifferentInnerLr()) {
            m_moduleAccesser->getPostureModule().setLr(-lr);
            m_lrReversed = true;
            soInstanceManagerFullProperty<soTurnEventObserver*>* const list = getObserverList();
            int count = list->size();
            for (int i = 0; i < count; i++) {
                list->atIndex(i)->notifyEventTurn(m_lr, -lr, m_moduleAccesser);
            }
        }
    }
    // BYTES: the frame index and the end frame are compared signed.
    if ((int)unk24 >= (int)m_turnData->endFrame) {
        m_state = 0;
        m_rotY = 0.0f;
        m_moduleAccesser->getPostureModule().updateRotYLr();
        if (m_changeLr == true && m_lrReversed == false) {
            m_moduleAccesser->getPostureModule().setLr(-lr);
            soInstanceManagerFullProperty<soTurnEventObserver*>* const list = getObserverList();
            int count = list->size();
            for (int i = 0; i < count; i++) {
                list->atIndex(i)->notifyEventTurn(m_lr, -lr, m_moduleAccesser);
            }
        }
        m_moduleAccesser->getDamageModule().leaveTurnDamage();
    }
    float rotY = m_rotY;
    if (m_omitIntermediate == true) {
        if (m_state == 1) {
            rotY = 0.0f;
        } else if (m_state == 2) {
            rotY = 180.0f;
        }
    }
    rot.m_y = rotY;
    unk30 = m_rotY;
    m_moduleAccesser->getPostureModule().setRot(&rot, 0);
    if (m_state == 0) {
        m_moduleAccesser->getPostureModule().fixRot();
    }
    } else {
        float rotY = unk30;
        if (m_omitIntermediate == true) {
            if (m_state == 1) {
                rotY = 0.0f;
            } else if (m_state == 2) {
                rotY = 180.0f;
            }
        }
        rot.m_y = rotY;
        m_moduleAccesser->getPostureModule().setRot(&rot, 0);
    }
}

// TODO: clean up, give variables real names
namespace jj_69EBC {
extern "C" void fn_27_69EBC(void) {}
}

bool soTurnModuleImpl::isObserv(char group) {
    return group == 0x20;
}

// TODO: clean up, give variables real names
namespace jj_69ED4 {
typedef unsigned long u32;
struct ArgData { int type; u32 data; };
struct Arg {
 const ArgData* p; unsigned char null;
 Arg(const ArgData* q):p(q),null(0){}
 int type() const { return null==1?-1:p->type; }
 u32 value() const { return null==1?0:p->data; }
 bool boolean() const { return null==1?false:p->data!=0; }
};
struct List {
 virtual void v0();
 virtual void v1();
 virtual const ArgData* at(int) const;
 virtual int size() const;
 char data[12];
 Arg get(int i) const { Arg a(at(i)); return a; }
 int count() const { return size(); }
};
struct Cmd {
 virtual void v0();
 virtual signed char group();
 virtual signed char type();
 virtual void v3();
 virtual void v4();
 virtual List args();
};
struct Obj {
 virtual void v0();
 virtual void v1();
 virtual void set(void*,bool,int);
 virtual void reset();
 virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
 virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
 virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
 virtual void v16(); virtual void v17(); virtual void v18();
 virtual int valid(signed char);
};
struct Sub {
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
 virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
 virtual void v8(); virtual void act();
};
struct Modules { char pad[12]; Sub* sub; };
struct Access { char pad[0xd8]; Modules* modules; };
extern "C" void* getConstantIndefinite__15soValueAccesserFP16soModuleAccesserUlUl(Access*,u32,u32);
extern "C" bool notifyEventAnimCmd__16soTurnModuleImplFP9acAnimCmdP16soModuleAccesserl(Obj* self,Cmd* cmd,Access* acc) {
 if (!self->valid(cmd->group())) return 0;
 if (cmd->type()<=-1 || cmd->type()>=2) return 0;
 switch(cmd->type()) {
 case 0: {
 const List args=cmd->args();
 void* value;
 if(args.get(0).type()==5)
 value=getConstantIndefinite__15soValueAccesserFP16soModuleAccesserUlUl(acc,args.get(0).value(),0);
 else return 1;
 bool flag=true;
 if(args.count()>1) {
 if(args.get(1).type()==3) flag=args.get(1).boolean();
 else return 1;
 }
 acc->modules->sub->act();
 self->set(value,flag,0);
 return 1;
 }
 case 1:self->reset();return 1;
 }
 return 0;
}
}
