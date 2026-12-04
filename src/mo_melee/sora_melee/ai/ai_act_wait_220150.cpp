#include <ai/ai_act.h>
#include <ai/ai_input.h>
#include <mt/mt_prng.h>
#include <types.h>

void aiAct::act_m_wait_init() {
    randi(100);
    m_unkD4[0] = randi(31) + 10;
}

void aiAct::act_m_wait(Vec2f* stick, ipPadButton* button) {
    if (m_stepFrame >= (s16)m_unkD4[0]) {
        set_id(0);
    }
}

void aiAct::act_d_wait_init() {
    int base;
    int range;
    int bonus;
    int prob;
    if (m_id == 0x3030) {
        base = 0x50;
        range = 0xa0;
        bonus = 0;
        prob = 0;
    } else if (m_id == 0x30e0) {
        base = 8;
        range = 0xc;
        bonus = 0;
        prob = 0;
    } else if (m_input->m_md == 1) {
        base = 5;
        range = 0x14;
        bonus = 0;
        prob = 0;
    } else {
        base = 10;
        range = 0x1e;
        bonus = 0;
        prob = 0;
    }
    int extra = randi(100) < prob ? bonus : 0;
    extra += randi(range + 1);
    m_unkD4[0] = base + extra;
    m_unkD4[1] = 0;
}
