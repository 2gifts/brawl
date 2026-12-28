#define SC_MELEE_FULL
#define IT_GEN_SHEET_KIND_INLINE_CTOR
#define IT_GEN_ARCHIVE_UNIT
#include <it/it_gen_archive.h>
#include <it/it_manager.h>
#include <so/so_archive_db.h>
#include <st/stage.h>
#include <ut/ut_archive_manager.h>

// The same archive registration and release calls as itArchive.
extern "C" u32 fn_800455E0(utArchiveManager* manager, gfArchive* archive);
extern "C" void fn_80045E64(utArchiveManager* manager, u32 resourceId);

static itGenSheetKind s_sheet0(Stages::srStageKind(0xFF), 0);
static itGenSheetKind s_sheet1(Stages::srStageKind(0xFF), 1);
static const char s_genParamSet[] = "genParamSet";

itGenArchive::itGenArchive(itGenSheetKind sheet, const char* path, int type)
    : m_itArchiveType(static_cast<itArchive::Type>(type)), m_sheetKind(sheet), m_archiveId(0xFFFF),
      m_16(0), m_17(0), m_itemArchivesChecked(0) {
    if (sheet.m_stageKind == 0xFF) {
        itItemStartupArchive startup = itManager::getInstance()->getStartupArchive();
        if (s_sheet0.m_levelId == static_cast<u32>(sheet.m_levelId)) {
            if (startup.m_archives[3] != NULL) {
                m_archiveId = fn_800455E0(soArchiveDb::getManager(2), startup.m_archives[3]);
            }
        } else if (s_sheet1.m_levelId == static_cast<u32>(sheet.m_levelId) && startup.m_archives[4] != NULL) {
            m_archiveId = fn_800455E0(soArchiveDb::getManager(2), startup.m_archives[4]);
        }
    } else {
        bool useStage = !itManager::getInstance()->m_0x149D;
        m_itArchiveType = itArchive::Stage;
        if (g_Stage != NULL && useStage) {
            gfArchive* archive = NULL;
            g_Stage->getItemGenPac(&archive, sheet);
            if (archive != NULL) {
                m_archiveId = fn_800455E0(soArchiveDb::getManager(2), archive);
            }
        }
    }
    if (static_cast<u32>(m_archiveId) == 0xFFFF) {
        m_archiveId = soArchiveDb::getManager(2)->reqLoad(path, Heaps::ItemResource, 0, 0, 0, 0xFF, &lbl_805A00C0, true);
    }
}

itGenArchive::~itGenArchive() {
    fn_80045E64(soArchiveDb::getManager(2), m_archiveId);
}

bool itGenArchive::isComp() {
    u32 archiveId = m_archiveId;

    if (archiveId == 0xFFFF) {
        return false;
    }
    return soArchiveDb::getManager(2)->getLoadResult(archiveId, nullptr) != 0;
}

bool itGenArchive::isFailed() {
    u32 archiveId = m_archiveId;
    if (archiveId == 0xFFFF) {
        return true;
    }
    return soArchiveDb::getManager(2)->getLoadResult(archiveId, nullptr) == 2;
}

bool itGenArchive::isRemovable() {
    u32 archiveId = m_archiveId;

    if (archiveId == 0xFFFF) {
        return true;
    }
    return soArchiveDb::getManager(2)->getLoadResult(archiveId, nullptr) != 0;
}

// HYPOTHESIS: the "genParamSet" table of the archive: one list of parameter records for each of the five levels.
struct itGenParamSet {
    struct Level {
        itGenParam* m_params;
        u32 m_count;
    } m_levels[5];
};

itGenParam* itGenArchive::getGenParam(int id, int level) const {
    u32 archiveId = m_archiveId;
    if (archiveId == 0xFFFF) {
        return NULL;
    }
    itGenParamSet* set = static_cast<itGenParamSet*>(soArchiveDb::getManager(2)->getPublicAddress(archiveId, s_genParamSet, 0, 0, -1));
    if (set == NULL) {
        return NULL;
    }
    if (level < 0 || level >= 5) {
        return NULL;
    }
    itGenParamSet::Level& entry = set->m_levels[level];
    for (u32 i = 0; i < entry.m_count; i++) {
        itGenParam* param = &entry.m_params[i];
        if ((u32)param->m_id == (u32)id) {
            return param;
        }
    }
    return NULL;
}

itGenParam* itGenArchive::getGenParamFromIndex(u32 index, u32 level) const {
    u32 archiveId = m_archiveId;
    if (archiveId == 0xFFFF) {
        return NULL;
    }
    itGenParamSet* set = static_cast<itGenParamSet*>(soArchiveDb::getManager(2)->getPublicAddress(archiveId, s_genParamSet, 0, 0, -1));
    if (set == NULL) {
        return NULL;
    }
    if ((int)level < 0 || (int)level >= 5) {
        return NULL;
    }
    itGenParamSet::Level& entry = set->m_levels[level];
    if (index >= entry.m_count) {
        return NULL;
    }
    return &entry.m_params[index];
}

u32 itGenArchive::getGenParamNum(u32 level) const {
    u32 archiveId = m_archiveId;
    if (archiveId == 0xFFFF) {
        return 0;
    }
    itGenParamSet* set = static_cast<itGenParamSet*>(soArchiveDb::getManager(2)->getPublicAddress(archiveId, s_genParamSet, 0, 0, -1));
    if (set == NULL) {
        return 0;
    }
    if ((int)level < 0 || (int)level >= 5) {
        return 0;
    }
    itGenParamSet::Level& entry = set->m_levels[level];
    return entry.m_count;
}
