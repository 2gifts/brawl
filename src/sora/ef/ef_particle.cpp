#define MT_VEC3F_MUL_INLINE
#define MT_VEC3F_SUB_FRESH_REGS
#define MT_VEC3F_ADD_FRESH_REGS
#include <ef/ef_manager.h>
#include <ef/ef_particle.h>
#include <gm/gm_global.h>
#include <math.h>
#include <sr/sr_common.h>
#include <string.h>
#include <types.h>

using namespace nw4r::ef;

extern "C" Emitter* fn_801643C8(const Effect* effect);

void* lbl_805A0118[2];
void* lbl_805A0120[2];
efParticle::EmitterBackup* lbl_805A0128;
efParticle::EmitterBackup* lbl_805A012C;
// HYPOTHESIS: the particle blend source and destination records (set with lbl_805A0128 / lbl_805A012C).
efParticle::ParticleBackup* lbl_805A0130;
efParticle::ParticleBackup* lbl_805A0134;
float lbl_805A0138[2] = { 0.0f, 0.0f };

void efParticle::setSlowParam(void* p1, void* p2, void* p3, void* p4) {
    lbl_805A0118[0] = p1;
    lbl_805A0118[1] = p2;
    lbl_805A0120[0] = p3;
    lbl_805A0120[1] = p4;
}

efParticle* efParticle::create(const char* name, u8 group) {
    return new (Heaps::Effect) efParticle(name, group);
}

efParticle::efParticle(const char* name, u8 group) : efEffect(name, group) {
    unk54_b7 = false;
    unk54_b6 = false;
    unk54_b5 = false;
    unk54_b4 = false;
    unk54_b3 = false;
    unk55 = 0;
    unk58 = 0;
    unk5C = 0.0f;
    unk54_b6 = true;
    if (g_GameGlobal->isJustGameFrame()) {
        float frame = g_GameGlobal->getGameFrame();
        m_frame = frame - (float)floor(frame);
    }
    if (strcmp(name, "PtcFinIkeCutFire") == 0) {
        unk54_b3 = true;
        efManager::getInstance()->unk138++;
    }
}

efParticle::~efParticle() {
    if (m_handle.IsValid()) {
        Effect* effect;
        EffectSystem* system = EffectSystem::GetInstance();
        if (unk54_b3 == true) {
            efManager* manager = efManager::getInstance();
            if (manager->unk138 > 0) {
                manager->unk138--;
            }
        }
        effect = static_cast<Effect*>(m_handle.GetPtr());
        effect->RetireParticleAll();
        effect->RetireEmitterAll();
        system->RetireEffect(effect);
        HandleBase empty;
        m_handle = empty;
    }
}

void efParticle::endCallback() {
    if (m_handle.IsValid()) {
        Effect* effect = static_cast<Effect*>(m_handle.GetPtr());
        if (effect->GetNumEmitter()) {
            effect->RetireEmitterAll();
        }
    }
}

bool efParticle::isAlive() {
    bool alive = false;
    if (m_handle.IsValid()) {
        Effect* effect = static_cast<Effect*>(m_handle.GetPtr());
        u16 num = effect->GetNumEmitter();
        for (u16 i = 0; i < num; i++) {
            if (effect->GetEmitter(i)->mLifeStatus == 1) {
                alive = true;
                break;
            }
        }
        if (!alive) {
            efParticleCounter counter;
            if (counter.count(effect)) {
                alive = true;
            }
        }
    }
    return alive;
}

void efParticle::stopEmitter() {
    if (m_handle.IsValid()) {
        if (getState() == 4) {
            m_state = 2;
        }
        static_cast<Effect*>(m_handle.GetPtr())->RetireEmitterAll();
    }
}

// The blend callbacks read the backup buffers that setSlowParam gave; the pair in use alternates every step.

void efParticle::updateRootMatrix() {
    Effect* effect = static_cast<Effect*>(m_handle.GetPtr());
    if (fn_801643C8(effect) == NULL) {
        m_state = 3;
        if (unk54_b7) {
            end();
        }
    } else {
        Matrix mtx(true);
        getWorldMatrix(&mtx);
        effect->SetRootMtx(mtx);
    }
}

inline void efParticle::useBackupBuffers() {
    if (!(unk55 & 1)) {
        lbl_805A0128 = static_cast<EmitterBackup*>(lbl_805A0118[0]);
        lbl_805A012C = static_cast<EmitterBackup*>(lbl_805A0118[1]);
        lbl_805A0130 = static_cast<ParticleBackup*>(lbl_805A0120[0]);
        lbl_805A0134 = static_cast<ParticleBackup*>(lbl_805A0120[1]);
    } else {
        lbl_805A0128 = static_cast<EmitterBackup*>(lbl_805A0118[1]);
        lbl_805A012C = static_cast<EmitterBackup*>(lbl_805A0118[0]);
        lbl_805A0130 = static_cast<ParticleBackup*>(lbl_805A0120[1]);
        lbl_805A0134 = static_cast<ParticleBackup*>(lbl_805A0120[0]);
    }
    unk54_b4 = false;
}

// Keeps the emitters and particles of the effect as they are now, to blend towards.
inline void efParticle::backup() {
    Effect* effect = static_cast<Effect*>(m_handle.GetPtr());
    if (unk54_b4) {
        useBackupBuffers();
    }
    effect->ForeachEmitter(foreachEmitterBackup, 2, true);
    effect->ForeachParticleManager(foreachParticleManager, 2, true);
}

void efParticle::update(float frames) {
    if (unk54_b6) {
        Effect* created = EffectSystem::GetInstance()->CreateEffect(m_name, 0, 0);
        if (created != NULL) {
            m_handle = created;
        }
        unk54_b6 = false;
    }
    if (m_handle.IsValid()) {
        Effect* effect = static_cast<Effect*>(m_handle.GetPtr());
        if (fn_801643C8(effect) == NULL) {
            m_state = 3;
            if (unk54_b7) {
                end();
            }
        } else {
            Matrix mtx(true);
            getWorldMatrix(&mtx);
            effect->SetRootMtx(mtx);
        }
        float frame = floorf(m_nextFrame);
        if (frame < m_nextFrame) {
            unk54_b5 = true;
            float prev = frame;
            frame = 1.0f + frame;
            unk5C = m_nextFrame - prev;
        } else {
            unk54_b5 = false;
            unk5C = 1.0f;
        }
        int count = static_cast<int>(frame) - unk58;
        if (count < 1) {
            return;
        }
        useBackupBuffers();
        if (count > 1) {
            for (u32 i = 0; i < count - 1; i++) {
                effect->Calc(false);
            }
            unk55 = (unk55 ^ 1) & 1;
            unk54_b4 = true;
            backup();
        }
        effect->Calc(false);
        unk58 += count;
        unk55 = (unk55 ^ 1) & 1;
        unk54_b4 = true;
        backup();
    } else {
        m_state = 3;
        if (unk54_b7) {
            end();
        }
    }
}

void efParticle::render() {
    if ((m_state == 2 || m_state == 4) && m_handle.IsValid()) {
        // HYPOTHESIS: the two matrices and draw parameters starting at 0x84 form the manager's DrawInfo.
        const DrawInfo& info = reinterpret_cast<const DrawInfo&>(efManager::getInstance()->unk40.unk84);
        useBackupBuffers();
        // BYTES: merging the two Draw calls changes the branches around the blend pass.
        if (unk54_b5) {
            float blend = unk5C;
            Effect* effect = static_cast<Effect*>(m_handle.GetPtr());
            lbl_805A0138[0] = blend;
            if (unk54_b4) {
                useBackupBuffers();
            }
            effect->ForeachEmitter(foreachEmitterBlend, 0, false);
            effect->ForeachParticleManager(foreachParticleManager, 0, true);
            static_cast<Effect*>(m_handle.GetPtr())->Draw(info);
        } else {
            static_cast<Effect*>(m_handle.GetPtr())->Draw(info);
        }
        Effect* effect = static_cast<Effect*>(m_handle.GetPtr());
        if (unk54_b4) {
            useBackupBuffers();
        }
        effect->ForeachEmitter(foreachEmitterRestore, 1, true);
        effect->ForeachParticleManager(foreachParticleManager, 1, true);
    }
}

void efParticle::foreachEmitterBlend(void* emitter, u32 param) {
    Emitter* em = static_cast<Emitter*>(emitter);
    EmitterBackup* src = &lbl_805A0128[static_cast<u16>(em->mObjectID)];
    EmitterBackup* dst = &lbl_805A012C[static_cast<u16>(em->mObjectID)];
    float t = lbl_805A0138[0];
    if (em->unkE4 == 1) {
        em->unk20 |= 2;
    } else {
        em->mTranslate = src->m_trans + (dst->m_trans - src->m_trans) * t;
        em->mRotate = src->m_rot + (dst->m_rot - src->m_rot) * t;
        em->mScale = src->m_scale + (dst->m_scale - src->m_scale) * t;
        em->SetMtxDirty();
    }
}

void efParticle::foreachEmitterBackup(void* emitter, u32 param) {
    Emitter* em = static_cast<Emitter*>(emitter);
    EmitterBackup* backup = &lbl_805A012C[static_cast<u16>(em->mObjectID)];
    backup->unk24 = em->unk20;
    backup->m_trans = em->mTranslate;
    backup->m_rot = em->mRotate;
    backup->m_scale = em->mScale;
}

void efParticle::foreachEmitterRestore(void* emitter, u32 param) {
    Emitter* em = static_cast<Emitter*>(emitter);
    EmitterBackup* backup = &lbl_805A012C[static_cast<u16>(em->mObjectID)];
    em->unk20 = backup->unk24;
    em->mTranslate = backup->m_trans;
    em->mRotate = backup->m_rot;
    em->mScale = backup->m_scale;
    em->SetMtxDirty();
}

// Moves a particle towards its backed-up position by the blend rate, between the two position buffers.
static inline void blendParticle(Particle* particle) {
    efParticle::ParticleBackup* src = &lbl_805A0130[static_cast<u16>(particle->mObjectID)];
    efParticle::ParticleBackup* dst = &lbl_805A0134[static_cast<u16>(particle->mObjectID)];
    float t = lbl_805A0138[0];
    if (particle->unkDC == 1) {
        particle->unk30 = 0.0f;
    } else {
        particle->mTranslate = src->m_trans + (dst->m_trans - src->m_trans) * t;
    }
}

// Blends (param 0), restores (1) or backs up (other) the position of every particle of a particle manager, as the
// foreachEmitter callbacks above do for the emitters.
void efParticle::foreachParticleManager(void* particleManager, u32 param) {
    nw4r::ut::List* list = &static_cast<ParticleManager*>(particleManager)->mParticleList;
    if (param == 0) {
        for (Particle* particle = static_cast<Particle*>(nw4r::ut::List_GetNext(list, NULL)); particle != NULL;
             particle = static_cast<Particle*>(nw4r::ut::List_GetNext(list, particle))) {
            blendParticle(particle);
        }
    } else if (param == 1) {
        for (Particle* particle = static_cast<Particle*>(nw4r::ut::List_GetNext(list, NULL)); particle != NULL;
             particle = static_cast<Particle*>(nw4r::ut::List_GetNext(list, particle))) {
            ParticleBackup* backup = &lbl_805A0134[static_cast<u16>(particle->mObjectID)];
            particle->mTranslate = backup->m_trans;
            particle->unk30 = backup->unkC;
        }
    } else {
        for (Particle* particle = static_cast<Particle*>(nw4r::ut::List_GetNext(list, NULL)); particle != NULL;
             particle = static_cast<Particle*>(nw4r::ut::List_GetNext(list, particle))) {
            ParticleBackup* backup = &lbl_805A0134[static_cast<u16>(particle->mObjectID)];
            backup->m_trans = particle->mTranslate;
            backup->unkC = particle->unk30;
        }
    }
}

void efParticleCounter::foreachPM(void* particleManager, u32 counter) {
    reinterpret_cast<efParticleCounter*>(counter)->m_count +=
        static_cast<ParticleManager*>(particleManager)->mParticleList.numObjects;
}

u32 efParticleCounter::count(Effect* effect) {
    m_count = 0;
    effect->ForeachParticleManager(foreachPM, reinterpret_cast<u32>(this), true);
    return m_count;
}
