#include <memory.h>
#include <stddef.h>
#include <nw4r/ut/ut_list.h>
#include <so/jostle/so_jostle_manager.h>
#include <types.h>

soJostleManager* soJostleManager::m_instance;

static inline void initLists(nw4r::ut::List* lists) {
    for (int i = 0; i < 4; i++) {
        nw4r::ut::List_Init(&lists[i], offsetof(soJostle, m_link));
    }
}
soJostleManager::soJostleManager() : gfTask("Jostle", Category_None, 0, Process_Effect, true) {
    initLists(m_checkList);
    initLists(m_referList);
    m_count = 0;
}

soJostleManager::~soJostleManager() {
    m_instance = NULL;
}

void soJostleManager::addCheckList(soJostle* jostle, s32 layer) {
    nw4r::ut::List_Append(&m_checkList[layer], jostle);
    if (!(m_count & 1)) {
        jostle->m_0x19 = 3;
    } else {
        jostle->m_0x19 = 1;
    }
    m_count++;
}

void soJostleManager::addReferList(soJostle* jostle, s32 layer) {
    nw4r::ut::List_Append(&m_referList[layer], jostle);
    if (!(m_count & 1)) {
        jostle->m_0x19 = 3;
    } else {
        jostle->m_0x19 = 1;
    }
    m_count++;
}

void soJostleManager::processBegin() {
    {
        int i = 0;
        nw4r::ut::List* list = m_checkList;
        for (; i < 4; i++, list++) {
            nw4r::ut::List_Init(list, offsetof(soJostle, m_link));
        }
    }
    {
        nw4r::ut::List* list = m_referList;
        int i = 0;
        for (; i < 4; i++, list++) {
            nw4r::ut::List_Init(list, offsetof(soJostle, m_link));
        }
    }
    m_count = 0;
}

// The log entry viewed as its front and back halves, which is how the clearing code indexes it.
struct soJostleLogSide {
    s32 m_no;
    float m_dist;
};
struct soJostleLogSides {
    soJostleLogSide m_side[2];
};

void soJostleManager::processEffect() {
    soJostleLog* log = (soJostleLog*)__alloca(m_count * sizeof(soJostleLog));
    s32 logNo = 0;
    for (s32 i = 0; i < 4; i++) {
        soJostle* jostle = NULL;
        while ((jostle = (soJostle*)nw4r::ut::List_GetNext(&m_checkList[i], jostle)) != NULL) {
            if (jostle->setLogNo(logNo) == true) {
                soJostleLogSides* sides = (soJostleLogSides*)log;
                sides[logNo].m_side[0].m_no = 0;
                sides[logNo].m_side[1].m_no = 0;
                logNo++;
            }
        }
        jostle = NULL;
        while ((jostle = (soJostle*)nw4r::ut::List_GetNext(&m_referList[i], jostle)) != NULL) {
            if (jostle->setLogNo(logNo) == true) {
                soJostleLogSides* sides = (soJostleLogSides*)log;
                sides[logNo].m_side[0].m_no = 0;
                sides[logNo].m_side[1].m_no = 0;
                logNo++;
            }
        }
    }
    for (s32 i = 0; i < 4; i++) {
        soJostle* jostle = NULL;
        while ((jostle = (soJostle*)nw4r::ut::List_GetNext(&m_checkList[i], jostle)) != NULL) {
            soJostle* other = jostle;
            while ((other = (soJostle*)nw4r::ut::List_GetNext(&m_checkList[i], other)) != NULL) {
                jostle->check(other, log, true);
            }
        }
    }
    for (s32 i = 0; i < 4; i++) {
        soJostle* jostle = NULL;
        while ((jostle = (soJostle*)nw4r::ut::List_GetNext(&m_checkList[i], jostle)) != NULL) {
            jostle->updatePosZ(log);
        }
    }
    for (s32 i = 0; i < 4; i++) {
        soJostle* jostle = NULL;
        while ((jostle = (soJostle*)nw4r::ut::List_GetNext(&m_referList[i], jostle)) != NULL) {
            soJostle* other = NULL;
            while ((other = (soJostle*)nw4r::ut::List_GetNext(&m_checkList[i], other)) != NULL) {
                jostle->check(other, log, false);
            }
        }
    }
    for (s32 i = 0; i < 4; i++) {
        soJostle* jostle = NULL;
        while ((jostle = (soJostle*)nw4r::ut::List_GetNext(&m_referList[i], jostle)) != NULL) {
            jostle->updatePosZ(log);
        }
    }
}
