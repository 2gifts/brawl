#define SO_EFFECT_CONTINUAL_CTOR
#define SO_EFFECT_TIME_CTOR
#define SO_OTHER_ANIM_CTOR
#define SO_EVENT_OBSERVER_DTOR_INLINE
#define WN_EVENT_UNIT_DTOR_EXTERN
#define FT_MODULE_BUILDER
#define FT_KIRBY_ARTICLE_POOLS
#include <ft/ft_event_unit_instance.h>
#include <ft/ft_fighter_builder.h>
#include <wn/wn_simple.h>
#include <ft/ft_manager.h>
#include <ft/ft_owner.h>
#include <ft/ft_resource_id_accesser_impl.h>
#include <ft/ft_common_data_accesser.h>
#include <so/so_value_accesser.h>
#include <so/work/so_work_manage_module_impl.h>
#include <ft/fighter.h>
#include <so/ground/so_ground_module_impl.h>
#include <so/motion/so_motion_module_impl.h>
#include <so/situation/so_situation_module_impl.h>
#include <so/so_module_accesser.h>
#include <so/status/so_status_module_impl.h>
#include <ft/ft_info.h>
#include <so/article/so_generate_article_manage_module.h>
#include <types.h>
#include <wn/weapon.h>

extern ftInfo g_ftInfo;
// MATCH-ONLY: default entry data at the start of the original literal pool.
#pragma push
#pragma section data_type ".rodata" ".rodata"
// HYPOTHESIS: a default wnSimpleData with two motions, otherwise zero.
static wnSimpleData lbl_27_rodata_2588 = {{
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 2
}};
#pragma pop

// MATCH-ONLY: this unit emits the simple article destructor with the table destructor inlined.
template <>
inline soArrayContractibleTable<const acAnimCmdConv*>::~soArrayContractibleTable() { }
template <>
inline soArrayVector<acCmdInterpreterStackData, 8>::~soArrayVector() { }
template <>
inline soArrayVector<u32, 1>::~soArrayVector() { }
template <>
inline soArrayVector<soEffectTime, 1>::~soArrayVector() { }
template <>
inline soArrayVector<soEffectContinual, 1>::~soArrayVector() { }
template <>
inline soArrayVector<soInstanceUnitFullProperty<soAnimCmdControlUnit>, 6>::~soArrayVector() { }
template <>
inline soArrayVector<soLinkConnection, 5>::~soArrayVector() { }
template <>
inline soArrayVector<soOtherAnim, 1>::~soArrayVector() { }
template <>
inline soArrayVector<soInstanceUnitFullProperty<soTransitionTerm>, 4>::~soArrayVector() { }
template <>
inline soArrayVector<soTransitionTermGroup, 1>::~soArrayVector() { }
template <>
inline soArrayVector<soModelNodeSetUp, 5>::~soArrayVector() { }
template <>
inline soArrayContractibleTable<const soMotionData>::~soArrayContractibleTable() { }
template <>
inline soArrayContractibleTable<const soStatusData>::~soArrayContractibleTable() { }
inline soTransitionInfo::~soTransitionInfo() { }
inline soGeneralWorkAbstract::~soGeneralWorkAbstract() { }
inline soResourceIdAccesser::~soResourceIdAccesser() { }
inline wnSimple::~wnSimple() { }

class ftStatusUniqProcessEntry : public soStatusUniqProcess {
public:
    virtual ~ftStatusUniqProcessEntry() { }
    virtual void initStatus(soModuleAccesser* moduleAccesser);
    virtual void execFixPos(soModuleAccesser* moduleAccesser);
    virtual void exitStatus(soModuleAccesser* moduleAccesser, int nextStatusKind);
};

ftStatusUniqProcessEntry g_ftStatusUniqProcessEntry;

void ftStatusUniqProcessEntry::initStatus(soModuleAccesser* acc) {
    int kind = acc->getStageObject().soGetSubKind();
    int articleId = g_ftInfo.getEntryArticleID(kind);
    if (articleId != -1) {
        u32 resId = dynamic_cast<ftResourceIdAccesserImpl&>(*acc->getResourceModule().getResourceIdAccesser()).getEntryResId();
        if (resId != 0xffff) {
            wnSimpleKindInfo kindInfo(kind);
            wnSimpleConstructionInfo info(kindInfo, &acc->getHeapModule());
            // HYPOTHESIS: resource slots for the model and texture, selected by fighter kind.
            u32 resId1 = 0xffff;
            u32 resId2 = 0xffff;
            int index = -1;
            ftData* data = g_ftCommonDataAccesser.getData(static_cast<ftKind>(kind));
            bool flag1 = true;
            bool flag2 = false;
            bool flag3 = true;
            bool flag4 = false;
            switch (kind) {
            case 0x15:
                resId1 = resId2 = acc->getResourceModule().getResourceIdAccesser()->getEtcResId();
                break;
            case 0x2e:
                resId1 = resId2 = acc->getResourceModule().getResourceIdAccesser()->getEtcResId();
                flag1 = false;
                flag2 = true;
                flag3 = false;
                break;
            case 6:
            case 9:
            case 0x13:
                resId2 = acc->getResourceModule().getResourceIdAccesser()->getEtcResId();
                break;
            case 0x16:
                resId2 = acc->getResourceModule().getResourceIdAccesser()->getMdlResId();
                resId1 = acc->getResourceModule().getResourceIdAccesser()->getTexResId();
                index = 0;
                if (g_ftManager->getOwner(acc->getWorkManageModule().getInt(0x10000000))->getSpycloak() == 1) {
                    flag2 = true;
                    flag3 = false;
                }
                flag4 = true;
                break;
            case 0xc:
                resId2 = acc->getResourceModule().getResourceIdAccesser()->getEtcResId();
                resId1 = acc->getResourceModule().getResourceIdAccesser()->getTexResId();
                break;
            }
            soGenerateArticleManageModule& articles = acc->getGenerateArticleManageModule();
            wnSimple* article;
            if (data->unk68 == NULL) {
                article = new (Heaps::FighterTechqniq) wnSimple(articleId, info, &lbl_27_rodata_2588, false);
                if (!article->isNull()) {
                    article->activate(acc->getStageObject().getTaskId(), resId, &lbl_27_rodata_2588, flag3, true,
                                      acc->getPostureModule().getPos(), resId1, resId2, 0, flag1, flag2, index, 0, false, 2, 0, flag4);
                }
            } else {
                article = new (Heaps::FighterTechqniq) wnSimple(articleId, info, data->unk68, false);
                if (!article->isNull()) {
                    article->activate(acc->getStageObject().getTaskId(), resId, data->unk68, flag3, true,
                                      acc->getPostureModule().getPos(), resId1, resId2, 0, flag1, flag2, index, 0, false, 2, 0, flag4);
                }
            }
            articles.entry(&static_cast<soArticle&>(*article));
            if (-1.0f == acc->getPostureModule().getLr()) {
                articles.changeMotion(articleId, 0, true);
            } else {
                articles.changeMotion(articleId, 1, true);
            }
        }
    }
    acc->getGroundModule().setShapeKind(soGroundShapeImpl::Shape_Rhombus, 0);
    acc->getGroundModule().setShapeFlag(soGroundShapeImpl::Shape_Rhombus_Modify_Flag_Fix, true, 0);
    acc->getGroundModule().modifyRhombus(soValueAccesser::getConstantFloat(acc, 0xbe4), 0.0f, 4.0f, 0);
    acc->getGroundModule().setEventToGroundStatus(false, 0);
    acc->getWorkManageModule().onFlag(0x12000038);
}

void ftStatusUniqProcessEntry::execFixPos(soModuleAccesser* moduleAccesser) {
    if (moduleAccesser->getMotionModule().isEnd() == true) {
        moduleAccesser->getGroundModule().setShapeKind(soGroundShapeImpl::Shape_Rhombus_Modify, 0);
        if (moduleAccesser->getGroundModule().attachGround(0) == true) {
            moduleAccesser->getSituationModule().setKind(Situation_Ground, false);
            moduleAccesser->getStatusModule().changeStatusRequest(Fighter::Status::Wait, moduleAccesser);
        } else {
            moduleAccesser->getSituationModule().setKind(Situation_Air, false);
            moduleAccesser->getStatusModule().changeStatusRequest(Fighter::Status::Fall, moduleAccesser);
        }
    }
}

void ftStatusUniqProcessEntry::exitStatus(soModuleAccesser* moduleAccesser, int nextStatusKind) {
    int articleId = g_ftInfo.getEntryArticleID(moduleAccesser->m_stageObject->soGetSubKind());
    if (articleId != -1) {
        soGenerateArticleManageModule* articles = &moduleAccesser->getGenerateArticleManageModule();
        if (articles->isExist(articleId) == true) {
            wnSimple* article = dynamic_cast<wnSimple*>(articles->getArticle(articleId));
            articles->removeExist(articleId, 0);
            article->deactivate(false);
            delete article;
        }
    }
}
