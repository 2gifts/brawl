// BYTES: this unit has its own copy of the soItemSearch destructor and expands the soItemSearchImpl one.
#define SO_ITEM_SEARCH_INLINE_DTORS
#define SO_NULLABLE_INLINE_CTOR
// BYTES: soNull is in none of the base lists of this unit's type information.
#define SO_NULL_BASE_PRIVATE
#include <ft/dedede/ft_dedede_waddledee_search_impl.h>
#include <gf/gf_task_scheduler.h>
#include <so/area/so_area_module_impl.h>
#include <so/so_module_accesser.h>
#include <so/work/so_work_manage_module_impl.h>
#include <wn/dedede/wn_dedede_follower.h>
#include <wn/weapon.h>
#include <types.h>

// HYPOTHESIS: the area contact of an article (category 4, kind 0x1d) with its task id and its offset from the fighter.
struct ftDededeWaddledeeContact {
    int unk0;
    int unk4;
    int m_taskId;  // 0x8
    u8 m_category; // 0xc
    u8 m_kind;     // 0xd
    u8 unkE[2];
    Vec2f m_offset; // 0x10
};

bool ftDededeWaddledeeSearchImpl::search(int* areaId, u32 unk, soModuleAccesser* moduleAccesser) {
    return soItemSearchImpl::search(areaId, unk, moduleAccesser);
}

// The closest Waddle Dee (article kind 0x33) in range that can be picked up: its kind and task id go to work ints 0x10000043
// and 0x10000044 (both -1 when there is none).
bool ftDededeWaddledeeSearchImpl::searchWaddledee(Result* result, soModuleAccesser* moduleAccesser) {
    int count = moduleAccesser->getAreaModule().getAreaContactCount(-1);
    moduleAccesser->getWorkManageModule().setInt(-1, 0x10000043);
    moduleAccesser->getWorkManageModule().setInt(-1, 0x10000044);
    if (count > 0) {
        float best = 3.4028235e38f;
        const ftDededeWaddledeeContact* found = NULL;
        int foundKind = -1;
        for (int i = 0; i < count; i++) {
            const ftDededeWaddledeeContact* contact =
                reinterpret_cast<const ftDededeWaddledeeContact*>(moduleAccesser->getAreaModule().getAreaContactLog(-1, i));
            if (contact->m_category == 4 && contact->m_kind == 0x1d) {
                float distance = contact->m_offset.m_x * contact->m_offset.m_x + contact->m_offset.m_y * contact->m_offset.m_y;
                if (distance < best) {
                    gfTask* task = gfTaskScheduler::getInstance()->getTaskById(gfTask::Category_Weapon, contact->m_taskId);
                    if (task) {
                        int kind = dynamic_cast<Weapon*>(task)->soGetSubKind();
                        // BYTES: the early exit keeps the flag in its own register (an `&&` condition shares the zero).
                        bool pickable = false;
                        do {
                            if (kind != 0x33) {
                                break;
                            }
                            if (dynamic_cast<wnDededeFollower*>(task)->isPickup()) {
                                pickable = true;
                            }
                        } while (0);
                        if (pickable) {
                            found = contact;
                            best = distance;
                            foundKind = kind;
                        }
                    }
                }
            }
        }
        if (found) {
            result->unk4 = 0;
            moduleAccesser->getWorkManageModule().setInt(foundKind, 0x10000043);
            moduleAccesser->getWorkManageModule().setInt(found->m_taskId, 0x10000044);
            return true;
        }
    }
    return false;
}

// BYTES: the module has its own copy of the soItemSearch destructor here, ahead of the search's.
soItemSearch::~soItemSearch() { }

ftDededeWaddledeeSearchImpl::~ftDededeWaddledeeSearchImpl() { }

ftDededeWaddledeeSearchImpl g_ftDededeWaddledeeSearchImpl;
