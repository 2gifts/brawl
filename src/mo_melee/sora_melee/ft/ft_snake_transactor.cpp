// BYTES: the eject distance subtracts with the fresh-register paired-single form.
#define MT_VEC3F_SUB_FRESH_REGS_RESULT_FIRST
#define FT_KIRBY_ARTICLE_POOLS
#define SO_GLOW_MODULE_ATTACK_API
#include <StaticAssert.h>
#include <ft/ft_common_data_accesser.h>
#include <ft/ft_entry.h>
#include <ft/ft_resource_id_accesser_impl.h>
#include <ft/kirby/ft_kirby_copy_ability_id_converter.h>
#include <ft/snake/ft_snake_transactor.h>
#include <so/so_module_accesser.h>
#include <so/stageobject.h>
#include <so/status/so_status_module_impl.h>
#include <it/item.h>
#include <so/glow/so_glow_module_simple.h>
#include <wn/wn_simple_info.h>
#include <wn/wn_weapon_builder.h>

struct wnSimpleData;

// The simple article (wn/wn_simple.h needs the builder chain): the members this unit uses.
class wnSimple : public Weapon {
public:
    void activate(s32 founderTaskId, s32 resourceId, const wnSimpleData* data, bool unk0, bool unk1,
                  const Vec3f& position, s32 unk2, s32 unk3, s32 unk4, bool unk5, bool unk6, s32 unk7, s32 unk8,
                  bool unk9, s32 unk10, s32 unk11, bool unk12);
};


ftSnakeTransactor::ftSnakeTransactor() { }
ftSnakeTransactor::~ftSnakeTransactor() { }

// Kirby's copy hides in the box: simple article 0xd with entry 9 of Kirby's simple-article data.
bool ftSnakeTransactor::activeArticle(soArticle* article, soModuleAccesser* acc) {
    if (article->getArticleId() == 0xd) {
        wnSimple* box = dynamic_cast<wnSimple*>(article);
        if (box == NULL) {
            return false;
        }
        return activeArticle1(box, acc,
            dynamic_cast<ftResourceIdAccesserImpl&>(*acc->getResourceModule().getResourceIdAccesser()).getKirbyResId(Fighter_Snake),
            &(*g_ftCommonDataAccesser.getData(Fighter_Kirby)->unk64)[9]);
    }
    return false;
}

bool ftSnakeTransactor::activeArticle1(wnSimple* article, soModuleAccesser* acc, u32 resId, const wnSimpleData* data) {
    article->activate(acc->getStageObject().m_taskId, resId, data, true, false, Vec3f(0.0f, 0.0f, 0.0f),
        0xffff, 0xffff, 0, true, false, -1, 0, false, 2, 0, false);
    return true;
}

// Kirby's copy throws the grenade (article 0xb) in the throw status 0x12d with the throw speed of the motion, mirrored
// to the facing, and a glowing Kirby adds its glow attack bonus (work int 0x10000040) to it, as Snake's own shootItem
// does; in any other status the grenade is dropped in place. The speeds are Kirby's constants 0xfa2-0xfa7.
bool ftSnakeTransactor::shootArticle(soArticle* article, soModuleAccesser* acc) {
    if (article->getArticleId() != 0xb) {
        return false;
    }
    int status = g_ftKirbyCopyAbilityIdConverter.convCorrectToOrigId(0, acc->getStatusModule().getStatusKind(), acc, true);
    BaseItem* item = dynamic_cast<BaseItem*>(article);
    if (item == NULL) {
        return false;
    }
    if (status == 0x12d) {
        Vec3f speed(acc->getConstantFloatKirby(0xfa4), acc->getConstantFloatKirby(0xfa5), 0.0f);
        switch (g_ftKirbyCopyAbilityIdConverter.convCorrectToOrigId(3, acc->getMotionModule().getKind(), acc, true)) {
        case 0x1e4:
        case 0x1de:
            speed.m_x = acc->getConstantFloatKirby(0xfa2);
            speed.m_y = acc->getConstantFloatKirby(0xfa3);
            break;
        case 0x1e5:
        case 0x1df:
            speed.m_x = acc->getConstantFloatKirby(0xfa6);
            speed.m_y = acc->getConstantFloatKirby(0xfa7);
            break;
        }
        if (acc->getPostureModule().getLr() < 0.0f) {
            speed.m_x = -speed.m_x;
        }
        item->throwAttack(acc->getPostureModule().getLr(), &speed, 1.0f);
        if (static_cast<soGlowModule*>(acc->m_enumerationStart->m_glowModule)->isGlow() == true) {
            int bonus = acc->getWorkManageModule().getInt(0x10000040);
            int attack = item->getGlowAttack();
            attack += bonus;
            item->setGlowAttack(attack);
        }
    } else {
        Vec3f speed(0.0f, 0.0f, 0.0f);
        item->fall(&speed, acc->getPostureModule().getLr());
    }
    return true;
}

// BYTES: mt_vector.h declares Vec3f::length out of line; this unit expands the same body inline at its call.
inline float Vec3f::length() {
    float lengthSquared = m_z * m_z + (m_x * m_x + m_y * m_y);
    if (static_cast<float>(__fabs(lengthSquared)) <= 1.17549435e-38f) {
        return 0.0f;
    }
    return lengthSquared * rsqrtf(lengthSquared);
}

void ftSnakeTransactor::notifyArticleEventEject(int articleId, int event, soModuleAccesser* articleAcc, soModuleAccesser* acc) {
    if (event == 1) {
        if (acc->getStageObject().soGetSubKind() == 0x2e) {
            if (articleId != 0xd) {
                return;
            }
        }
        if (articleId != 0xb) {
            return;
        }
        Vec3f articlePos = articleAcc->getPostureModule().getPos();
        int status = g_ftKirbyCopyAbilityIdConverter.convCorrectToOrigId(0, acc->getStatusModule().getStatusKind(), acc, true);
        bool near;
        if (status != 0 && status != 0x12e) {
            near = false;
        } else {
            Vec3f pos = acc->getPostureModule().getPos();
            near = !((articlePos - pos).length() > acc->getConstantFloatKirby(0xfa8));
        }
        if (near == true) {
            int next = g_ftKirbyCopyAbilityIdConverter.convOrigToCorrectId(0, 0x12e, acc, false);
            acc->getStatusModule().changeStatusRequest(next, acc);
        }
    }
}
