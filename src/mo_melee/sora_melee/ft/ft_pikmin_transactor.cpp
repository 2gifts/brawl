#define MT_VEC3F_SCALE_XY_IN_PLACE // BYTES: activeArticle scales the offset with X/Y in place and Z into a fresh register.
#define MT_VEC3F_ADD_OPERAND_ORDER_REGS // BYTES: the paired-single add keeps its operands in declaration order.
#include <ft/pikmin/ft_pikmin_transactor.h>
#include <ft/ft_common_data_accesser.h>
#include <ft/ft_entry.h>
#include <ft/ft_manager.h>
#include <ft/ft_owner.h>
#include <so/so_module_accesser.h>
#include <so/so_value_accesser.h>
#include <ft/ft_resource_id_accesser_impl.h>
#include <wn/pikmin/wn_kirby_pikmin.h>
#include <so/so_array.h>
#include <mt/mt_prng.h>
#include <types.h>

ftPikminTransactor::ftPikminTransactor() { }
ftPikminTransactor::~ftPikminTransactor() { }

// Unless the owner wears the spycloak, the start glow follows the model, tinted by the costume.
void ftPikminTransactor::init(soModuleAccesser* acc) {
    if (g_ftManager->getOwner(acc->getWorkManageModule().getInt(0x10000000))->getSpycloak() == false) {
        acc->getEffectModule().reqFollow(static_cast<EfID>(0x11c0002), 0x11, &Vec3f(0.0f, 0.0f, 0.0f), &Vec3f(0.0f, 0.0f, 0.0f), 1.0f, true, 0x10,
                                         soValueAccesser::getValueInt(acc, 0x10000036, 0), -1);
    }
}

void ftPikminTransactor::exit(soModuleAccesser* acc) {
    acc->getEffectModule().killKind(0x11c0002 + soValueAccesser::getValueInt(acc, 0x10000036, 0), true, true);
}

// Kirby's copy of Olimar's Pikmin (article 0xd) is started a little ahead of Kirby, in the direction he faces.
bool ftPikminTransactor::activeArticle(soArticle* article, soModuleAccesser* acc) {
    int taskId;
    int variation;
    wnKirbyPikmin* pikmin;
    if (article->getArticleId() == 0xd) {
        PullOutParam* param = getPullOutParam(acc);
        float motRate = param->m_motRate;
        acc->getWorkManageModule().setFloat(motRate, 0x21000004);
        variation = getPikminVariation(acc);
        float offsetY = soValueAccesser::getConstantFloat(acc, 0x1093, 0);
        Vec3f offset;
        offset.m_x = soValueAccesser::getConstantFloat(acc, 0x1092, 0);
        offset.m_y = offsetY;
        offset.m_z = 0.0f;
        if (acc->getPostureModule().getLr() < 0.0f) {
            offset.m_x = -offset.m_x;
        }
        Vec3fScale(&offset, &offset, acc->getPostureModule().getScale()); // BYTES: the in-place paired-single scale, not Vec3f::operator*=
        pikmin = dynamic_cast<wnKirbyPikmin*>(article);
        if (pikmin == NULL) {
            return false;
        }
        Vec3f pos = acc->getPostureModule().getPos() + offset;
        soTeamModule& team = acc->getTeamModule();
        soResourceModule& resource = acc->getResourceModule();
        taskId = acc->getStageObject().m_taskId;
        pikmin->activate(variation, &pos, taskId,
            dynamic_cast<ftResourceIdAccesserImpl&>(*resource.getResourceIdAccesser()).getKirbyResId(Fighter_Pikmin),
            team.getTeam()->getNo(), acc->getPostureModule().getLr(), motRate);
        return true;
    }
    return false;
}

// Kirby's copy of Olimar's Pikmin (article 0xd) is thrown a little ahead of Kirby, in the direction he faces.
bool ftPikminTransactor::shootArticle(soArticle* article, soModuleAccesser* acc) {
    if (article->getArticleId() == 0xd) {
        wnKirbyPikmin* pikmin = dynamic_cast<wnKirbyPikmin*>(article);
        if (pikmin == NULL) {
            return false;
        }
        float offsetY = soValueAccesser::getConstantFloat(acc, 0x1095, 0);
        Vec3f offset;
        offset.m_x = soValueAccesser::getConstantFloat(acc, 0x1094, 0);
        offset.m_y = offsetY;
        offset.m_z = 0.0f;
        if (acc->getPostureModule().getLr() < 0.0f) {
            offset.m_x = -offset.m_x;
        }
        Vec3f pos = acc->getPostureModule().getPos() + offset;
        pikmin->shoot(&pos, acc->getPostureModule().getLr());
    }
    return false;
}

float ftPikminTransactor::getPullOutMotRate(soModuleAccesser* acc) {
    return getPullOutParam(acc)->m_motRate;
}

// HYPOTHESIS: an inline helper of the original (its early return is the branch out of the loop).
static inline int pickIndex(soArray<float>& weights, float pick) {
    float sum = 0.0f;
    for (int i = 0; i < weights.size(); i++) {
        sum += weights.at(i);
        if (pick <= sum) {
            return i;
        }
    }
    return randi(5);
}

// Picks the colour of the next Pikmin from the weights of the pull-out row: the colour pulled last (work int
// 0x10000040) is left out and the one before it (0x10000041) counts half; with no weight left the last colour
// repeats. The two last colours move down a slot.
int ftPikminTransactor::getPikminVariation(soModuleAccesser* acc) {
    PullOutParam* param = getPullOutParam(acc);
    soArrayVector<float, 5> weights;
    float total = 0.0f;
    for (int i = 0; i < 5; i++) {
        if (i == acc->getWorkManageModule().getInt(0x10000040)) {
            weights.push(0.0f);
        } else if (i == acc->getWorkManageModule().getInt(0x10000041)) {
            weights.push(param->m_weights[i] / 2.0f);
            total += param->m_weights[i] / 2.0f;
        } else {
            weights.push(param->m_weights[i]);
            total += param->m_weights[i];
        }
    }
    int variation;
    if (total <= 0.0f) {
        variation = acc->getWorkManageModule().getInt(0x10000040);
    } else if (total <= 0.0f) {
        variation = -1;
    } else {
        float pick = total * randf();
        if (0.0f == pick) {
            pick += 0.0000001f;
        }
        variation = pickIndex(weights, pick);
    }
    acc->getWorkManageModule().setInt(acc->getWorkManageModule().getInt(0x10000040), 0x10000041);
    acc->getWorkManageModule().setInt(variation, 0x10000040);
    return variation;
}

// The row of the floor Olimar stands on; Kirby's copy has its own table.
ftPikminTransactor::PullOutParam* ftPikminTransactor::getPullOutParam(soModuleAccesser* acc) {
    PullOutParam* table = NULL;
    int count = 0;
    if (acc->getStageObject().soGetSubKind() == Fighter_Pikmin) {
        u8* data = reinterpret_cast<u8*>(g_ftCommonDataAccesser.getData(Fighter_Pikmin));
        table = *reinterpret_cast<PullOutParam**>(data + 0x7c);
        count = *reinterpret_cast<int*>(data + 0x80);
    } else if (acc->getStageObject().soGetSubKind() == Fighter_Kirby) {
        u8* data = reinterpret_cast<u8*>(g_ftCommonDataAccesser.getData(Fighter_Kirby));
        table = *reinterpret_cast<PullOutParam**>(data + 0x174);
        count = *reinterpret_cast<int*>(data + 0x178);
    }
    int materialType = 0;
    if (acc->getGroundModule().isTouch(static_cast<grCollStatus::TouchMask>(8), 0) == true) {
        materialType = acc->getGroundModule().getTouchMaterialType(static_cast<grCollStatus::TouchMask>(8), 0);
    }
    return getPullOutParam(materialType, table, count);
}

ftPikminTransactor::PullOutParam* ftPikminTransactor::getPullOutParam(int materialType, PullOutParam* table, int count) {
    PullOutParam* defaultParam = NULL;
    // BYTES: the default row is addressed through a second name for the table (its own cursor in the loop).
    PullOutParam* rows = table;
    for (int i = 0; i < count; i++) {
        if (table[i].m_materialType == materialType) {
            return &table[i];
        }
        if (table[i].m_materialType == 0) {
            defaultParam = &rows[i];
        }
    }
    if (defaultParam == NULL) {
        return table;
    }
    return defaultParam;
}
