#include <mt/mt_matrix.h>
#include <nw4r/g3d/g3d_scnmdlsmpl.h>
#include <ec/ec_trace_mgr.h>
#include <ec/ec_mgr.h>
#include <gf/gf_copyefb.h>
#include <gm/gm_global.h>
#include <gf/gf_heap_manager.h>
#include <revolution/MTX/mtx.h>
#include <sr/sr_common.h>
#include <types.h>
#include <string.h>
#include <nw4r/g3d/g3d_scngroup.h>
#include <gf/gf_3d_scene.h>
#include <nw4r/g3d/g3d_obj.h>
#include <gf/gf_application.h>

// Shared transform for the effect model callback.
Mtx lbl_80497810 __attribute__((aligned(8))) = { 0 };
static const void** s_effectNameLists[0x138] __attribute__((aligned(8))) = { 0 };
#include "ec/ec_mgr_tables.inc"

ecMgr* g_ecMgr = 0;
static int s_preSetChrIndex;
static int s_preSetVisIndex;
static int s_preSetPatIndex;
static int s_preSetSrtIndex;
static int s_preSetClrIndex;
static int s_preSetShpIndex;
ecEffectWork* lbl_805A0164 = 0;

// Number of names per resource ID, starting after the initial None entry.
static const u8 s_effectCounts[] = {
    135, 11, 6, 15, 12, 7, 14, 13, 13, 5, 10, 13, 14, 7, 20, 0,
    8, 0, 4, 0, 12, 11, 22, 28, 19, 15, 20, 15, 8, 6, 10, 12,
    15, 15, 18, 9, 25, 0, 3, 0, 0, 0, 9, 0, 0, 9, 0, 18,
    15, 0, 0, 3, 1, 8, 4, 0, 0, 3, 6, 0, 4, 0, 0, 3,
    0, 0, 0, 0, 5, 1, 8, 1, 7, 0, 14, 4, 3, 2, 4, 4,
    0, 4, 0, 12, 2, 0, 1, 0, 0, 0, 0, 0, 4, 3, 4, 7,
    0, 4, 0, 2, 6, 1, 0, 50, 51, 50, 50, 51, 50, 50, 50, 50,
    50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 40, 41, 0,
    42, 0, 0, 40, 0, 0, 93, 0, 0, 0, 20, 26, 0, 20, 20, 40,
    61, 41, 0, 40, 41, 21, 40, 20, 22, 21, 51, 0, 0, 0, 40, 0,
    20, 20, 47, 0, 20, 43, 20, 0, 0, 20, 42, 0, 20, 42, 20, 0,
    22, 41, 91, 0, 0, 0, 0, 20, 0, 120, 100, 0, 100, 100, 251, 250,
    250, 100, 100, 100, 250, 0, 0, 20, 40, 23, 20, 21, 44, 40, 41, 40,
    21, 0, 43, 43, 40, 20, 40, 20, 43, 20, 20, 0, 46, 45, 21, 44,
    3, 30, 4, 4, 7, 4, 100, 100, 30, 1, 4, 1, 1, 30, 100, 100,
    30, 100, 30, 100, 2, 1, 4, 3, 1, 4, 30, 0, 3, 7, 0, 1,
    13, 4, 3, 152, 80, 3, 3, 2, 4, 2, 2, 3, 3, 3, 3, 2,
    2, 3, 0, 4, 2, 0, 2, 3, 4, 1, 5, 6, 8, 3, 4, 2,
    6, 4, 1, 4, 3, 4, 1, 1, 2, 0, 4, 5, 0, 0, 0, 0,
    0, 10, 2, 4, 26, 24, 1,
};

// names of the effect resources, by resource ID
static const char* s_effectResourceNames[] = {
    "SYSTEM", "F_MARIO", "F_DONKEY", "F_LINK", "F_SAMUS", "F_YOSHI", "F_KIRBY", "F_FOX", "F_PIKACHU", "F_LUIGI",
    "F_CAPTAIN", "F_NESS", "F_KOOPA", "F_PEACH", "F_ZELDA", "F_SHEIK", "F_POPO", "F_NANA", "F_MARTH", "F_GAMEWATCH",
    "F_FALCO", "F_GANON", "F_WARIO", "F_METAKNIGHT", "F_PIT", "F_SZEROSUIT", "F_PIKMIN", "F_LUCAS", "F_DIDDY",
    "F_POKETRAINER", "F_POKELIZARDON", "F_POKEZENIGAME", "F_POKEFUSHIGISOU", "F_DEDEDE", "F_LUCARIO", "F_IKE",
    "F_ROBOT", "F_PRA_MAI", "F_PURIN", "F_MEWTWO", "F_ROY", "F_DR_MARIO", "F_TOONLINK", "F_TOON_ZELDA",
    "F_TOON_SHEIK", "F_WOLF", "F_DIXIE", "F_SNAKE", "F_SONIC", "F_GKOOPA", "STG_BATTLE_FIELD", "STG_FINAL",
    "STG_DOLPIC", "STG_MANSION", "STG_MARIOPAST", "STG_KART", "STG_DONKEY", "STG_JUNGLE", "STG_PIRATES", "",
    "STG_NORFAIR", "STG_ORPHEON", "STG_CRAYON", "STG_HALBERD", "", "", "", "", "STG_STARFOX", "STG_STADIUM",
    "STG_TENGAN", "STG_FZERO", "STG_ICE", "STG_GW", "STG_EMBLEM", "STG_EMBLEM_00", "STG_EMBLEM_01", "STG_MADEIN",
    "STG_EARTH", "STG_PALUTENA", "STG_FAMICOM", "STG_NEWPORK", "STG_VILLAGE", "STG_METALGEAR", "STG_GREENHILL",
    "STG_PICTCHAT", "STG_PLANKTON", "", "", "", "STG_DXSHRINE", "STG_DXYORSTER", "STG_DXGARDEN", "STG_DXONETT",
    "STG_DXGREENS", "STG_DXPSTADIUM", "STG_DXRCRUISE", "STG_DXCORNERIA", "STG_DXBIGBLUE", "STG_DXZEBES", "STG_OLDIN",
    "STG_HOMERUN", "STG_STAGEEDIT", "AdvCloud", "AdvJungle", "AdvRiver", "AdvGrass", "AdvZoo", "AdvFortress",
    "AdvLakeside", "AdvCave", "AdvRuinfront", "AdvRuin", "AdvWild", "AdvCliff", "AdvHalberdOut", "AdvHalberdIn",
    "AdvAncientOut", "AdvFactory", "AdvDimension", "AdvStadium", "AdvHalberdSide", "AdvStore", "AdvFlyingPlate",
    "AdvEscape", "E_kuribo", "E_patapata", "E_hammerbros", "E_killer", "E_met", "E_karon", "E_dekakuribo", "E_blowm",
    "E_ploum", "E_gal", "E_galthunder", "E_galfire", "E_galice", "E_melorin", "E_popperam", "E_whauel", "E_bitan",
    "E_mechcannon", "E_mizuo", "E_roada", "E_bombhead", "E_blossa", "E_gyraan", "E_bucyulus", "E_tautau", "E_bubot",
    "E_flows", "E_aroaros", "E_botron", "E_jyakeel", "E_dyeburn", "E_torista", "E_wiiems", "E_ghamgha", "E_kyan",
    "E_pacci", "E_faulong", "E_deathpod", "E_byushi", "E_spar", "E_kokkon", "E_jdus", "E_arrians", "E_mite",
    "E_shelly", "E_ngagog", "E_gunnatter", "E_cymal", "E_teckin", "E_cataguard", "E_siralamos", "E_boobas", "E_arman",
    "E_prim", "E_waddledee", "E_waddledoo", "E_bladeknight", "E_brontoburt", "E_robo", "E_bonkers", "E_bosspackun",
    "E_rayquaza", "E_porkystatue", "E_porky", "E_galleom", "E_ridley", "E_duon", "E_metaridley", "E_taboo",
    "E_masterhand", "E_crazyhand", "E_falconflyer", "AST_jugem", "AST_goroh", "AST_joe", "AST_waluigi",
    "AST_resetsan", "AST_nintendogs", "AST_cyborg", "AST_shadow", "AST_excitebike", "AST_devil", "AST_hmbros",
    "AST_metroid", "AST_ast_ridley", "AST_wright", "AST_stafy", "AST_tingle", "AST_katana", "AST_lin",
    "AST_customrobo", "AST_littlemac", "AST_tank", "AST_jeff", "AST_heririn", "AST_barbara", "AST_robin", "AST_saki",
    "AST_kururi", "FinMario", "FinDonkey", "FinLink", "FinToonLink", "FinSamus", "FinYoshi", "FinKirby", "FinFox",
    "FinPikachu", "FinLuigi", "FinCaptain", "FinNess", "FinKoopa", "FinPeach", "FinZelda", "FinIceclimber",
    "FinMarth", "FinGamewatch", "FinGanon", "FinWario", "FinMetaknight", "FinPit", "FinSZerosuit", "FinPikmin",
    "FinLucas", "FinDiddy", "FinPokeTrainer", "FinDedede", "FinLucario", "FinIke", "FinRobot", "FinPurin", "FinWolf",
    "FinSnake", "FinSonic", "SYS_ADV", "SYS_POKEMON", "KbMario", "KbDonkey", "KbLink", "KbSamus", "KbYoshi", "KbFox",
    "KbPikachu", "KbLuigi", "KbCaptain", "KbNess", "KbKoopa", "KbPeach", "KbZelda", "KbSheik", "KbPopo", "KbMarth",
    "KbGamewatch", "KbFalco", "KbGanon", "KbWario", "KbMetaknight", "KbPit", "KbSzerosuit", "KbPikmin", "KbLucas",
    "KbDiddy", "KbPokelizardon", "KbPokezenigame", "KbPokefushigisou", "KbDedede", "KbLucario", "KbIke", "KbRobot",
    "KbPurin", "KbToonlink", "KbWolf", "KbSnake", "KbSonic", "STG_TARGET", "WARIOMAN", "ZAKOBOY", "ZAKOGIRL",
    "ZAKOCHILD", "ZAKOBALL", "coinshooter", "cleargetter", "chararoll", "MU_SEAL", "MU_SLDISPLAY", "MU_NOTICE",
};

// fighter part of an "ef_<name>" resource name: IDs 1-0x31, then 0x12C-0x130
static const char* s_fighterNames[] = {
    "mario", "donkey", "link", "samus", "yoshi", "kirby", "fox", "pikachu", "luigi", "captain", "ness", "koopa",
    "peach", "zelda", "sheik", "popo", "nana", "marth", "gamewatch", "falco", "ganon", "wario", "metaknight", "pit",
    "szerosuit", "pikmin", "lucas", "diddy", "poketrainer", "pokelizardon", "pokezenigame", "pokefushigisou",
    "dedede", "lucario", "ike", "robot", "pra_mai", "purin", "mewtwo", "roy", "dr_mario", "toonlink", "toon_zelda",
    "toon_sheik", "wolf", "dixie", "snake", "sonic", "gkoopa", "warioman", "zakoboy", "zakogirl", "zakochild",
    "zakoball",
};

// stage part of "ef_Stg<name>": IDs 0x32-0x67
static const char* s_stageNames[] = {
    "BattleField", "Final", "Dolpic", "Mansion", "MarioPast", "Kart", "Donkey", "Jungle", "Pirates", "", "Norfair",
    "Orpheon", "Crayon", "Halberd", "", "", "", "", "Starfox", "Stadium", "Tengan", "Fzero", "Ice", "Gw", "Emblem",
    "Emblem00", "Emblem01", "Madein", "Earth", "Palutena", "Famicom", "Newpork", "Village", "Metalgear", "Greenhill",
    "Pictchat", "Plankton", "", "", "", "DxShrine", "DxYorster", "DxGarden", "DxOnett", "DxGreens", "DxPStadium",
    "DxRCruise", "DxCorneria", "DxBigBlue", "DxZebes", "Oldin", "Homerun", "Stageedit", "Target",
};

// Subspace stage part of "ef_Adv<name>": IDs 0x67-0x7C
static const char* s_advStageNames[] = {
    "Cloud", "Jungle", "River", "Grass", "Zoo", "Fortress", "Lakeside", "Cave", "Ruinfront", "Ruin", "Wild", "Cliff",
    "HalberdOut", "HalberdIn", "AncientOut", "Factory", "Dimension", "Stadium", "HalberdSide", "Store", "FlyingPlate",
    "Escape",
};

// Subspace enemy part of "ef_<name>": IDs 0x7D-0xC4
static const char* s_enemyNames[] = {
    "kuribo", "patapata", "hammerbros", "killer", "met", "karon", "dekakuribo", "blowm", "ploum", "gal", "galthunder",
    "galfire", "galice", "melorin", "popperam", "whauel", "bitan", "mechcannon", "mizuo", "roada", "bombhead",
    "blossa", "gyraan", "bucyulus", "tautau", "bubot", "flows", "aroaros", "botron", "jyakeel", "dyeburn", "torista",
    "wiiems", "ghamgha", "kyan", "pacci", "faulong", "deathpod", "byushi", "spar", "kokkon", "jdus", "arrians",
    "mite", "shelly", "ngagog", "gunnatter", "cymal", "teckin", "cataguard", "siralamos", "boobas", "arman", "prim",
    "waddledee", "waddledoo", "bladeknight", "brontoburt", "robo", "bonkers", "bosspackun", "rayquaza", "porkystatue",
    "porky", "galleom", "ridley", "duon", "metaridley", "taboo", "masterhand", "crazyhand", "falconflyer",
};

// assist trophy part of "ef_<name>": IDs 0xC5-0xDF
static const char* s_assistNames[] = {
    "jugem", "goroh", "joe", "waluigi", "resetsan", "nintendogs", "cyborg", "shadow", "excitebike", "devil", "hmbros",
    "metroid", "ast_ridley", "wright", "stafy", "tingle", "katana", "lin", "customrobo", "littlemac", "tank", "jeff",
    "heririn", "barbara", "robin", "saki", "kururi",
};

// Weapon trace names in trace ID order.
const char* g_ecTraceNames[] = {
    "None", "LINK_SWORD", "LINK_ARROW", "PIT_SWORD", "IKE_SWORD", "DEDEDE_HAMMER", "CMN_HAMMER", "CMN_SWORD",
    "CMN_BEAMSWORD", "MARTH_SWORD", "PIT_ARROW", "LUCARIO_SHINSOKU", "ROBOT_BEAM_S", "ROBOT_BEAM_L", "CYBORG_ZANZOU01",
    "CYBORG_ZANZOU02", "CYBORG_ZANZOU03", "CYBORG_ZANZOU04", "SAKI_ZANZOU01", "SAKI_ZANZOU02", "SAKI_ZANZOU03",
    "LIN_ZANZOU01", "ARMAN_ZANZOU01", "KOKKON_ZANZOU01", "PRIM_ZANZOU01", "MARTH_CMB_H", "MARTH_CMB_M", "MARTH_CMB_L",
    "MARTH_S_BREAK", "LIN_ZANZOU02", "LIN_ZANZOU03", "LIN_ZANZOU04", "ARMAN_ZANZOU02", "KOKKON_ZANZOU02",
    "KOKKON_ZANZOU03", "PRIM_ZANZOU02", "GYRAAN_ZANZOU01", "GYRAAN_ZANZOU02", "FINDONKEY_ZANZOU01",
    "FINDONKEY_ZANZOU02", "FINDONKEY_ZANZOU03", "FINMARTH_ZANZOU01", "FINMARTH_ZANZOU02", "FINMARTH_ZANZOU03",
    "CRAZYHAND_ZANZOU01", "CRAZYHAND_ZANZOU02", "CRAZYHAND_ZANZOU03", "MASTERHAND_ZANZOU01", "MASTERHAND_ZANZOU02",
    "MASTERHAND_ZANZOU03", "GALLEOM_ZANZOU01", "GALLEOM_ZANZOU02", "GALLEOM_ZANZOU03", "PORKY_ZANZOU01",
    "PORKY_ZANZOU02", "PORKY_ZANZOU03", "RAYQUAZA_ZANZOU01", "RAYQUAZA_ZANZOU02", "RAYQUAZA_ZANZOU03", "TABOO_ZANZOU01",
    "TABOO_ZANZOU02", "TABOO_ZANZOU03", "CATAGUARD_ZANZOU01", "CATAGUARD_ZANZOU02", "CATAGUARD_ZANZOU03",
    "CYMAL_ZANZOU01", "CYMAL_ZANZOU02", "CYMAL_ZANZOU03", "JDUS_ZANZOU01", "JDUS_ZANZOU02", "JDUS_ZANZOU03",
    "PACCI_ZANZOU01", "PACCI_ZANZOU02", "PACCI_ZANZOU03", "SIRALAMOS_ZANZOU01", "SIRALAMOS_ZANZOU02",
    "SIRALAMOS_ZANZOU03", "goroh_ZANZOU01", "goroh_ZANZOU02", "goroh_ZANZOU03", "Bosspackun_ZANZOU01",
    "Bosspackun_ZANZOU02", "Bosspackun_ZANZOU03", "Bosspackun_ZANZOU04", "Bosspackun_ZANZOU05", "Bosspackun_ZANZOU06",
    "Bosspackun_ZANZOU07", "Bosspackun_ZANZOU08", "Bosspackun_ZANZOU09", "Bosspackun_ZANZOU10", "Duon_ZANZOU01",
    "Duon_ZANZOU02", "Duon_ZANZOU03", "Duon_ZANZOU04", "Duon_ZANZOU05", "Duon_ZANZOU06", "Duon_ZANZOU07",
    "Duon_ZANZOU08", "Duon_ZANZOU09", "Duon_ZANZOU10", "Ridley_ZANZOU01", "Ridley_ZANZOU02", "Ridley_ZANZOU03",
    "Ridley_ZANZOU04", "Ridley_ZANZOU05", "Ridley_ZANZOU06", "Ridley_ZANZOU07", "Ridley_ZANZOU08", "Ridley_ZANZOU09",
    "Ridley_ZANZOU10", "Metaridley_ZANZOU01", "Metaridley_ZANZOU02", "Metaridley_ZANZOU03", "Metaridley_ZANZOU04",
    "Metaridley_ZANZOU05", "Metaridley_ZANZOU06", "Metaridley_ZANZOU07", "Metaridley_ZANZOU08", "Metaridley_ZANZOU09",
    "Metaridley_ZANZOU10", "PRIM_ZANZOU03", "PRIM_ZANZOU04", "PRIM_ZANZOU05", "PRIM_ZANZOU06", "TOONLINK_SWORD",
    "TOONLINK_ARROW", "IKE_FIN_SWORD1", "IKE_FIN_SWORD2", "KBLINK_ARROWTRACE", "KBTOONLINK_ARROWTRACE",
    "KBPIT_ARROWTRACE", "KBROBOT_BEAMSTRACE", "KBROBOT_BEAMLTRACE", "KBMARTH_SHIELDBREAKER", "TEST",
};

void ecMgr::create(u32 count, u32 resources, u32 limit) {
    const void** data;
    const u8* sizes;
    const void*** entries;
    u32 size;
    sizes = s_effectCounts;
    entries = s_effectNameLists;
    data = lbl_80449F98;
    u32 offset = 1;
    for (u32 i = 0; i < sizeof(s_effectCounts); i++, entries++, sizes++) {
        size = *sizes;
        if (!size) {
            *entries = 0;
        } else {
            *entries = &data[offset];
            offset += size;
        }
    }
    PSMTXIdentity(lbl_80497810);
    if (!g_ecMgr) {
        g_ecMgr = new (Heaps::Effect) ecMgr(count, resources, limit);
    }
}

// HYPOTHESIS: ecMgr::exit under its stand-in name, forwarding to the gfTask exit.
extern "C" void fn_8005E6C0() {
    g_ecMgr->exit();
}

extern "C" void* fn_8001ABE4(u32 count);
extern "C" void fn_8001AC98();
extern "C" nw4r::g3d::ScnGroup* fn_801AB6CC(MEMAllocator* allocator, u32* size, u32 capacity);
void gfMemFill(void* dst, u8 value, u32 size);

ecMgr::ecMgr(u32 count, u32 resources, u32 limit) : gfTask("ecMgr", Category_Effect, 11, 7, true) {
    fn_8001ABE4(resources);
    unk60 = new (Heaps::Effect) ecEffectWork[count];
    unk58 = new (Heaps::Effect) ecResource[resources];
    unk4C = fn_801AB6CC(gfHeapManager::getMEMAllocator(Heaps::System), NULL, count);
    // The scene API takes a ScnMdl pointer for both groups and models.
    g_gfSceneRoot->add(gfSceneRoot::Layer_Effect, reinterpret_cast<nw4r::g3d::ScnMdl*>(unk4C));
    unk50 = fn_801AB6CC(gfHeapManager::getMEMAllocator(Heaps::System), NULL, count);
    g_gfSceneRoot->add(gfSceneRoot::Layer_Effect2D, reinterpret_cast<nw4r::g3d::ScnMdl*>(unk50));
    unk54 = unk4C;
    gfMemFill(unk60, 0, count * sizeof(ecEffectWork));
    unk64 = count;
    if (limit < count) {
        count = limit;
    }
    unk68 = count;
    unk5C = resources;
    unk7C = 0;
    unk78 = 0;
    unk74 = 0;
    unk70 = 0;
    unk6C = 0;
    unk81 = 0;
    unk84 = 0;
    unk90 = 0;
    unk94 = 0;
    unk80 = 0;
    unk44 = Heaps::Effect;
    unk48 = Heaps::Effect;
    unk40_ = 0;
    unk41 = 0;
    unk42 = 0;
    unk43 = 0;
    s_preSetShpIndex = 0;
    s_preSetClrIndex = 0;
    s_preSetSrtIndex = 0;
    s_preSetPatIndex = 0;
    s_preSetVisIndex = 0;
    s_preSetChrIndex = 0;
    unk2C_b2 = false;
    lbl_805A0164 = NULL;
}

ecResource::ecResource() {
    unk0 = 0;
    unk4 = 0;
    unk8 = 0;
    unkC = 0;
}

ecResource::~ecResource() {
    release(false);
}

ecEffectWork::ecEffectWork() { }

ecMgr::~ecMgr() {
    if (unk6C) {
        u32 i = 0;
        ecEffectWork* work = unk60;
        for (; i <= unk64; i++, work++) {
            if (work->unk7C) {
                work->release(true);
                work->unk7C = 0;
            }
        }
    }
    unk6C = 0;
    unk4C->Destroy();
    unk4C = NULL;
    unk50->Destroy();
    unk50 = NULL;
    if (unk60) {
        delete[] unk60;
        unk60 = NULL;
    }
    if (unk58) {
        delete[] unk58;
        unk58 = NULL;
    }
    fn_8001AC98();
    g_ecMgr = NULL;
}

static inline ecResource* findResource(ecMgr* mgr, u32 id) {
    for (u32 i = 0; i < mgr->unk5C; i++) {
        if (mgr->unk58[i].unk0 && mgr->unk58[i].unk10 == id) {
            return &mgr->unk58[i];
        }
    }
    return NULL;
}

// ecMgr::loadResource in the map. Stage loaders still use the original placeholder name.
extern "C" void fn_8005EA4C(ecMgr* mgr, u32 id, void* file, int size, int unused, int heap) {
    if (!findResource(mgr, id) && s_effectCounts[id]) {
        u32 i;
        for (i = 0; i < mgr->unk5C; i++) {
            if (!mgr->unk58[i].unk0) {
                break;
            }
        }
        if (i < mgr->unk5C) {
            u32 oldHeap = mgr->unk44;
            if (heap != 0xFF) {
                mgr->unk44 = heap;
            }
            if (file) {
                mgr->unk58[i].set_file_img(file, size, id);
            }
            mgr->unk44 = oldHeap;
        }
    }
}

namespace jj_8005EB68 {
struct Entry {
    int active;
    unsigned char pad04[0x0C];
    unsigned int id;
    unsigned int pad14;
};

struct Record {
    unsigned char pad00[0x30];
    Entry* entry;
    unsigned char pad34[0x48];
    int active;
    unsigned int pad80;
};

struct Owner {
    unsigned char pad00[0x58];
    Entry* entries;
    unsigned int count;
    Record* records;
    unsigned char pad64[8];
    int enabled;
    unsigned int first;
    unsigned int last;
};

extern "C" void end__12ecEffectWorkFbb(Record*, int, int);
extern "C" void release__10ecResourceFb(Entry*, int);

static inline Entry* findEntry(Owner* self, unsigned int id)
{
    for (unsigned int i = 0; i < self->count; ++i) {
        if (self->entries[i].active && self->entries[i].id == id)
            return &self->entries[i];
    }
    return 0;
}

// TODO: clean up, give variables real names
extern "C" void fn_8005EB68(Owner* self, unsigned int id)
{
    Entry* entry = findEntry(self, id);
    if (entry) {
        if (self->enabled) {
            Record* record;
            unsigned int i = self->first;
            record = &self->records[i];
            for (; i <= self->last; ++i, ++record) {
                if (record->active && record->entry->id == id)
                    end__12ecEffectWorkFbb(record, 1, 1);
            }
        }
        release__10ecResourceFb(entry, 0);
    }
}
}

// Maps an effect resource name to its resource ID: the menu and Target Smash names, then "ef_Stg<stage>",
// "ef_Adv<stage>", "ef_common", "ef_advcommon", "ef_pokemon" and "ef_<fighter, enemy, assist trophy, Final Smash,
// Kirby hat or item name>"; 0x137 when it is unknown.
u32 ecMgr::searchResourceID(char* name) {
    int id = 0x137;
    int j;
    if (strcmp(name, "mu_seal") == 0) {
        id = 0x134;
    } else if (strcmp(name, "mu_sldisplay") == 0) {
        id = 0x135;
    } else if (strcmp(name, "mu_notice") == 0) {
        id = 0x136;
    } else if (strcmp(name, "ef_StgTarget") == 0) {
        id = 0x12B;
    } else if (name[0] == 'e' && name[1] == 'f' && name[2] == '_') {
        if (name[3] == 'S' && name[4] == 't' && name[5] == 'g') {
            for (u32 i = 0; i < sizeof(s_stageNames) / sizeof(s_stageNames[0]); i++) {
                if (strcmp(name + 6, s_stageNames[i]) == 0) {
                    id = i + 0x32;
                    break;
                }
            }
        }
        if (name[3] == 'A' && name[4] == 'd' && name[5] == 'v') {
            for (j = 0; j < sizeof(s_advStageNames) / sizeof(s_advStageNames[0]); j++) {
                if (strcmp(name + 6, s_advStageNames[j]) == 0) {
                    id = j + 0x67;
                    break;
                }
            }
        } else if (strcmp(name + 3, "common") == 0) {
            id = 0;
        } else if (strcmp(name + 3, "advcommon") == 0) {
            id = 0x103;
        } else if (strcmp(name + 3, "pokemon") == 0) {
            id = 0x104;
        } else {
            for (j = 0; j < 0x31; j++) {
                if (strcmp(name + 3, s_fighterNames[j]) == 0) {
                    id = j + 1;
                    break;
                }
            }
            if (id >= 0x137) {
                for (; j < sizeof(s_fighterNames) / sizeof(s_fighterNames[0]); j++) {
                    if (strcmp(name + 3, s_fighterNames[j]) == 0) {
                        id = j + 0xFB;
                        break;
                    }
                }
            }
            if (id >= 0x137) {
                for (j = 0; j < sizeof(s_enemyNames) / sizeof(s_enemyNames[0]); j++) {
                    if (strcmp(name + 3, s_enemyNames[j]) == 0) {
                        id = j + 0x7D;
                        break;
                    }
                }
            }
            if (id >= 0x137) {
                for (j = 0; j < sizeof(s_assistNames) / sizeof(s_assistNames[0]); j++) {
                    if (strcmp(name + 3, s_assistNames[j]) == 0) {
                        id = j + 0xC5;
                        break;
                    }
                }
            }
            if (id >= 0x137) {
                for (j = 0xE0; j <= 0x102; j++) {
                    if (strcmp(name + 3, s_effectResourceNames[j]) == 0) {
                        id = j;
                        break;
                    }
                }
            }
            if (id >= 0x137) {
                for (j = 0x105; j <= 0x12A; j++) {
                    if (strcmp(name + 3, s_effectResourceNames[j]) == 0) {
                        id = j;
                        break;
                    }
                }
            }
            if (id >= 0x137) {
                for (j = 0x131; j <= 0x133; j++) {
                    if (strcmp(name + 3, s_effectResourceNames[j]) == 0) {
                        id = j;
                        break;
                    }
                }
            }
        }
    }
    return id;
}

void ecMgr::registResource(char* name, void* data, int size, int flag) {
    int id = searchResourceID(name);
    if (id < 0x137) {
        if (unk42) {
            fn_8005EA4C(this, id, 0, 0, true, 0xFF);
        }
        fn_8005EA4C(this, id, data, size, flag != 0, 0xFF);
    }
}

namespace jj_8005F08C {
struct Entry {
    int active;
    unsigned char pad04[0x0C];
    unsigned int id;
    unsigned int pad14;
};

struct Record {
    unsigned char pad00[0x30];
    Entry* entry;
    unsigned char pad34[0x48];
    int active;
    unsigned int pad80;
};

struct Owner {
    unsigned char pad00[0x58];
    Entry* entries;
    unsigned int count;
    Record* records;
    unsigned char pad64[8];
    int enabled;
    unsigned int first;
    unsigned int last;
};

extern "C" int searchResourceID__5ecMgrFPc(Owner*);
extern "C" void end__12ecEffectWorkFbb(Record*, int, int);
extern "C" void release__10ecResourceFb(Entry*, int);

static inline void findEntry(Owner* self, unsigned int id, Entry*& result)
{
    for (unsigned int i = 0; i < self->count; ++i) {
        if (self->entries[i].active && self->entries[i].id == id) {
            result = &self->entries[i];
            return;
        }
    }
    result = 0;
}

// TODO: clean up, give variables real names
extern "C" void fn_8005F08C(Owner* self)
{
    int id = searchResourceID__5ecMgrFPc(self);
    if (id < 0x137) {
        Record* record;
        Entry* entry;
        findEntry(self, id, entry);
        if (entry) {
            if (self->enabled) {
                unsigned int i = self->first;
                record = &self->records[i];
                for (; i <= self->last; ++i, ++record) {
                    if (record->active && record->entry->id == (unsigned int)id)
                        end__12ecEffectWorkFbb(record, 1, 1);
                }
            }
            release__10ecResourceFb(entry, 0);
        }
    }
}
}

// TODO: clean up, give variables real names
namespace jj_8005F194 {
extern "C" int fn_8005F194(u8* self, s32 arg1) {
    u32 i = 0;
    u32 low = ((u32)arg1 << 16) >> 16;
    s32 off = 0;
    u8* found;

    for (; i < *(u32*)(self + 0x5C); i++) {
        u8* tbl = *(u8**)(self + 0x58);
        u8* e = tbl + off;
        if (*(u32*)e != 0 && (u32)(arg1 >> 16) == *(u32*)(e + 0x10)) {
            found = tbl + i * 0x18;
            goto done;
        }
        off += 0x18;
    }
    found = 0;
done:
    if (found != 0) {
        u8* p = *(u8**)(found + 0xC);
        p += low << 4;
        if (p[0x1C] & 1) return 1;
    }
    return 0;
}
}

namespace jj_8005F220 {
// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
extern "C" bool fn_8005F220(void* self, s32 arg1) {
    u32 count = *(u32*)((char*)self + 0x5C);
    u32 i;
    u32 low = (u32)arg1 & 0xFFFF;
    s32 off;
    void* found;

    i = 0;
    off = 0;

    for (; i < count; i++) {
        u32* base = *(u32**)((char*)self + 0x58);
        char* entry = (char*)base + off;
        if (*(s32*)entry != 0 &&
            (u32)(arg1 >> 16) == (u32)*(s32*)(entry + 0x10)) {
            found = (char*)base + i * 0x18;
            goto done;
        }
        off += 0x18;
    }

    found = NULL;

done:
    if (found != NULL) {
        u8* inner = *(u8**)((char*)found + 0xC);
        u8 val = *(u8*)(inner + (low << 4) + 0x1C);
        if (val & 2) {
            return true;
        }
    }
    return false;
}
}

namespace jj_8005F2AC {
// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
extern "C" bool fn_8005F2AC(void* self, s32 arg1) {
    u32 count = *(u32*)((char*)self + 0x5C);
    u32 i;
    u32 low = (u32)arg1 & 0xFFFF;
    s32 off;
    void* found;
    i = 0;
    off = 0;
    for (; i < count; i++) {
        u32* base = *(u32**)((char*)self + 0x58);
        char* entry = (char*)base + off;
        if (*(s32*)entry != 0 &&
            (u32)(arg1 >> 16) == (u32)*(s32*)(entry + 0x10)) {
            found = (char*)base + i * 0x18;
            goto done;
        }
        off += 0x18;
    }
    found = NULL;
done:
    if (found != NULL) {
        u8* inner = *(u8**)((char*)found + 0xC);
        u8 val = *(u8*)(inner + (low << 4) + 0x1C);
        if (val & 4) return true;
    }
    return false;
}
}

namespace jj_8005F56C {
struct Manager;
extern "C" u8 fn_8005F56C(Manager* self, int group, u32* low, u32* high, f32 value);
}

// HYPOTHESIS: the effect-library texture lookup, declared here as in OGWS nw4r/ef (ef_resource.h, ef_res_texture.h),
// which this tree does not carry.
namespace nw4r {
namespace ef {
struct TextureData {
    char* name;
    u16 width;
    u16 height;
    u32 dataSize;
    u8 format;
    u8 tlutFormat;
    u16 tlutEntries;
    u32 tlutSize;
    u8 mipmap;
    u8 min_filt;
    u8 mag_filt;
    u8 reserved[1];
    void* texture;
};
struct TextureProject;
class ResTexture {
public:
    TextureData* mData;
    explicit ResTexture(TextureData* data = NULL) : mData(data) {}
    ResTexture(const ResTexture& other) : mData(other.mData) {}
    TextureData* ptr() { return mData; }
};
class Resource {
public:
    static Resource* GetInstance();
    ResTexture FindTexture(const char* name, TextureProject* project) const;
};
} // namespace ef
} // namespace nw4r

// HYPOTHESIS: missing from the OpenRVL GXTexture.h; declared as gf_3d_scene.cpp does.
extern "C" void* GXGetTexObjData(const GXTexObj* obj);

// ecMgr::processEffect (gfTask override; name from the sora map): updates the live effects depth by depth (an
// effect parented to another one updates after it), then the traces; on a just frame it also points the "FB"
// effect texture at the frame-buffer copy once.
void ecMgr::processEffect() {
    static bool s_isFrameBufferTexSet = false;
    float frameDelta = g_GameGlobal->getGameFrameDelta();
    bool isJust = g_GameGlobal->isJustGameFrame();
    u8 nextDepth;
    ecEffectWork* work;
    u32 index;
    int depth;
    if (unk6C) {
        depth = 0;
        if (isJust) {
            u32 low = unk64;
            u32 high = 0;
            do {
                depth = jj_8005F56C::fn_8005F56C((jj_8005F56C::Manager*)this, depth, &low, &high, frameDelta);
            } while (depth);
            // MATCH-ONLY: original selects low or 0 with a branchless unsigned compare.
            unk70 = low & -(low < unk64);
            unk74 = high;
        } else {
            do {
                nextDepth = 0;
                index = unk70;
                work = &unk60[index];
                for (; index <= unk74; index++, work++) {
                    if (work->unk7C) {
                        if (depth != work->unk80) {
                            if (depth < work->unk80 && !nextDepth) {
                                nextDepth = work->unk80;
                            }
                        } else {
                            work->update_odd(frameDelta);
                        }
                    }
                }
                depth = nextDepth;
            } while (depth);
        }
    }
    if (!isJust) {
        m_traceMgr.update_odd(frameDelta);
    } else {
        m_traceMgr.update_just();
        if (!s_isFrameBufferTexSet) {
            GXTexObj texObj;
            bool valid = gfCopyEFBMgr::getInstance()->isValid(1);
            if (valid == true) {
                texObj = *gfCopyEFBMgr::getInstance()->getCopyEFBTex(1);
            }
            if (valid) {
                nw4r::ef::ResTexture tex = nw4r::ef::Resource::GetInstance()->FindTexture("FB", NULL);
                if (tex.ptr()) {
                    tex.mData->format = GXGetTexObjFmt(&texObj);
                    tex.mData->width = GXGetTexObjWidth(&texObj);
                    tex.mData->height = GXGetTexObjHeight(&texObj);
                    tex.mData->texture = GXGetTexObjData(&texObj);
                    s_isFrameBufferTexSet = true;
                }
            }
        }
    }
    lbl_805A0164 = 0;
}

// TODO: clean up, give variables real names
namespace jj_8005F56C {
struct Entry {
    u8 pad[0x7C];
    s32 active;
    u8 group;
    u8 pad81[3];
};

struct Manager {
    u8 pad[0x60];
    Entry* entries;
    u8 pad64[8];
    s32 count;
    s32 first;
    s32 last;
    s32 freeIndex;
};

extern "C" u32 fn_80061944(Entry*, f32);

// TODO: clean up, give variables real names
extern "C" u8 fn_8005F56C(Manager* self, int group, u32* low, u32* high, f32 value) {
    u32 i;
    Entry* entry = self->entries + self->first;
    u8 next = 0;

    for (i = self->first; i <= self->last;) {
        if (entry->active) {
            if (!(!(group != (int)entry->group))) {
                if (group < (int)entry->group && !next)
                    next = entry->group;
            } else {
                if (fn_80061944(entry, value) == 1) {
                    self->count--;
                    if (self->freeIndex > i)
                        self->freeIndex = i;
                }
                if (*low > i)
                    *low = i;
                if (*high < i)
                    *high = i;
            }
        }
        ++i;
        ++entry;
    }
    return next;
}
}

void ecMgr::renderPre() { }

void ecMgr::renderXlu() { }

void ecMgr::render() {
    m_traceMgr.renderXlu();
    if (unk6C) {
        u32 index = unk70;
        ecEffectWork* work = &unk60[index];
        for (; index <= unk74; ++index, ++work) {
            if (work->unk7C) {
                work->render();
            }
        }
    }
    if (unk40_) {
        gfHeapManager::getHeap(Heaps::Effect);
    }
}

void ecMgr::renderDebug() { }

void ecMgr::pushsetCurrentGroup(u32 group) {
    u8 depth = unk81;
    if (depth < 2) {
        depth++;
        unk81 = depth;
        (&unk84)[depth] = group;
    }
}

void ecMgr::popCurrentGroup() {
    u32 depth = unk81;
    if (depth != 0) {
        depth--;
        unk81 = depth;
        if ((depth & 0xFF) == 0) {
            unk80 = 0;
            unk43 = 0;
        }
    }
}

void ecMgr::setHeapInstance(int heapId) {
    if (heapId == 0xFF) {
        unk48 = 3;
    } else {
        unk48 = heapId;
    }
}

void ecMgr::setDrawPrio(int prio) {
    if (prio <= 0) {
        unk80 = 0;
    } else {
        unk80 = 1;
    }
}

void ecMgr::setFlatMode(bool flat) {
    unk43 = flat;
}

extern "C" u8 fn_8005F79C(ecMgr* mgr) {
    return mgr->unk43;
}

u32 ecMgr::setEffect(EfID effectID) {
    return setEffect(effectID, static_cast<int>(effectID) >> 16, 0, 0, 0);
}

u32 ecMgr::setEffect(EfID effectID, Vec3f* pos) {
    return setEffect(effectID, static_cast<int>(effectID) >> 16, pos, 0, 0);
}

u32 ecMgr::setEffect(EfID effectID, Vec3f* pos, Vec3f* rot) {
    return setEffect(effectID, static_cast<int>(effectID) >> 16, pos, rot, 0);
}

u32 ecMgr::setEffect(EfID effectID, const Vec3f* pos, const Vec3f* rot, const Vec3f* scale) {
    return setEffect(effectID, static_cast<int>(effectID) >> 16, pos, rot, scale);
}

// TODO: clean up, give variables real names
extern "C" void setEffect__5ecMgrF4EfIDUlPC5Vec3fPC5Vec3fPC5Vec3f(void);

extern "C" void fn_8005F7FC(void) {
    setEffect__5ecMgrF4EfIDUlPC5Vec3fPC5Vec3fPC5Vec3f();
}

u32 ecMgr::setEffect(EfID effectID, const Vec3f* pos) {
    return setEffect(effectID, static_cast<int>(effectID) >> 16, pos, 0, 0);
}

// TODO: clean up, give variables real names
namespace jj_8005F814 {

struct Data {
    char pad[4];
    u16 count;
};

struct Entry {
    int active;
    char pad[8];
    Data* data;
    u32 id;
    u32 pad14;
};

struct Record {
    char pad0[0x28];
    int priority;
    char pad2c[0x2a];
    u16 flags;
    u8 flags58;
    char pad59[0x23];
    int active;
    int pad80;
};

struct Owner {
    char pad0[0x43];
    bool mode; // HYPOTHESIS: a flag (passed unconverted to ecEffectWork::start as its last bool)
    char pad44[0xc];
    int value50;
    int value54;
    Entry* entries;
    u32 entryCount;
    Record* records;
    u32 capacity;
    u32 limit;
    u32 used;
    u32 first;
    u32 last;
    u32 next;
    u32 serial;
    u8 enabled;
    u8 index;
    char pad82[2];
    u32 masks[3];
    u32 expected;
    u32 mask;
};


extern "C" void end__12ecEffectWorkFbb(Record*, int, int);
extern "C" void set_mdl_texpat__12ecEffectWorkFUl(Record*, int);
extern "C" void fn_80064398(Entry*, int*, int*, int*, int*, int, int, int,
                            int, int, int, int, int);

static inline u32 dataCount(Data* data)
{
    return data == 0 ? 0U : (u32)data->count;
}

static inline u8* dataAt(Data* data, u32 index)
{
    return (u8*)data + index * 16;
}

static inline Entry* findEntry(Owner* self, u32 id)
{
    for (u32 i = 0; i < self->entryCount; ++i) {
        if (self->entries[i].active && self->entries[i].id == id)
            return &self->entries[i];
    }
    return 0;
}

extern "C" u32 setEffect__5ecMgrF4EfIDUlPC5Vec3fPC5Vec3fPC5Vec3f(Owner* self, int id, u32 key, int a, int b, int c)
{
    if (!id)
        return 0;

    Entry* entry;
    u32 index = (u16)id;
    entry = findEntry(self, key);
    if (!entry)
        return 0;

    if (!index || index >= dataCount(entry->data))
        return 0;

    Data* data = entry->data;
    if (self->used >= self->capacity)
        return 0;

    if ((((u8*)g_gfApplication)[0xee] & 1) &&
        (dataAt(data, index)[0x1c] & 0x80))
        return 0;

    if (self->used >= self->limit) {
        u8* dataFlags = (u8*)data + (u32)index * 16;
        u32 last = self->last;
        u32 i = self->first;
        Record* p = &self->records[i];
        int priority = 0;
        Record* best = 0;

        for (; i <= last; ++i, ++p) {
            if (p->active && (p->flags & 0x4000) &&
                !(p->flags58 & 0x10) && p->priority > priority) {
                best = p;
                priority = p->priority;
            }
        }

        if (!best) {
            if (dataFlags[0x1c] & 0x80)
                return 0;
        } else {
            end__12ecEffectWorkFbb(best, 1, 1);
        }
    }

    {
        u32 selectedMask = self->masks[self->index];
        u32 mask = self->mask;
        u32 expected = self->expected;
        if (expected != (selectedMask & mask))
            return 0;
    }

    u32 used = self->used;
    u32 next = self->next;
    u32 capacity = self->capacity;
    Record* record = &self->records[next];

    if (used == capacity - 1 || self->last < used) {
        self->last = used;
        self->next = self->used + 1;
    } else {
        u32 i = next + 1;
        Record* p = record + 1;
        for (; i < capacity; ++i, ++p) {
            if (!p->active)
                break;
        }
        if (i >= capacity)
            return 0;
        if (self->first > next)
            self->first = next;
        if (self->last < self->next)
            self->last = self->next;
        self->next = i;
    }

    self->used++;
    if (++self->serial == 0)
        self->serial++;

    int x4 = 0;
    int x3 = 0;
    int x2 = 0;
    int x1 = 0;

    fn_80064398(entry, &x3, &x2, self->mode ? &x1 : 0, &x4, index,
                self->value54, s_preSetChrIndex, s_preSetVisIndex, s_preSetPatIndex,
                s_preSetSrtIndex, s_preSetClrIndex, s_preSetShpIndex);

    s_preSetShpIndex = 0;
    s_preSetClrIndex = 0;
    s_preSetSrtIndex = 0;
    s_preSetPatIndex = 0;
    s_preSetVisIndex = 0;
    s_preSetChrIndex = 0;

    if (id == 0x14)
        x4 = -1;
    if (id > 0x1340000 && id < 0x1360002)
        x4 = -1;

    ((ecEffectWork*)record)->start(self->serial, self->masks[self->index], (ecResource*)entry, index,
                                   (const Vec3f*)a, (const Vec3f*)b, (const Vec3f*)c,
                                   (nw4r::g3d::ScnGroup*)self->value54, (nw4r::g3d::ScnMdl*)x3,
                                   (gfModelAnimation*)x2, (ecScnObjCallback*)x1, x4,
                                   self->value54 == self->value50, self->enabled != 0, self->mode);

    if (id > 0x1340000 && id < 0x1360002)
        set_mdl_texpat__12ecEffectWorkFUl(record, 0);

    return self->serial;
}
}

void ecMgr::setParent(u32 handleId, nw4r::g3d::ScnMdl* model, const char* nodeName, bool flag) {
    ecEffectWork* work;
    if (handleId && unk6C) {
        if (lbl_805A0164 && lbl_805A0164->unk7C == handleId) {
            work = lbl_805A0164;
            goto workFound;
        } else {
            ecEffectWork* current = &unk60[unk70];
            for (u32 index = unk70; index <= unk74; ++index, ++current) {
                if (current->unk7C == handleId) {
                    lbl_805A0164 = current;
                    work = current;
                    goto workFound;
                }
            }
        }
    }
    work = 0;
workFound:
    if (work) {
        work->set_parent(model, nodeName, flag);
    }
}

void ecMgr::setParent(u32 handleId, nw4r::g3d::ScnMdl* model, u32 nodeIndex, bool flag) {
    ecEffectWork* work;
    if (handleId && unk6C) {
        if (lbl_805A0164 && lbl_805A0164->unk7C == handleId) {
            work = lbl_805A0164;
            goto workFound;
        } else {
            ecEffectWork* current = &unk60[unk70];
            for (u32 index = unk70; index <= unk74; ++index, ++current) {
                if (current->unk7C == handleId) {
                    lbl_805A0164 = current;
                    work = current;
                    goto workFound;
                }
            }
        }
    }
    work = 0;
workFound:
    if (work) {
        work->set_parent(model, nodeIndex, flag);
    }
}

// Parents the effect childHandle to the model of the effect parentHandle (node nodeName); the parent's model then
// stops taking a matrix callback, and the child's nesting depth becomes the parent's plus one.
void ecMgr::setParent(u32 childHandle, u32 parentHandle, const char* nodeName, bool flag) {
    ecEffectWork* child;
    if (childHandle && unk6C) {
        if (lbl_805A0164 && lbl_805A0164->unk7C == childHandle) {
            child = lbl_805A0164;
            goto childFound;
        } else {
            ecEffectWork* current = &unk60[unk70];
            for (u32 index = unk70; index <= unk74; ++index, ++current) {
                if (current->unk7C == childHandle) {
                    lbl_805A0164 = current;
                    child = current;
                    goto childFound;
                }
            }
        }
    }
    child = 0;
childFound:
    ecEffectWork* parent;
    if (parentHandle && unk6C) {
        if (lbl_805A0164 && lbl_805A0164->unk7C == parentHandle) {
            parent = lbl_805A0164;
            goto parentFound;
        } else {
            ecEffectWork* current = &unk60[unk70];
            for (u32 index = unk70; index <= unk74; ++index, ++current) {
                if (current->unk7C == parentHandle) {
                    lbl_805A0164 = current;
                    parent = current;
                    goto parentFound;
                }
            }
        }
    }
    parent = 0;
parentFound:
    ecEffectWork* modelOwner;
    if (parentHandle && unk6C) {
        if (lbl_805A0164 && lbl_805A0164->unk7C == parentHandle) {
            modelOwner = lbl_805A0164;
            goto modelOwnerFound;
        } else {
            ecEffectWork* current = &unk60[unk70];
            for (u32 index = unk70; index <= unk74; ++index, ++current) {
                if (current->unk7C == parentHandle) {
                    lbl_805A0164 = current;
                    modelOwner = current;
                    goto modelOwnerFound;
                }
            }
        }
    }
    modelOwner = 0;
modelOwnerFound:
    nw4r::g3d::ScnMdl* model;
    if (modelOwner == NULL) {
        model = NULL;
    } else {
        model = modelOwner->unk44;
    }
    if (!child || !parent || !model) {
        return;
    }
    child->set_parent(model, nodeName, flag);
    parent->set_mdl_calc_mtx(NULL, NULL);
    child->unk80 = parent->unk80;
    if (child->unk80 < 0xFF) {
        child->unk80++;
    }
}

void ecMgr::setDelay(u32 handleId, int frames) {
    ecEffectWork* work;
    if (handleId && unk6C) {
        if (lbl_805A0164 && lbl_805A0164->unk7C == handleId) {
            work = lbl_805A0164;
            goto workFound;
        } else {
            ecEffectWork* current = &unk60[unk70];
            for (u32 index = unk70; index <= unk74; ++index, ++current) {
                if (current->unk7C == handleId) {
                    lbl_805A0164 = current;
                    work = current;
                    goto workFound;
                }
            }
        }
    }
    work = 0;
workFound:
    if (work) {
        work->set_delay(frames);
    }
}

// HYPOTHESIS: grCollStatus::getTouchLine (main.dol 0x80134524), as declared in gr_collision_body.cpp.
extern "C" grCollisionLineWork* getTouchLineWork__12grCollStatusFQ212grCollStatus7TouchId(grCollStatus* status, int touchId);

void ecMgr::setGroundAttach(u32 handleId, soGroundModule* groundModule) {
    ecEffectWork* work;
    if (handleId && unk6C) {
        if (lbl_805A0164 && lbl_805A0164->unk7C == handleId) {
            work = lbl_805A0164;
            goto workFound;
        } else {
            ecEffectWork* current = &unk60[unk70];
            for (u32 index = unk70; index <= unk74; ++index, ++current) {
                if (current->unk7C == handleId) {
                    lbl_805A0164 = current;
                    work = current;
                    goto workFound;
                }
            }
        }
    }
    work = 0;
workFound:
    if (work) {
        work->set_ground_attach(getTouchLineWork__12grCollStatusFQ212grCollStatus7TouchId(groundModule->getCollStatus(0), 3));
    }
}

void ecMgr::setGroundAttach(u32 handleId, grCollisionLineWork* lineWork) {
    ecEffectWork* work;
    if (handleId && unk6C) {
        if (lbl_805A0164 && lbl_805A0164->unk7C == handleId) {
            work = lbl_805A0164;
            goto workFound;
        } else {
            ecEffectWork* current = &unk60[unk70];
            for (u32 index = unk70; index <= unk74; ++index, ++current) {
                if (current->unk7C == handleId) {
                    lbl_805A0164 = current;
                    work = current;
                    goto workFound;
                }
            }
        }
    }
    work = 0;
workFound:
    if (work) {
        work->set_ground_attach(lineWork);
    }
}

void ecMgr::setVisible(u32 handleId, bool isVisible) {
    ecEffectWork* work;
    if (handleId && unk6C) {
        if (lbl_805A0164 && lbl_805A0164->unk7C == handleId) {
            work = lbl_805A0164;
            goto workFound;
        } else {
            ecEffectWork* current = &unk60[unk70];
            for (u32 index = unk70; index <= unk74; ++index, ++current) {
                if (current->unk7C == handleId) {
                    lbl_805A0164 = current;
                    work = current;
                    goto workFound;
                }
            }
        }
    }
    work = 0;
workFound:
    if (work) {
        work->set_visible(isVisible);
    }
}

void ecMgr::setVisibleGroup(u32 self, bool isVisible, u32 group, u32 mask) {
    ecMgr* mgr = (ecMgr*)self;
    if (mgr->unk6C) {
        u32 index = mgr->unk70;
        ecEffectWork* work = &mgr->unk60[index];
        if (group & 0xFF000000) {
            mask |= 0xFF000000;
        }
        group &= mask;
        for (; index <= mgr->unk74; ++index, ++work) {
            if (work->unk7C && group == (work->unk78 & mask)) {
                work->set_visible(isVisible);
            }
        }
    }
}

void ecMgr::setPos(u32 handleId, Vec3f* pos) {
    ecEffectWork* work;
    if (handleId && unk6C) {
        if (lbl_805A0164 && lbl_805A0164->unk7C == handleId) {
            work = lbl_805A0164;
            goto workFound;
        } else {
            ecEffectWork* current = &unk60[unk70];
            for (u32 index = unk70; index <= unk74; ++index, ++current) {
                if (current->unk7C == handleId) {
                    lbl_805A0164 = current;
                    work = current;
                    goto workFound;
                }
            }
        }
    }
    work = 0;
workFound:
    if (work) {
        work->set_pos(pos);
    }
}

void ecMgr::setRot(u32 handleId, Vec3f* rot) {
    ecEffectWork* work;
    if (handleId && unk6C) {
        if (lbl_805A0164 && lbl_805A0164->unk7C == handleId) {
            work = lbl_805A0164;
            goto workFound;
        } else {
            ecEffectWork* current = &unk60[unk70];
            for (u32 index = unk70; index <= unk74; ++index, ++current) {
                if (current->unk7C == handleId) {
                    lbl_805A0164 = current;
                    work = current;
                    goto workFound;
                }
            }
        }
    }
    work = 0;
workFound:
    if (work) {
        work->set_rot(rot);
    }
}

void ecMgr::setScl(u32 handleId, Vec3f* scale) {
    ecEffectWork* work;
    if (handleId && unk6C) {
        if (lbl_805A0164 && lbl_805A0164->unk7C == handleId) {
            work = lbl_805A0164;
            goto workFound;
        } else {
            ecEffectWork* current = &unk60[unk70];
            for (u32 index = unk70; index <= unk74; ++index, ++current) {
                if (current->unk7C == handleId) {
                    lbl_805A0164 = current;
                    work = current;
                    goto workFound;
                }
            }
        }
    }
    work = 0;
workFound:
    if (work) {
        work->set_scl(scale);
    }
}

void ecMgr::setMdlTexpat(u32 handleId, u32 texpat) {
    ecEffectWork* work;
    if (handleId && unk6C) {
        if (lbl_805A0164 && lbl_805A0164->unk7C == handleId) {
            work = lbl_805A0164;
            goto workFound;
        } else {
            ecEffectWork* current = &unk60[unk70];
            for (u32 index = unk70; index <= unk74; ++index, ++current) {
                if (current->unk7C == handleId) {
                    lbl_805A0164 = current;
                    work = current;
                    goto workFound;
                }
            }
        }
    }
    work = 0;
workFound:
    if (work) {
        work->set_mdl_texpat(texpat);
    }
}

void ecMgr::setMdlAnmIdx(u32 handleId, u32 anmIdx, int anmKind) {
    ecEffectWork* work;
    if (handleId && unk6C) {
        if (lbl_805A0164 && lbl_805A0164->unk7C == handleId) {
            work = lbl_805A0164;
            goto workFound;
        } else {
            ecEffectWork* current = &unk60[unk70];
            for (u32 index = unk70; index <= unk74; ++index, ++current) {
                if (current->unk7C == handleId) {
                    lbl_805A0164 = current;
                    work = current;
                    goto workFound;
                }
            }
        }
    }
    work = 0;
workFound:
    if (work) {
        work->set_mdl_anm_idx(anmIdx, anmKind);
    }
}

void ecMgr::setMdlEnableUpdate(u32 handleId, bool enable, int anmKind) {
    ecEffectWork* work;
    if (handleId && unk6C) {
        if (lbl_805A0164 && lbl_805A0164->unk7C == handleId) {
            work = lbl_805A0164;
            goto workFound;
        } else {
            ecEffectWork* current = &unk60[unk70];
            for (u32 index = unk70; index <= unk74; ++index, ++current) {
                if (current->unk7C == handleId) {
                    lbl_805A0164 = current;
                    work = current;
                    goto workFound;
                }
            }
        }
    }
    work = 0;
workFound:
    if (work) {
        work->set_mdl_enable_update(enable, anmKind);
    }
}

void ecMgr::setMdlFrame(u32 handleId, float frame, int anmKind) {
    ecEffectWork* work;
    if (handleId && unk6C) {
        if (lbl_805A0164 && lbl_805A0164->unk7C == handleId) {
            work = lbl_805A0164;
            goto workFound;
        } else {
            ecEffectWork* current = &unk60[unk70];
            for (u32 index = unk70; index <= unk74; ++index, ++current) {
                if (current->unk7C == handleId) {
                    lbl_805A0164 = current;
                    work = current;
                    goto workFound;
                }
            }
        }
    }
    work = 0;
workFound:
    if (work) {
        work->set_mdl_frame(frame, anmKind);
    }
}

void ecMgr::preSetAnmIdx(int chrIndex, int visIndex, int patIndex, int srtIndex, int clrIndex, int shpIndex) {
    s_preSetChrIndex = chrIndex;
    s_preSetVisIndex = visIndex;
    s_preSetPatIndex = patIndex;
    s_preSetSrtIndex = srtIndex;
    s_preSetClrIndex = clrIndex;
    s_preSetShpIndex = shpIndex;
}

void ecMgr::preSet2dScene(bool enabled) {
    if (enabled) {
        unk54 = unk50 ? unk50 : unk4C;
    } else {
        unk54 = unk4C;
    }
}

void ecMgr::setMdlPriority(u32 handleId, int priority) {
    ecEffectWork* work;
    if (handleId && unk6C) {
        if (lbl_805A0164 && lbl_805A0164->unk7C == handleId) {
            work = lbl_805A0164;
            goto workFound;
        } else {
            ecEffectWork* current = &unk60[unk70];
            for (u32 index = unk70; index <= unk74; ++index, ++current) {
                if (current->unk7C == handleId) {
                    lbl_805A0164 = current;
                    work = current;
                    goto workFound;
                }
            }
        }
    }
    work = 0;
workFound:
    if (work && work->unk44) {
        nw4r::g3d::ScnMdl* model = work->unk44;
        model->SetPriorityDrawOpa(priority);
        model->SetPriorityDrawXlu(priority);
    }
}

namespace jj_800607C8 {
typedef unsigned long u32;

struct Entry {
    char pad[0x44];
    int model;
    char pad48[0x34];
    u32 key;
    u32 tail;
};

extern "C" Entry* lbl_805A0164;

class EcMgr {
public:
    char pad[0x60];
    Entry* entries;
    char pad64[8];
    int active;
    u32 first;
    u32 last;

    Entry* find(u32 key) {
        if (key && active) {
            Entry* entry = lbl_805A0164;
            if (entry && entry->key == key)
                return entry;

            entry = &entries[first];
            for (u32 i = first; i <= last; ++i, ++entry) {
                if (entry->key == key) {
                    lbl_805A0164 = entry;
                    return entry;
                }
            }
        }
        return 0;
    }
};

// TODO: clean up, give variables real names
extern "C" int fn_800607C8(EcMgr* self, u32 key) {
    Entry* entry = self->find(key);
    return !entry ? 0 : entry->model;
}
}

namespace jj_80060858 {
typedef unsigned long u32;

struct Entry {
    char pad[0x48];
    int model;
    char pad4C[0x30];
    u32 key;
    u32 tail;
};

extern "C" Entry* lbl_805A0164;

class EcMgr {
public:
    char pad[0x60];
    Entry* entries;
    char pad64[8];
    int active;
    u32 first;
    u32 last;

    Entry* find(u32 key) {
        if (key && active) {
            Entry* entry = lbl_805A0164;
            if (entry && entry->key == key)
                return entry;

            entry = &entries[first];
            for (u32 i = first; i <= last; ++i, ++entry) {
                if (entry->key == key) {
                    lbl_805A0164 = entry;
                    return entry;
                }
            }
        }
        return 0;
    }
};

// TODO: clean up, give variables real names
extern "C" int fn_80060858(EcMgr* self, u32 key) {
    Entry* entry = self->find(key);
    return !entry ? 0 : entry->model;
}
}

void ecMgr::setMdlCalcMtx(u32 handleId, void (*callback)(nw4r::g3d::ScnMdl*, void*), void* userData) {
    ecEffectWork* work;
    if (handleId && unk6C) {
        if (lbl_805A0164 && lbl_805A0164->unk7C == handleId) {
            work = lbl_805A0164;
            goto workFound;
        } else {
            ecEffectWork* current = &unk60[unk70];
            for (u32 index = unk70; index <= unk74; ++index, ++current) {
                if (current->unk7C == handleId) {
                    lbl_805A0164 = current;
                    work = current;
                    goto workFound;
                }
            }
        }
    }
    work = 0;
workFound:
    if (work) {
        work->set_mdl_calc_mtx(callback, userData);
    }
}

// HYPOTHESIS: ecMgr::changeMdlTex under its stand-in name, forwarding to the effect work.
extern "C" void fn_8006097C(ecMgr* mgr, u32 handleId, const char* a, const char* b, nw4r::g3d::ResFile* file, int flag) {
    ecEffectWork* work;
    if (handleId && mgr->unk6C) {
        if (lbl_805A0164 && lbl_805A0164->unk7C == handleId) {
            work = lbl_805A0164;
            goto workFound;
        } else {
            ecEffectWork* current = &mgr->unk60[mgr->unk70];
            for (u32 index = mgr->unk70; index <= mgr->unk74; ++index, ++current) {
                if (current->unk7C == handleId) {
                    lbl_805A0164 = current;
                    work = current;
                    goto workFound;
                }
            }
        }
    }
    work = 0;
workFound:
    if (work) {
        work->change_mdl_tex(a, b, file, flag);
    }
}

namespace jj_80060A18 {

struct Entry {
    char pad[0x7C];
    u32 key;
    u32 tail;
};

extern "C" Entry* lbl_805A0164;

struct Manager {
    char pad[0x60];
    Entry* entries;
    char pad64[8];
    int active;
    u32 first;
    u32 last;

    Entry* find(u32 key) {
        if (key && active) {
            Entry* entry = lbl_805A0164;
            if (entry && entry->key == key)
                return entry;

            entry = &entries[first];
            for (u32 i = first; i <= last; ++i, ++entry) {
                if (entry->key == key) {
                    lbl_805A0164 = entry;
                    return entry;
                }
            }
        }
        return 0;
    }
};

struct Resource {
    char pad[0x14];
    int offset;

    void* data() {
        return offset ? (char*)this + offset : 0;
    }
};

extern "C" Resource* GetResTex__Q34nw4r3g3d7ResFileCFi(void*, void*);
extern "C" void change_mdl_tex__12ecEffectWorkFPCcPCcPQ34nw4r3g3d7ResFilei(Entry*, int, void*, void*, int);

// TODO: clean up, give variables real names
extern "C" void fn_80060A18(
    Manager* self, u32 key, int arg2, void* arg3, void* arg4, int arg5
) {
    Entry* entry = self->find(key);
    if (entry) {
        Resource* resource = GetResTex__Q34nw4r3g3d7ResFileCFi(arg4, arg3);
        change_mdl_tex__12ecEffectWorkFPCcPCcPQ34nw4r3g3d7ResFilei(entry, arg2, resource->data(), arg4, arg5);
    }
}
}

void ecMgr::pauseEffectGroup(u32 group, u32 mask) {
    if (unk6C) {
        u32 index = unk70;
        ecEffectWork* work = &unk60[index];
        if (group & 0xFF000000) {
            mask |= 0xFF000000;
        }
        group &= mask;
        for (; index <= unk74; ++index, ++work) {
            if (work->unk7C && group == (work->unk78 & mask)) {
                work->pause();
            }
        }
    }
}

void ecMgr::playEffectGroup(u32 group, u32 mask) {
    if (unk6C) {
        u32 index = unk70;
        ecEffectWork* work = &unk60[index];
        if (group & 0xFF000000) {
            mask |= 0xFF000000;
        }
        group &= mask;
        for (; index <= unk74; ++index, ++work) {
            if (work->unk7C && group == (work->unk78 & mask)) {
                work->play();
            }
        }
    }
}

void ecMgr::endEffect(u32 handleId) {
    ecEffectWork* work;
    if (handleId && unk6C) {
        if (lbl_805A0164 && lbl_805A0164->unk7C == handleId) {
            work = lbl_805A0164;
            goto workFound;
        } else {
            ecEffectWork* current = &unk60[unk70];
            for (u32 index = unk70; index <= unk74; ++index, ++current) {
                if (current->unk7C == handleId) {
                    lbl_805A0164 = current;
                    work = current;
                    goto workFound;
                }
            }
        }
    }
    work = 0;
workFound:
    if (work) {
        work->end(false, false);
    }
}

void ecMgr::endEffectGroup(u32 group, u32 mask) {
    if (unk6C) {
        u32 index = unk70;
        ecEffectWork* work = &unk60[index];
        if (group & 0xFF000000) {
            mask |= 0xFF000000;
        }
        group &= mask;
        for (; index <= unk74; ++index, ++work) {
            if (work->unk7C && group == (work->unk78 & mask)) {
                work->end(false, false);
            }
        }
    }
}

struct Record;
extern "C" void end__12ecEffectWorkFbb(Record*, int, int);
void ecMgr::killEffect(u32 handleId, u32 immediate, u32 release) {
    ecEffectWork* work;
    if (handleId && unk6C) {
        if (lbl_805A0164 && lbl_805A0164->unk7C == handleId) {
            work = lbl_805A0164;
            goto workFound;
        } else {
            ecEffectWork* current = &unk60[unk70];
            for (u32 index = unk70; index <= unk74; ++index, ++current) {
                if (current->unk7C == handleId) {
                    lbl_805A0164 = current;
                    work = current;
                    goto workFound;
                }
            }
        }
    }
    work = 0;
workFound:
    if (work) {
        end__12ecEffectWorkFbb(reinterpret_cast<Record*>(work), immediate, release);
    }
}

void ecMgr::killEffectGroup(u32 group, u32 mask, bool immediate, bool release, int effectKind) {
    if (unk6C) {
        u32 index = unk70;
        ecEffectWork* work = &unk60[index];
        if (group & 0xFF000000) {
            mask |= 0xFF000000;
        }
        group &= mask;
        if (!effectKind) {
            for (; index <= unk74; ++index, ++work) {
                if (work->unk7C && group == (work->unk78 & mask)) {
                    work->end(immediate, release);
                }
            }
        } else {
            for (; index <= unk74; ++index, ++work) {
                if (work->unk7C && group == (work->unk78 & mask)) {
                    int currentEffect = (work->unk30->unk10 << 16) | (work->unk2C & 0xFFFF);
                    if (currentEffect == effectKind) {
                        work->end(immediate, release);
                    }
                }
            }
        }
    }
}

bool ecMgr::isExistEffect(u32 handleId) {
    ecEffectWork* work;
    if (handleId && unk6C) {
        if (lbl_805A0164 && lbl_805A0164->unk7C == handleId) {
            work = lbl_805A0164;
            goto workFound;
        } else {
            ecEffectWork* current = &unk60[unk70];
            for (u32 index = unk70; index <= unk74; ++index, ++current) {
                if (current->unk7C == handleId) {
                    lbl_805A0164 = current;
                    work = current;
                    goto workFound;
                }
            }
        }
    }
    work = 0;
workFound:
    return work != 0;
}

bool ecMgr::isExistEffectResource(u32 resourceId) {
    if (unk6C) {
        u32 index = unk70;
        ecEffectWork* work = &unk60[index];
        for (; index <= unk74; ++index, ++work) {
            if (work->unk7C && work->unk30->unk10 == resourceId) {
                return true;
            }
        }
    }
    return false;
}

void ecMgr::setSlowRate(u32 handleId, u32 rate) {
    ecEffectWork* work;
    if (handleId && unk6C) {
        if (lbl_805A0164 && lbl_805A0164->unk7C == handleId) {
            work = lbl_805A0164;
            goto workFound;
        } else {
            ecEffectWork* current = &unk60[unk70];
            for (u32 index = unk70; index <= unk74; ++index, ++current) {
                if (current->unk7C == handleId) {
                    lbl_805A0164 = current;
                    work = current;
                    goto workFound;
                }
            }
        }
    }
    work = 0;
workFound:
    if (work) {
        work->set_slow_rate(rate);
    }
}

extern "C" void fn_800610BC(ecMgr* mgr, u32 group, u32 mask, u32 rate) {
    if (mgr->unk6C) {
        u32 index = mgr->unk70;
        ecEffectWork* work = &mgr->unk60[index];
        if (group & 0xFF000000) {
            mask |= 0xFF000000;
        }
        group &= mask;
        for (; index <= mgr->unk74; ++index, ++work) {
            if (work->unk7C && group == (work->unk78 & mask)) {
                work->set_slow_rate(rate);
            }
        }
    }
}

struct TraceResourceIds { u32 v[134]; };
struct TraceTextureNames { const char* v[134]; };

// Each weapon trace uses a texture from the corresponding effect resource.
static const TraceResourceIds s_traceResourceIds = {
    3, 3, 24, 35, 33, 0, 0, 0, 18, 24,
    34, 36, 36, 203, 203, 203, 203, 222, 222, 222,
    214, 177, 165, 178, 18, 18, 18, 18, 214, 214,
    214, 177, 165, 165, 178, 147, 147, 225, 225, 225,
    240, 240, 240, 195, 195, 195, 194, 194, 194, 189,
    189, 189, 188, 188, 188, 186, 186, 186, 193, 193,
    193, 174, 174, 174, 172, 172, 172, 166, 166, 166,
    160, 160, 160, 175, 175, 175, 198, 198, 198, 185,
    185, 185, 185, 185, 185, 185, 185, 185, 185, 191,
    191, 191, 191, 191, 191, 191, 191, 191, 191, 190,
    190, 190, 190, 190, 190, 190, 190, 190, 190, 192,
    192, 192, 192, 192, 192, 192, 192, 192, 192, 178,
    178, 178, 178, 42, 42, 253, 253, 263, 295, 282,
    293, 293, 276, 0,
};

static const TraceTextureNames s_traceTextureNames = {
    "TexLinkSwordTrace", "TexLinkArrowTrace", "TexPitSwordTrace",
    "TexIkeSwordTrace", "TexDededeHammerTrace", "TexCommonHammerTrace",
    "TexCommonSwoadTrace", "TexCommonBeamswoadTrace", "TexMarthSwoadTrace",
    "TexPitArrowTrace", "TexLucarioShinsokuTrace", "TexRobotBeamSTrace",
    "TexRobotBeamLTrace", "TexCyborgEye01_ADD", "TexCyborgSword01_ADD",
    "TexCyborgSword01_MOD", "TexCyborgSword02_ADD", "TexSakiGun01_ADD",
    "TexSakiSword01_ADD", "TexSakiSword02_ADD", "eff_assi_MA_Lin_ZANZOU01_ADD",
    "eff_enem_MA_Arman_ZANZOU01_ADD", "eff_enem_MA_Kokkon_ZANZOU01_ADD", "eff_enem_MA_e063_ZANZOU01_ADD",
    "TexMarthCombiHi", "TexMarthCombiMid", "TexMarthCombiLow",
    "TexMarthShieldBreaker", "eff_assi_MA_Lin_ZANZOU02_ADD", "eff_assi_MA_Lin_ZANZOU03_MOD",
    "eff_assi_MA_Lin_ZANZOU04_MOD", "eff_enem_MA_Arman_ZANZOU02_MOD", "eff_enem_MA_Kokkon_ZANZOU02_ADD",
    "eff_enem_MA_Kokkon_ZANZOU03_MOD", "eff_enem_MA_e063_ZANZOU02_MOD", "eff_enem_MA_Gyraan_ZANZOU01_ADD",
    "eff_enem_MA_Gyraan_ZANZOU02_MOD", "eff_fin_MI_donkey_zanzo01", "eff_fin_MI_donkey_zanzo02",
    "eff_fin_MI_donkey_zanzo03", "eff_fin_MI_marth_zanzo01", "eff_fin_MI_marth_zanzo02",
    "eff_fin_MI_marth_zanzo03", "eff_enem_MI_crazyhand_zanzo01", "eff_enem_MI_crazyhand_zanzo02",
    "eff_enem_MI_crazyhand_zanzo03", "eff_enem_MI_masterhand_zanzo01", "eff_enem_MI_masterhand_zanzo02",
    "eff_enem_MI_masterhand_zanzo03", "eff_enem_MI_galleom_zanzo01", "eff_enem_MI_galleom_zanzo02",
    "eff_enem_MI_galleom_zanzo03", "eff_enem_MI_porky_zanzo01", "eff_enem_MI_porky_zanzo02",
    "eff_enem_MI_porky_zanzo03", "eff_enem_MI_rayquaza_zanzo01", "eff_enem_MI_rayquaza_zanzo02",
    "eff_enem_MI_rayquaza_zanzo03", "eff_enem_MI_taboo_zanzo01", "eff_enem_MI_taboo_zanzo02",
    "eff_enem_MI_taboo_zanzo03", "eff_enem_MI_cataguard_zanzo01", "eff_enem_MI_cataguard_zanzo02",
    "eff_enem_MI_cataguard_zanzo03", "eff_enem_MI_cymal_zanzo01", "eff_enem_MI_cymal_zanzo02",
    "eff_enem_MI_cymal_zanzo03", "eff_enem_MI_jdus_zanzo01", "eff_enem_MI_jdus_zanzo02",
    "eff_enem_MI_jdus_zanzo03", "eff_enem_MI_pacci_zanzo01", "eff_enem_MI_pacci_zanzo02",
    "eff_enem_MI_pacci_zanzo03", "eff_enem_MI_siralamos_zanzo01", "eff_enem_MI_siralamos_zanzo02",
    "eff_enem_MI_siralamos_zanzo03", "eff_assi_MI_goroh_zanzo01", "eff_assi_MI_goroh_zanzo02",
    "eff_assi_MI_goroh_zanzo03", "eff_enem_MA_Bosspackun_ZANZOU01_ADD", "eff_enem_MA_Bosspackun_ZANZOU02_ADD",
    "eff_enem_MA_Bosspackun_ZANZOU03_ADD", "eff_enem_MA_Bosspackun_ZANZOU04_ADD", "eff_enem_MA_Bosspackun_ZANZOU05_ADD",
    "eff_enem_MA_Bosspackun_ZANZOU06_MOD", "eff_enem_MA_Bosspackun_ZANZOU07_MOD", "eff_enem_MA_Bosspackun_ZANZOU08_MOD",
    "eff_enem_MA_Bosspackun_ZANZOU09_MOD", "eff_enem_MA_Bosspackun_ZANZOU10_MOD", "eff_enem_MA_Duon_ZANZOU01_ADD",
    "eff_enem_MA_Duon_ZANZOU02_ADD", "eff_enem_MA_Duon_ZANZOU03_ADD", "eff_enem_MA_Duon_ZANZOU04_ADD",
    "eff_enem_MA_Duon_ZANZOU05_ADD", "eff_enem_MA_Duon_ZANZOU06_MOD", "eff_enem_MA_Duon_ZANZOU07_MOD",
    "eff_enem_MA_Duon_ZANZOU08_MOD", "eff_enem_MA_Duon_ZANZOU09_MOD", "eff_enem_MA_Duon_ZANZOU10_MOD",
    "eff_enem_MA_Ridley_ZANZOU01_ADD", "eff_enem_MA_Ridley_ZANZOU02_ADD", "eff_enem_MA_Ridley_ZANZOU03_ADD",
    "eff_enem_MA_Ridley_ZANZOU04_ADD", "eff_enem_MA_Ridley_ZANZOU05_ADD", "eff_enem_MA_Ridley_ZANZOU06_MOD",
    "eff_enem_MA_Ridley_ZANZOU07_MOD", "eff_enem_MA_Ridley_ZANZOU08_MOD", "eff_enem_MA_Ridley_ZANZOU09_MOD",
    "eff_enem_MA_Ridley_ZANZOU10_MOD", "eff_enem_MA_Metaridley_ZANZOU01_ADD", "eff_enem_MA_Metaridley_ZANZOU02_ADD",
    "eff_enem_MA_Metaridley_ZANZOU03_ADD", "eff_enem_MA_Metaridley_ZANZOU04_ADD", "eff_enem_MA_Metaridley_ZANZOU05_ADD",
    "eff_enem_MA_Metaridley_ZANZOU06_MOD", "eff_enem_MA_Metaridley_ZANZOU07_MOD", "eff_enem_MA_Metaridley_ZANZOU08_MOD",
    "eff_enem_MA_Metaridley_ZANZOU09_MOD", "eff_enem_MA_Metaridley_ZANZOU10_MOD", "eff_enem_MA_e063_ZANZOU03_ADD",
    "eff_enem_MA_e063_ZANZOU04_ADD", "eff_enem_MA_e063_ZANZOU05_ADD", "eff_enem_MA_e063_ZANZOU06_MOD",
    "TexToonlinkSwordTrace", "TexToonlinkArrowTrace", "TexFinIkeSwoadTraceA",
    "TexFinIkeSwoadTraceB", "TexKbLinkArrowTrace", "TexKbToonlinkArrowTrace",
    "TexKbPitArrowTrace", "TexKbRobotBeamSTrace", "TexKbRobotBeamLTrace",
    "TexKbMarthShieldBreaker", "TexCommonTraceTest",
};

namespace jj_80061160 {
struct Entry {
    u32 active;
    u8 pad04[4];
    void* p8;
    u8 pad0C[4];
    u32 id;
    u8 pad14[4];
};

struct Owner {
    u8 pad00[0x58];
    Entry* entries;
    u32 count;
    u8 pad60[0x21];
    u8 kind;
    u8 pad82[2];
    u32 slot[4];
};

static inline Entry* findEntry(Owner* self, u32 id) {
    for (u32 i = 0; i < self->count; i++) {
        if (self->entries[i].active && self->entries[i].id == id)
            return &self->entries[i];
    }
    return 0;
}

extern "C" {
extern "C" void* g_GameGlobal;
u32 isJustGameFrame__10GameGlobalCFv(void* p);
void* GetResTex__Q34nw4r3g3d7ResFileCFPCc(void* a, const char* b);

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
void fn_80061160(Owner* self, u32 a1, s32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u8 a7, f32 f) {
    TraceResourceIds ids = s_traceResourceIds;
    TraceTextureNames names = s_traceTextureNames;

    if (a2 >= 1) {
        u32 idx = a2 - 1;
        if (idx < 0x86) {
            Entry* found = findEntry(self, ids.v[idx]);
            if (found) {
                u32 sp10 = (u32)GetResTex__Q34nw4r3g3d7ResFileCFPCc(found->p8, names.v[idx]);
                u32* pSp10 = &sp10;
                if (sp10 != 0) {
                    u32 flag = 0;
                    if (a2 >= 0x55 && a2 <= 0x59) {
                        flag = 1;
                    } else if (a2 >= 0x5F && a2 <= 0x63) {
                        flag = 1;
                    } else if (a2 >= 0x69 && a2 <= 0x6D) {
                        flag = 1;
                    } else if (a2 >= 0x73 && a2 <= 0x77) {
                        flag = 1;
                    } else {
                        switch (a2) {
                        case 0xA:
                        case 0xB:
                        case 0x10:
                        case 0x1E:
                        case 0x1F:
                        case 0x20:
                        case 0x22:
                        case 0x23:
                        case 0x25:
                        case 0x28:
                        case 0x2B:
                        case 0x2E:
                        case 0x31:
                        case 0x34:
                        case 0x37:
                        case 0x3A:
                        case 0x3D:
                        case 0x40:
                        case 0x43:
                        case 0x46:
                        case 0x49:
                        case 0x4C:
                        case 0x4F:
                        case 0x7B:
                        case 0x82:
                            flag = 1;
                            break;
                        }
                    }
                    ((ecTraceMgr*)((u8*)self + 0x98))->start(a1, (u32)pSp10, a3, a4, a5, self->slot[self->kind], a6, a7, flag, f);
                    return;
                }
            }
        }
    }
    isJustGameFrame__10GameGlobalCFv(g_GameGlobal);
    ((ecTraceMgr*)((u8*)self + 0x98))->start(a1, a3, a4, a5, self->slot[self->kind], a6, a7, 0, f);
}
}
}

namespace jj_800613B8 {

extern "C" unsigned char TYPE_NAME__Q34nw4r3g3d12ScnMdlSimple[0x18];
extern "C" unsigned char TYPE_NAME__Q34nw4r3g3d12ScnMdlExpand[0x18];
extern "C" void GetMtx__Q34nw4r3g3d6ScnObjCFQ44nw4r3g3d6ScnObj13ScnObjMtxTypePQ34nw4r4math5MTX34(nw4r::g3d::ScnMdlSimple* self, u32 arg1, Matrix* arg2);
extern "C" void GetScnMtxPos__Q34nw4r3g3d12ScnMdlSimpleCFPQ34nw4r4math5MTX34Q44nw4r3g3d6ScnObj13ScnObjMtxTypeUl(const nw4r::g3d::ScnMdlSimple* self, Matrix* out, u32 type, u32 arg3);

class VtblProbe {
public:
    virtual bool f0(void* a, void* b);
};

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
extern "C" void fn_800613B8(Matrix* arg0, nw4r::g3d::ScnMdlSimple* arg1, u32 arg2, Vec3f* arg3, Vec3f* arg4, Vec3f* arg5) {
    Matrix sp10(true);
    sp10.setSRT(*arg3, *arg4, *arg5);

    bool ok = false;
    if (arg1 != NULL) {
        void* spC = TYPE_NAME__Q34nw4r3g3d12ScnMdlSimple;
        if (((VtblProbe*)arg1)->f0(&spC, TYPE_NAME__Q34nw4r3g3d12ScnMdlSimple)) {
            ok = true;
        }
    }
    nw4r::g3d::ScnMdlSimple* sel = ok ? arg1 : NULL;
    if (sel != NULL) {
        GetScnMtxPos__Q34nw4r3g3d12ScnMdlSimpleCFPQ34nw4r4math5MTX34Q44nw4r3g3d6ScnObj13ScnObjMtxTypeUl(sel, arg0, 1, arg2);
    } else {
        bool ok2 = false;
        if (arg1 != NULL) {
            void* sp8 = TYPE_NAME__Q34nw4r3g3d12ScnMdlExpand;
            if (((VtblProbe*)arg1)->f0(&sp8, TYPE_NAME__Q34nw4r3g3d12ScnMdlExpand)) {
                ok2 = true;
            }
        }
        nw4r::g3d::ScnMdlSimple* sel2 = ok2 ? arg1 : NULL;
        if (sel2 != NULL) {
            GetScnMtxPos__Q34nw4r3g3d12ScnMdlSimpleCFPQ34nw4r4math5MTX34Q44nw4r3g3d6ScnObj13ScnObjMtxTypeUl(*(nw4r::g3d::ScnMdlSimple**)((char*)sel2 + 0xE8), arg0, 1, arg2);
        } else {
            GetMtx__Q34nw4r3g3d6ScnObjCFQ44nw4r3g3d6ScnObj13ScnObjMtxTypePQ34nw4r4math5MTX34(arg1, 1, arg0);
        }
    }
    arg0->mul(&sp10, arg0);
}
}

// Empty static initializer retained in the original constructor list.
extern "C" void fn_80061510(void) {}

__declspec(section ".ctors") extern void* const fn_80061510_ctor = (void*)fn_80061510;
