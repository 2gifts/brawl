#define GR_MADEIN_NAMED_FLAGS // the shared stage header sets the hit category through the single flag bits
#include <gr/gr_gimmick.h>
#include <gr/gr_madein.h>
#include <memory.h>
#include <mt/mt_prng.h>
#include <snd/snd_id.h>
#include <types.h>

#include <st_newpork/st_newpork.h>

// Footsteps of the Ultimate Chimera: sound slot 2 / 3 (the two step sounds) at the given frame of its walk animation.
struct stNewporkStep {
    int m_slot;
    float m_frame;
    int m_unk;
};
static stNewporkStep sStepsA[26] = {
    {2, 29.0f, 0},  {3, 62.0f, 0},  {2, 73.0f, 0},  {3, 106.0f, 0}, {2, 152.0f, 0}, {3, 186.0f, 0}, {2, 211.0f, 0},
    {3, 242.0f, 0}, {2, 287.0f, 0}, {3, 341.0f, 0}, {2, 382.0f, 0}, {3, 414.0f, 0}, {2, 455.0f, 0}, {3, 483.0f, 0},
    {2, 520.0f, 0}, {3, 553.0f, 0}, {2, 557.0f, 0}, {3, 606.0f, 0}, {2, 630.0f, 0}, {3, 662.0f, 0}, {2, 697.0f, 0},
    {3, 721.0f, 0}, {2, 743.0f, 0}, {3, 788.0f, 0}, {2, 812.0f, 0}, {3, 837.0f, 0},
};
static stNewporkStep sStepsB[34] = {
    {2, 31.0f, 0},  {3, 61.0f, 0},  {2, 93.0f, 0},   {3, 119.0f, 0},  {2, 161.0f, 0},  {3, 183.0f, 0},
    {2, 210.0f, 0}, {3, 250.0f, 0}, {2, 279.0f, 0},  {3, 303.0f, 0},  {2, 331.0f, 0},  {3, 362.0f, 0},
    {2, 391.0f, 0}, {3, 420.0f, 0}, {2, 470.0f, 0},  {3, 483.0f, 0},  {2, 511.0f, 0},  {3, 540.0f, 0},
    {2, 572.0f, 0}, {3, 600.0f, 0}, {2, 633.0f, 0},  {3, 660.0f, 0},  {2, 692.0f, 0},  {3, 722.0f, 0},
    {2, 750.0f, 0}, {3, 783.0f, 0}, {2, 813.0f, 0},  {3, 841.0f, 0},  {2, 895.0f, 0},  {3, 932.0f, 0},
    {2, 962.0f, 0}, {3, 992.0f, 0}, {2, 1024.0f, 0}, {3, 1051.0f, 0},
};
static stNewporkStep sStepsC[2] = {
    {2, 7.0f, 0},
    {3, 40.0f, 0},
};
static stNewporkStep sStepsD[36] = {
    {2, 31.0f, 0},  {3, 61.0f, 0},  {2, 93.0f, 0},   {3, 121.0f, 0},  {2, 160.0f, 0},  {3, 192.0f, 0},
    {2, 214.0f, 0}, {3, 245.0f, 0}, {2, 271.0f, 0},  {3, 302.0f, 0},  {2, 332.0f, 0},  {3, 361.0f, 0},
    {2, 393.0f, 0}, {3, 423.0f, 0}, {2, 452.0f, 0},  {3, 483.0f, 0},  {2, 512.0f, 0},  {3, 550.0f, 0},
    {2, 571.0f, 0}, {3, 602.0f, 0}, {2, 633.0f, 0},  {3, 661.0f, 0},  {2, 691.0f, 0},  {3, 722.0f, 0},
    {2, 752.0f, 0}, {3, 784.0f, 0}, {2, 812.0f, 0},  {3, 848.0f, 0},  {2, 873.0f, 0},  {3, 905.0f, 0},
    {2, 930.0f, 0}, {3, 966.0f, 0}, {2, 992.0f, 0},  {3, 1023.0f, 0}, {2, 1053.0f, 0}, {3, 1078.0f, 0},
};

grNewpork* grNewpork::create(int mdlIndex, const char* tgtNodeName, const char* taskName) {
    grNewpork* ground = new (Heaps::StageInstance) grNewpork(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
        ground->m_heapType = Heaps::StageInstance;
        ground->makeCalcuCallback(1, Heaps::StageInstance);
        ground->setCalcuCallbackRoot(7);
    }
    return ground;
}

grNewpork::~grNewpork() { }

void grNewpork::thisIsUltimateChimera(float size, Vec3f* offset, u32 nodeIndex, bool withSounds) {
    setAttack(size, offset);
    m_attackInfo->m_preset = Attack_Overwrite;
    createAttackPointNormal(getOverwriteAttackData());
    getOverwriteAttackData()->m_power = 100;
    getOverwriteAttackData()->m_reactionEffect = 50;
    getOverwriteAttackData()->m_reactionFix = 0;
    getOverwriteAttackData()->m_reactionAdd = 70;
    getOverwriteAttackData()->m_hitStopFrame = 2.0f;
    getOverwriteAttackData()->m_nodeIndex = nodeIndex;
    getOverwriteAttackData()->m_shapeType = soCollision::Shape_Sphere;
    getOverwriteAttackData()->m_attribute = soCollisionAttackData::Attribute_Cutup;
    getOverwriteAttackData()->m_soundLevel = soCollisionAttackData::Sound_Level_Large;
    getOverwriteAttackData()->m_soundAttribute = soCollisionAttackData::Sound_Attribute_Cutup;
    getOverwriteAttackData()->m_isShieldable = false;
    setSleepAttack(true);
    if (withSounds) {
        createSoundWork(7, 1);
        setGimmickSoundID(0, snd_se_stage_Newpork_chimera_piki, 0);
        setGimmickSoundID(1, snd_se_stage_Newpork_chimera_screem, 0);
        setGimmickSoundID(2, snd_se_stage_Newpork_chimera_step_01, 0);
        setGimmickSoundID(3, snd_se_stage_Newpork_chimera_step_02, 0);
        setGimmickSoundID(4, snd_se_stage_Newpork_chimera_attack, 0);
        setGimmickSoundID(5, snd_se_stage_Newpork_enter, 0);
        setGimmickSoundID(6, snd_se_stage_Newpork_vanish, 0);
        createSeSeqWork(4);
        registSeSeq(0, reinterpret_cast<SeSeq*>(sStepsA), 26);
        registSeSeq(1, reinterpret_cast<SeSeq*>(sStepsB), 34);
        registSeSeq(2, reinterpret_cast<SeSeq*>(sStepsD), 36);
        registSeSeq(3, reinterpret_cast<SeSeq*>(sStepsC), 2);
    }
}

void grNewpork::seEntryUltimateChimera() {
    startGimmickSE(5);
}

void grNewpork::seVanishUltimateChimera() {
    startGimmickSE(6);
}

void grNewpork::seScreemUltimateChimera() {
    startGimmickSE(1);
}

void grNewpork::seAttackUltimateChimera() {
    startGimmickSE(4);
}

void grNewpork::seAttackStopUltimateChimera() {
    stopGimmickSE(4);
}

void grNewpork::thisIsKowareita() {
    createSoundWork(4, 1);
    setGimmickSoundID(0, snd_se_stage_Newpork_boad_hit_01, 0);
    setGimmickSoundID(1, snd_se_stage_Newpork_boad_hit_02, 0);
    setGimmickSoundID(2, snd_se_stage_Newpork_boad_sand, 0);
    setGimmickSoundID(3, snd_se_stage_Newpork_boad_break, 0);
}

void grNewpork::seHitKowareita() {
    startGimmickSE(randi(0xFF) & 1);
}

void grNewpork::seSandKowareita() {
    startGimmickSE(2);
}

void grNewpork::seBreakKowareita() {
    startGimmickSE(3);
}

void grNewpork::thisIsLimousine() {
    createSoundWork(1, 1);
    setGimmickSoundID(0, snd_se_stage_Newpork_limousin, 0);
}

void grNewpork::seMoveLimousine() {
    startGimmickSE(0);
}

void grNewpork::seMoveLimousineStop() {
    stopGimmickSE(0);
}
