#define FT_KIRBY_ARTICLE_POOLS
#include <StaticAssert.h>
#include <ft/ft_common_data_accesser.h>
#include <ft/ft_entry.h>
#include <ft/ft_resource_id_accesser_impl.h>
#include <ft/metaknight/ft_metaknight_transactor.h>
#include <so/so_module_accesser.h>
#include <wn/wn_weapon_builder.h>

#include <wn/wn_simple_info.h>

// The simple article (wn/wn_simple.h needs the builder chain): the members this unit uses.
class wnSimple : public Weapon {
public:
    void activate(s32 founderTaskId, s32 resourceId, const wnSimpleData* data, bool unk0, bool unk1,
                  const Vec3f& position, s32 unk2, s32 unk3, s32 unk4, bool unk5, bool unk6, s32 unk7, s32 unk8,
                  bool unk9, s32 unk10, s32 unk11, bool unk12);
};



ftMetaknightTransactor::ftMetaknightTransactor() { }
ftMetaknightTransactor::~ftMetaknightTransactor() { }

// Kirby's copy of Meta Knight draws the sword: simple article 0xd with entry 11 of Kirby's simple-article data.
bool ftMetaknightTransactor::activeArticle(soArticle* article, soModuleAccesser* acc) {
    int founderTaskId;
    wnSimple* sword;
    soResourceModule* resource;
    if (article->getArticleId() == 0xd) {
        sword = dynamic_cast<wnSimple*>(article);
        if (sword == NULL) {
            return false;
        }
        Vec3f zero(0.0f, 0.0f, 0.0f);
        resource = &acc->getResourceModule();
        founderTaskId = acc->getStageObject().m_taskId;
        sword->activate(founderTaskId,
            dynamic_cast<ftResourceIdAccesserImpl&>(*resource->getResourceIdAccesser()).getKirbyResId(Fighter_MetaKnight),
            &(*g_ftCommonDataAccesser.getData(Fighter_Kirby)->unk64)[11], false, false, zero,
            0xffff, 0xffff, 0, true, false, -1, 0, false, 2, 0, false);
        return true;
    }
    return false;
}
