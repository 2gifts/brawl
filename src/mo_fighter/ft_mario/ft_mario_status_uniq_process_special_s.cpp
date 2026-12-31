#define SO_STATUS_UNIQ_PROCESS_OUT_OF_LINE
// BYTES: the original calls the shared vector assignment.
#define MT_VEC2F_ASSIGN_NOINLINE
#include <so/so_module_accesser.h>
#include <so/status/so_status_module_impl.h>
#include <types.h>
#include <ft/ft_kinetic_energy.h>
#include <so/article/so_generate_article_manage_module.h>
#include <so/kinetic/so_kinetic_module_impl.h>
#include <so/motion/so_motion_module_impl.h>
#include <so/situation/so_situation_module_impl.h>
#include <so/so_value_accesser.h>
#include <so/work/so_work_manage_module_impl.h>

void ftKineticEnergyDisableAndClear(int, soModuleAccesser*);

class ftMarioStatusUniqProcessSpecialS : public soStatusUniqProcess {
public:
    virtual ~ftMarioStatusUniqProcessSpecialS();
    virtual void initStatus(soModuleAccesser* moduleAccesser);
    virtual void execStatus(soModuleAccesser* moduleAccesser);
    virtual void exitStatus(soModuleAccesser* moduleAccesser, int);
};

void ftMarioStatusUniqProcessSpecialS::initStatus(soModuleAccesser* moduleAccesser) {
    SituationKind situation = moduleAccesser->getSituationModule().getKind();
    switch (moduleAccesser->getMotionModule().getKind()) {
    default: moduleAccesser->getWorkManageModule().offFlag(0x22000012); break;
    case 0x1D0: moduleAccesser->getWorkManageModule().onFlag(0x22000012); break;
    }
    if (situation == 2) {
        Vec2f speed = moduleAccesser->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(1));
        soKineticEnergyNormal& stop = dynamic_cast<soKineticEnergyNormal&>(*moduleAccesser->getKineticModule().getEnergy(3));
        speed.m_x /= soValueAccesser::getConstantFloat(moduleAccesser, 4008, 0);
        stop.resetEnergy(6, Vec2f(speed.m_x, 0.0f), Vec3f(0.0f, 0.0f, 0.0f), moduleAccesser);
        stop.m_brake = Vec2f(soValueAccesser::getConstantFloat(moduleAccesser, 4009, 0), 0.0f);
        stop.enable();
        soKineticEnergy* gravity = moduleAccesser->getKineticModule().getEnergy(1);
        gravity->resetEnergy(0, Vec2f(0.0f, speed.m_y), Vec3f(0.0f, 0.0f, 0.0f), moduleAccesser);
        gravity->enable();
        ftKineticEnergyDisableAndClear(2, moduleAccesser);
        ftKineticEnergyDisableAndClear(0, moduleAccesser);
    }
}

void ftMarioStatusUniqProcessSpecialS::execStatus(soModuleAccesser* moduleAccesser) {
    if (moduleAccesser->getSituationModule().getKind() == 2) {
        ftKineticEnergyGravity& gravity = dynamic_cast<ftKineticEnergyGravity&>(*moduleAccesser->getKineticModule().getEnergy(1));
        gravity.enable();
        if (moduleAccesser->getWorkManageModule().isFlag(0x22000011) == true) {
            if (moduleAccesser->getWorkManageModule().isFlag(0x22000012) == false) {
                moduleAccesser->getWorkManageModule().onFlag(0x22000012);
                // The original reads the speed before the flag check, though both branches replace it.
                float speedY = gravity.getSpeed().m_y;
                if (moduleAccesser->getWorkManageModule().isFlag(0x1200003D) == false) {
                    moduleAccesser->getWorkManageModule().onFlag(0x1200003D);
                    speedY = soValueAccesser::getConstantFloat(moduleAccesser, 4010, 0);
                } else {
                    speedY = 0.0f;
                }
                gravity.m_speedY = speedY;
            }
            gravity.m_gravity = -soValueAccesser::getConstantFloat(moduleAccesser, 4011, 0);
            gravity.unk1C = soValueAccesser::getConstantFloat(moduleAccesser, 4012, 0);
        } else {
            gravity.m_gravity = -soValueAccesser::getConstantFloat(moduleAccesser, 3023, 0);
            gravity.unk1C = soValueAccesser::getConstantFloat(moduleAccesser, 3024, 0);
        }
    }
}

void ftMarioStatusUniqProcessSpecialS::exitStatus(soModuleAccesser* moduleAccesser, int) {
    moduleAccesser->getGenerateArticleManageModule().removeExist(0, 0);
}

inline ftMarioStatusUniqProcessSpecialS::~ftMarioStatusUniqProcessSpecialS() { }

// BYTES: the weak destructor is first used here (weak copy order: after exitStatus, before the static initializer),
// as the zero-code first use in gr_fzero_car.cpp; the linker strips this unused function. Without it the destructor
// comes after the static initializer; defined in the class, the vtable comes before the dynamic_cast type records.
static void nameCapeDestructorFirst(ftMarioStatusUniqProcessSpecialS* process) {
    process->~ftMarioStatusUniqProcessSpecialS();
}

ftMarioStatusUniqProcessSpecialS g_ftMarioStatusUniqProcessSpecialS;
