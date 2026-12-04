#define SO_INPUT_NULL_CTOR
#define FT_INPUT_UNIT
#define FT_INSTANCE_INFO_DTOR
#include <ai/ai_mgr.h>
#include <ft/ft_entry.h>
#include <ft/ft_entry_manager.h>
#include <ft/ft_input.h>
#include <ip/ip_human.h>
#include <ip/ip_null.h>
#include <so/so_array.h>
#include <so/templates/so_array_value_ftInstanceManager_InstanceInfo.h>
#include <types.h>

ftInput::~ftInput() {
    if (m_input != 0) {
        delete m_input;
        m_input = 0;
    }
    if (m_inputSub != 0) {
        delete m_inputSub;
        m_inputSub = 0;
    }
}

// The map also names an ftOwner helper setType__7ftInputFSc, so this one keeps its address name.
extern "C" void fn_27_1246B4(ftInput* self, s8 type) {
    g_aiMgr->set_ai_player(self->m_entry->m_playerNo, type, 0, -1);
}

void ftInput::setCpuType(int cpuType) {
    g_aiMgr->setCpuType(m_entry->m_playerNo, cpuType);
}

int ftInput::getCpuType() {
    return g_aiMgr->getCpuType(m_entry->m_playerNo);
}

int ftInput::getCpuRank() {
    return g_aiMgr->getCpuRank(m_entry->m_playerNo);
}

int ftInput::getType() {
    int player = m_entry->m_playerNo;
    aiMgr* mgr = g_aiMgr;
    if (player < 0 || (u32)player >= 14) {
        return -1;
    }
    return (u8)mgr->m_chrState[player];
}

// HYPOTHESIS: ftInput::setContNo (unnamed in sora_melee): hands the controller number to both controllers.
extern "C" void fn_27_124830(ftInput* input, int contNo) {
    if (input->m_input != 0) {
        static_cast<IpHuman*>(input->m_input)->setContNo(contNo);
    }
    if (input->m_inputSub != 0) {
        static_cast<IpHuman*>(input->m_inputSub)->setContNo(contNo);
    }
}

void ftInput::process() {
    if (m_input == 0) {
        return;
    }
    if (m_entry->unkF == 6) {
        return;
    }
    static_cast<IpHuman*>(m_input)->IpHuman::update();
}

void ftInput::syncManager() {
    ftEntryManager* manager = g_ftEntryManager;
    s32 count = 0;
    s32 num = manager->m_entryArrayVector.size();
    for (s32 i = 0; i < num; i++) {
        ftInput* input = manager->m_entryArrayVector.at(i)->m_input;
        bool active = false;
        if (input->unk0_80) {
            if (input->unk8 != 0) {
                active = true;
            }
        }
        if (active) {
            count++;
        }
    }
    if (count == 0) {
        aiMgr::setEnable(0);
    } else {
        aiMgr::setEnable(1);
    }
}

template soArrayVector<ftInstanceManager::InstanceInfo, 16>::~soArrayVector();
