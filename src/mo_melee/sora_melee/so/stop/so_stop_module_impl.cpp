#include <ac/ac_anim_cmd_impl.h>
#include <so/so_value_accesser.h>
#include <so/stop/so_stop_module_impl.h>
#include <so/so_module_accesser.h>
#include <so/so_world.h>
#include <so/event/so_event_system.h>
#include <so/link/so_link_module_impl.h>
#include <so/status/so_status_module_impl.h>
#include <math.h>
#include <types.h>

inline void soStopModuleImpl::updateStop() {
    u32 isHit = m_isHit;
    if (!isHit && !m_isOtherStop && !m_isLinkStop && !m_isSpecialStop && !g_soWorld->m_12) {
        if (m_isStop == true) {
            bool isDamage = m_isDamage;
            m_isStop = false;
            m_isHit = false;
            m_hitStopRealFrame = 0;
            m_hitStopFrameFix = 0;
            m_isLinkStop = false;
            m_isDamage = false;
            m_moduleAccesser->getLinkModule().leaveLinkStop();
            m_moduleAccesser->getStatusModule().leaveStop(m_moduleAccesser, isHit != 0, isDamage);
        }
    } else if (!m_isStop) {
        m_isStop = true;
        m_moduleAccesser->getLinkModule().toLinkStop();
    }
}

soStopModuleImpl::soStopModuleImpl(soModuleAccesser* acc) :
    soAnimCmdEventObserver(static_cast<soEventManager&>(acc->getEventManageModule()).getManageId(), (s8)-1) {
    m_hitStopRealFrame = 0;
    m_hitStopFrameFix = 0;
    m_otherStopFrame = 0;
    m_isStop = false;
    m_isHit = false;
    m_isDamage = false;
    m_isOtherStop = false;
    m_isLinkStop = false;
    m_isSpecialStop = false;
    m_moduleAccesser = acc;
}

soStopModule::~soStopModule() { }

soStopModuleImpl::~soStopModuleImpl() { }

void soStopModuleImpl::activate() {
    end();
    m_isSpecialStop = false;
}

void soStopModuleImpl::end() {
    m_hitStopRealFrame = 0;
    m_hitStopFrameFix = 0;
    m_otherStopFrame = 0;
    m_isStop = false;
    m_isHit = false;
    m_isDamage = false;
    m_isOtherStop = false;
    m_isLinkStop = false;
}

void soStopModuleImpl::setHitStopFrame(u32 duration, bool allowSDI) {
    if ((int)duration > 0) {
        m_isHit = true;
        m_hitStopRealFrame = duration;
        m_isDamage = allowSDI;
        if (m_hitStopFrameFix > (int)duration) {
            m_hitStopRealFrame = m_hitStopFrameFix;
        }
        m_hitStopFrameFix = 0;
        if (!m_isStop) {
            m_isStop = true;
            m_moduleAccesser->getLinkModule().toLinkStop();
        }
    }
}

void soStopModuleImpl::setHitStopFrameFix(s32 frame) {
    m_hitStopFrameFix = frame;
}

void soStopModuleImpl::cancelHitStop() {
    m_hitStopRealFrame = 0;
    m_hitStopFrameFix = 0;
    m_isHit = false;
    updateStop();
}

void soStopModuleImpl::setOtherStop(u32 duration) {
    if ((int)duration > 0 && (int)duration > m_otherStopFrame) {
        m_isOtherStop = true;
        m_otherStopFrame = duration;
        if (m_hitStopFrameFix > (int)duration) {
            m_otherStopFrame = m_hitStopFrameFix;
        }
        m_hitStopFrameFix = 0;
        if (!m_isStop) {
            m_isStop = true;
            m_moduleAccesser->getLinkModule().toLinkStop();
        }
    }
}

void soStopModuleImpl::cancelOtherStop() {
    m_otherStopFrame = 0;
    m_isOtherStop = false;
    updateStop();
}

void soStopModuleImpl::setLinkStop(u32 duration) {
    if (duration == 1) {
        if (m_isStop == true) {
            return;
        }
    } else if (m_isLinkStop == true) {
        m_isOtherStop = false;
        m_isHit = false;
    }
    m_isLinkStop = duration;
    updateStop();
}

void soStopModuleImpl::setSpecialStop(u32 duration) {
    m_isSpecialStop = duration;
    updateStop();
}

void soStopModuleImpl::update() {
    if (!g_soWorld->m_12) {
        if (m_otherStopFrame != 0 && --m_otherStopFrame == 0) {
            m_isOtherStop = false;
        }
        if (m_hitStopRealFrame != 0 && --m_hitStopRealFrame == 0) {
            m_isHit = false;
        }
    }
    if (m_isLinkStop == true && !m_moduleAccesser->getLinkModule().isValidLinkStop()) {
        setLinkStop(0);
        return;
    }
    updateStop();
}

bool soStopModuleImpl::isObserv(char group) {
    return group == 0x1C;
}

// The stop anim commands: type 0 sets the hit stop frames (frame count, then a flag), type 1 an "other" stop of the
// given frame count. A frame count is an int argument or a work value index.
bool soStopModuleImpl::notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, soAnimCmdEventS32 unk3) {
    s8 group = acmd->getGroup();
    if (!isObserv(group)) {
        return false;
    }
    if (acmd->getType() <= -1 || acmd->getType() >= 2) {
        return false;
    }
    switch (acmd->getType()) {
    case 0: {
        if (acmd->getArgNum() < 2 || acmd->getArgNum() > 2) {
            return true;
        }
        soArrayContractibleTable<const acCmdArgConv> argList = acmd->getArgList();
        int duration;
        if (acGetCmdArg(argList, 0).getArgType() == 0) {
            duration = acGetCmdArg(argList, 0).getIntData();
        } else if (acGetCmdArg(argList, 0).getArgType() == 5) {
            duration = soValueAccesser::getValueInt(moduleAccesser, acGetCmdArg(argList, 0).getValueIndexData(), 0);
        } else {
            return true;
        }
        setHitStopFrame(duration, acGetCmdArg(argList, 1).getBoolData());
        return true;
    }
    case 1: {
        if (acmd->getArgNum() < 1 || acmd->getArgNum() > 1) {
            return true;
        }
        soArrayContractibleTable<const acCmdArgConv> argList = acmd->getArgList();
        int duration;
        if (acGetCmdArg(argList, 0).getArgType() == 0) {
            duration = acGetCmdArg(argList, 0).getIntData();
        } else if (acGetCmdArg(argList, 0).getArgType() == 5) {
            duration = soValueAccesser::getValueInt(moduleAccesser, acGetCmdArg(argList, 0).getValueIndexData(), 0);
        } else {
            return true;
        }
        setOtherStop(duration);
        return true;
    }
    }
    return false;
}

s32 soStopModuleImpl::getHitStopFrame(float power, float mul) {
    return 0;
}

int soStopModuleImpl::calcHitStopFrame(float power, float mul, float add, float scale, float maxFrame) {
    if (power > 0.0f) {
        power = add + power * mul;
        power *= scale;
        if (power > maxFrame) {
            power = maxFrame;
        }
        return (float)floor(power);
    }
    return 0;
}
