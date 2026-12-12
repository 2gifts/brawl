#include <ai/ai_enemy.h>
#include <ai/ai_input.h>
#include <ai/ai_param.h>
#include <ai/ai_stat.h>
#include <ai/ai_weapon.h>
#include <ft/fighter.h>
#include <math.h>
#include <gf/gf_memory_util.h>
#include <mt/mt_common.h>

static inline float aiLengthOf(float lengthSq) {
    float length;
    if ((float)fabs(lengthSq) <= 1.17549435e-38f) {
        length = 0.0f;
    } else {
        length = lengthSq * rsqrtf(lengthSq);
    }
    return length;
}


// The AI's own classification of the common fighter statuses (0 = none), read by status kind into aiStat 0x1BA.
// HYPOTHESIS: the namespace follows the sora_melee map ("aistat__initUniqStatusTable", lower case, apart from aiStat);
// the data names are descriptive and the category values are not named yet.
namespace aistat {

u8 s_uniqStatusTableReady;
u8 s_uniqStatusTable[NumUniqStatus];

void initUniqStatusTable() {
    gfMemFill(s_uniqStatusTable, 0, NumUniqStatus);
    s_uniqStatusTable[Fighter::Status::Wait] = 1;
    s_uniqStatusTable[Fighter::Status::Walk] = 1;
    s_uniqStatusTable[Fighter::Status::Squat] = 1;
    s_uniqStatusTable[Fighter::Status::Squat_Wait] = 1;
    s_uniqStatusTable[Fighter::Status::Ottoto] = 1;
    s_uniqStatusTable[Fighter::Status::Ottoto_Wait] = 1;
    s_uniqStatusTable[Fighter::Status::Landing_Light] = 1;
    s_uniqStatusTable[Fighter::Status::Item_Shoot_Wait] = 1;
    s_uniqStatusTable[Fighter::Status::Item_Shoot_Walk_F] = 1;
    s_uniqStatusTable[Fighter::Status::Item_Shoot_Walk_B] = 1;
    s_uniqStatusTable[Fighter::Status::Item_Lift_Wait] = 1;
    s_uniqStatusTable[Fighter::Status::Item_Lift_Walk] = 1;
    s_uniqStatusTable[Fighter::Status::Hammer_Wait] = 1;
    s_uniqStatusTable[Fighter::Status::Hammer_Walk] = 1;
    s_uniqStatusTable[Fighter::Status::Rebirth] = 1;
    s_uniqStatusTable[Fighter::Status::Turn] = 1;
    s_uniqStatusTable[Fighter::Status::Jump] = 2;
    s_uniqStatusTable[Fighter::Status::Jump_Aerial] = 2;
    s_uniqStatusTable[Fighter::Status::Fall] = 2;
    s_uniqStatusTable[Fighter::Status::Fall_Aerial] = 2;
    s_uniqStatusTable[Fighter::Status::Damage_Fall] = 2;
    s_uniqStatusTable[Fighter::Status::Warpstar_Jump] = 2;
    s_uniqStatusTable[Fighter::Status::Fly] = 2;
    s_uniqStatusTable[Fighter::Status::Dash] = 3;
    s_uniqStatusTable[Fighter::Status::Run] = 3;
    s_uniqStatusTable[Fighter::Status::Run_Brake] = 3;
    s_uniqStatusTable[Fighter::Status::Turn_Run] = 3;
    s_uniqStatusTable[Fighter::Status::Turn_Run_Brake] = 3;
    s_uniqStatusTable[Fighter::Status::Down] = 4;
    s_uniqStatusTable[Fighter::Status::Down_Wait] = 4;
    s_uniqStatusTable[Fighter::Status::Slip_Wait] = 4;
    s_uniqStatusTable[Fighter::Status::Damage] = 5;
    s_uniqStatusTable[Fighter::Status::Damage_Air] = 5;
    s_uniqStatusTable[Fighter::Status::Damage_Fly] = 5;
    s_uniqStatusTable[Fighter::Status::Damage_Fly_Roll] = 5;
    s_uniqStatusTable[Fighter::Status::Damage_Fly_Reflect_Lr] = 5;
    s_uniqStatusTable[Fighter::Status::Damage_Fly_Reflect_U] = 5;
    s_uniqStatusTable[Fighter::Status::Escape] = 24;
    s_uniqStatusTable[Fighter::Status::Escape_F] = 24;
    s_uniqStatusTable[Fighter::Status::Escape_B] = 24;
    s_uniqStatusTable[Fighter::Status::Cliff_Catch_Move] = 6;
    s_uniqStatusTable[Fighter::Status::Cliff_Catch] = 6;
    s_uniqStatusTable[Fighter::Status::Cliff_Wait] = 6;
    s_uniqStatusTable[Fighter::Status::Air_Lasso_Hang] = 6;
    s_uniqStatusTable[Fighter::Status::Cliff_Attack] = 7;
    s_uniqStatusTable[Fighter::Status::Cliff_Climb] = 7;
    s_uniqStatusTable[Fighter::Status::Cliff_Escape] = 7;
    s_uniqStatusTable[Fighter::Status::Cliff_Jump1] = 7;
    s_uniqStatusTable[Fighter::Status::Cliff_Jump2] = 7;
    s_uniqStatusTable[Fighter::Status::Cliff_Jump3] = 7;
    s_uniqStatusTable[Fighter::Status::Ladder_Wait] = 8;
    s_uniqStatusTable[Fighter::Status::FuraFura_Stand] = 9;
    s_uniqStatusTable[Fighter::Status::FuraFura] = 9;
    s_uniqStatusTable[Fighter::Status::Bind] = 9;
    s_uniqStatusTable[Fighter::Status::Shield_Break_Fly] = 9;
    s_uniqStatusTable[Fighter::Status::Shield_Break_Fall] = 9;
    s_uniqStatusTable[Fighter::Status::Shield_Break_Down] = 9;
    s_uniqStatusTable[Fighter::Status::Ice] = 9;
    s_uniqStatusTable[Fighter::Status::Bury] = 9;
    s_uniqStatusTable[Fighter::Status::Bury_Wait] = 9;
    s_uniqStatusTable[Fighter::Status::Clung_Diddy] = 9;
    s_uniqStatusTable[Fighter::Status::Clung_Damage_Diddy] = 9;
    s_uniqStatusTable[Fighter::Status::Swallowed] = 9;
    s_uniqStatusTable[Fighter::Status::Swallowed_Drink] = 9;
    s_uniqStatusTable[Fighter::Status::Swallowed_Capture] = 9;
    s_uniqStatusTable[Fighter::Status::Swallowed_Thrown_Star] = 9;
    s_uniqStatusTable[Fighter::Status::Swallowed_Thrown] = 9;
    s_uniqStatusTable[Fighter::Status::Swallowed_Canceled] = 9;
    s_uniqStatusTable[Fighter::Status::Bitten_Wario_Start] = 9;
    s_uniqStatusTable[Fighter::Status::Bitten_Wario] = 9;
    s_uniqStatusTable[Fighter::Status::Yoshi_Egg] = 9;
    s_uniqStatusTable[Fighter::Status::Capture_Pulled] = 9;
    s_uniqStatusTable[Fighter::Status::Capture_Wait] = 9;
    s_uniqStatusTable[Fighter::Status::Capture_Damage] = 9;
    s_uniqStatusTable[Fighter::Status::Capture_Jump] = 9;
    s_uniqStatusTable[Fighter::Status::Shouldered_Donkey] = 9;
    s_uniqStatusTable[Fighter::Status::Damage_Song_Start] = 9;
    s_uniqStatusTable[Fighter::Status::Damage_Song] = 9;
    s_uniqStatusTable[Fighter::Status::Capture_Pulled_Yoshi] = 9;
    s_uniqStatusTable[Fighter::Status::Capture_Wait_Yoshi] = 9;
    s_uniqStatusTable[Fighter::Status::Capture_Damage_Yoshi] = 9;
    s_uniqStatusTable[Fighter::Status::Capture_Masterhand] = 9;
    s_uniqStatusTable[Fighter::Status::Capture_Bucyulus] = 9;
    s_uniqStatusTable[Fighter::Status::Capture_Cut_Bucyulus] = 9;
    s_uniqStatusTable[Fighter::Status::Ike_Final_Damage_Fly] = 23;
    s_uniqStatusTable[Fighter::Status::Ike_Final_Damage] = 23;
    s_uniqStatusTable[Fighter::Status::Ike_Final_Damage_Fall] = 23;
    s_uniqStatusTable[Fighter::Status::Link_Final] = 23;
    s_uniqStatusTable[Fighter::Status::Metaknight_Final] = 23;
    s_uniqStatusTable[Fighter::Status::Kirby_Final_Damage_Fly] = 23;
    s_uniqStatusTable[Fighter::Status::Kirby_Final_Damage_Wait] = 23;
    s_uniqStatusTable[Fighter::Status::Capture_Gokulin] = 23;
    s_uniqStatusTable[Fighter::Status::Capture_Taboo] = 23;
    s_uniqStatusTable[Fighter::Status::Koopa_Dived] = 23;
    s_uniqStatusTable[Fighter::Status::Catch_Wait] = 10;
    s_uniqStatusTable[Fighter::Status::Catch_Attack] = 10;
    s_uniqStatusTable[Fighter::Status::Catch_Cut] = 11;
    s_uniqStatusTable[Fighter::Status::Throw] = 11;
    s_uniqStatusTable[Fighter::Status::Swim] = 12;
    s_uniqStatusTable[Fighter::Status::Swim_Wait] = 12;
    s_uniqStatusTable[Fighter::Status::Swim_End] = 12;
    s_uniqStatusTable[Fighter::Status::Swim_Turn] = 12;
    s_uniqStatusTable[Fighter::Status::Swim_Jump] = 12;
    s_uniqStatusTable[Fighter::Status::Swim_Drown] = 12;
    s_uniqStatusTable[Fighter::Status::Swim_Dive] = 12;
    s_uniqStatusTable[Fighter::Status::Swim_Rise] = 12;
    s_uniqStatusTable[Fighter::Status::Swim_Up] = 12;
    s_uniqStatusTable[Fighter::Status::Swim_Drown_Out] = 12;
    s_uniqStatusTable[Fighter::Status::Attach_Wall] = 13;
    s_uniqStatusTable[Fighter::Status::Attach_Wall_Wait] = 13;
    s_uniqStatusTable[Fighter::Status::Fall_Special] = 14;
    s_uniqStatusTable[Fighter::Status::Dragoon_Ride] = 15;
    s_uniqStatusTable[Fighter::Status::Glide] = 16;
    s_uniqStatusTable[Fighter::Status::Warpstar] = 17;
    s_uniqStatusTable[Fighter::Status::Attack] = 18;
    s_uniqStatusTable[Fighter::Status::Attack_100] = 18;
    s_uniqStatusTable[Fighter::Status::Attack_Dash] = 18;
    s_uniqStatusTable[Fighter::Status::Attack_S3] = 18;
    s_uniqStatusTable[Fighter::Status::Attack_Hi3] = 18;
    s_uniqStatusTable[Fighter::Status::Attack_Lw3] = 18;
    s_uniqStatusTable[Fighter::Status::Attack_S4] = 18;
    s_uniqStatusTable[Fighter::Status::Attack_Lw4] = 18;
    s_uniqStatusTable[Fighter::Status::Attack_Hi4] = 18;
    s_uniqStatusTable[Fighter::Status::Attack_Air] = 18;
    s_uniqStatusTable[Fighter::Status::Item_Swing] = 18;
    s_uniqStatusTable[Fighter::Status::Item_Swing_S3] = 18;
    s_uniqStatusTable[Fighter::Status::Item_Swing_S4] = 18;
    s_uniqStatusTable[Fighter::Status::Item_Swing_Dash] = 18;
    s_uniqStatusTable[Fighter::Status::Catch] = 20;
    s_uniqStatusTable[Fighter::Status::Catch_Dash] = 20;
    s_uniqStatusTable[Fighter::Status::Catch_Turn] = 20;
    s_uniqStatusTable[Fighter::Status::Attack_S4_Start] = 19;
    s_uniqStatusTable[Fighter::Status::Attack_S4_Hold] = 19;
    s_uniqStatusTable[Fighter::Status::Attack_Lw4_Start] = 19;
    s_uniqStatusTable[Fighter::Status::Attack_Lw4_Hold] = 19;
    s_uniqStatusTable[Fighter::Status::Attack_Hi4_Start] = 19;
    s_uniqStatusTable[Fighter::Status::Attack_Hi4_Hold] = 19;
    s_uniqStatusTable[Fighter::Status::Item_Swing_S4_Start] = 19;
    s_uniqStatusTable[Fighter::Status::Item_Swing_S4_Hold] = 19;
    s_uniqStatusTable[Fighter::Status::Guard_On] = 21;
    s_uniqStatusTable[Fighter::Status::Guard] = 21;
    s_uniqStatusTable[Fighter::Status::Guard_Damage] = 21;
    s_uniqStatusTable[Fighter::Status::Jump_Squat] = 22;
    s_uniqStatusTable[Fighter::Status::Item_Shoot_Jump_Squat] = 22;
    s_uniqStatusTable[Fighter::Status::Hammer_Jump_Squat] = 22;
    s_uniqStatusTableReady = 1;
}

} // namespace aistat

// aiStat: the CPU AI's per-character state snapshot and helper queries.

aiStat::aiStat() {
    if (!aistat::s_uniqStatusTableReady) {
        aistat::initUniqStatusTable();
    }
    m_chrIdx.m_idx = -1;
    m_unk1 = 0;
    m_unkB0 = -1;
    m_chrKind = -1;
    m_input = NULL;
    m_flags = 0x8000;
    m_transition = 0;
    m_markChecked = 0;
    m_markWeapon = NULL;
    m_chrStat = 0;
    m_center = Vec3f(0.0f, 0.0f, 0.0f);
    m_pos.m_x = 0.0f;
    m_pos.m_y = 0.0f;
    m_pos.m_z = 0.0f;
    m_scale = Vec3f(1.0f, 1.0f, 1.0f);
    m_accel = Vec2f(0.0f, 0.0f);
    m_speed = Vec2f(0.0f, 0.0f);
    m_sightSpeed.m_x = 0.0f;
    m_sightSpeed.m_y = 0.0f;
    m_sightPos.m_x = 0.0f;
    m_sightPos.m_y = 0.0f;
    m_lr = 1.0f;
    m_unkA4 = 0.0f;
    m_unkA8 = 0;
    m_unkB8 = 0;
    m_status = 0;
    m_floor = (AiClBlock*)g_aiMgr->m_work; // HYPOTHESIS: the manager's work area doubles as the "no floor" block
    m_unkC4 = 0.0f;
    m_hitCount = 0;
    m_unkCC = -1;
    m_team = -1;
    m_unkD0 = 0;
    m_damageTeam = 0;
    m_unkDC = 0.0f;
    m_unk4 = 0;
    m_unk1BD = 0;
    m_unk1BC = 0;
}

int aiStat::chk_over_ground() {
    if (!(((m_flags & 1) != 0 || (m_floor->m_flags & 0x20000) != 0) && (u8)(m_situation + 250) > 1)) {
        return 1;
    }
    return ((m_flags >> 1) & 1) ^ 1;
}

u32 aiStat::chk_over_ground(Vec3f* pos) {
    return g_aiMgr->get_under_floor(pos, NULL, NULL, -1, -9999.9f, 0.0f, 0.0f);
}

bool aiStat::chk_stat_gr_free() {
    if (m_situation == 1) {
        return true;
    }
    return (m_transition & 0x99) == 0x99;
}

bool aiStat::chk_stat_air_free() {
    if (m_situation == 2) {
        return true;
    }
    return (m_transition & 0x6400) == 0x6400;
}

bool aiStat::chk_transition(u32 mask) {
    return (m_transition & mask) != 0;
}

bool aiStat::chk_chr_stat(u32 mask, int chrKind) {
    if (chrKind == -1 || chrKind == m_chrKind) {
        if ((m_chrStat & mask) != 0) {
            return true;
        }
    }
    return false;
}

bool aiStat::chk_stat_fpass() {
    if (m_unkC0 == 0 && (m_floor->m_flags & 0x20) != 0) {
        return true;
    }
    return false;
}

bool aiStat::chk_stat_ffall() {
    if (m_unkC0 == 0 && (m_floor->m_flags & 0x20000) != 0) {
        return true;
    }
    return false;
}

void aiStat::change(int chrIdx, int chrKind, aiInput* input, int unk) {
    if (chrIdx < 0 || chrKind == -1 || input == NULL) {
        m_chrIdx.m_idx = -1;
        m_chrKind = -1;
        m_input = NULL;
    } else {
        m_chrIdx.m_idx = chrIdx;
        m_chrKind = chrKind;
        m_input = input;
    }
    m_unk1 = unk;
}

int aiStat::chk_over_ground1(aiChrIdx* target) {
    aiStat* stat = aiMgr::get_aiStat(target);
    if (!((stat->m_flags & 1) != 0 || (stat->m_floor->m_flags & 0x20000) != 0) || (u8)(stat->m_situation + 250) <= 1) {
        return 1;
    }
    return ((stat->m_flags >> 1) & 1) ^ 1;
}

bool aiStat::chk_near_deadarea() {
    aiMgr* mgr = g_aiMgr;
    float width = aiParam::get_width(&m_chrIdx);
    if (m_pos.m_x - width < 70.0f + mgr->m_areaLeft
        || m_pos.m_x + width > mgr->m_areaRight - 70.0f) {
        return true;
    }
    return false;
}

float aiStat::get_lr_tgt(aiChrIdx* target) {
    aiStat* stat = aiMgr::get_aiStat(target);
    float dx = (stat->m_pos - m_pos).m_x;
    if (__fabsf(dx) < 0.01f) {
        return m_lr;
    }
    if (dx < 0.0f) {
        return -1.0f;
    }
    return 1.0f;
}

Vec2f aiStat::getNearFloorEdge() {
    AiClBlock* floor = m_floor;
    if (m_pos.m_x < 0.5f * (floor->m_edgeL.m_x + floor->m_edgeR.m_x)) {
        return floor->m_edgeL;
    }
    return floor->m_edgeR;
}

float aiStat::calcArraiveFrameX(float target) {
    return calc_arraive_f(target - m_pos.m_x, m_speed.m_x, m_accel.m_x);
}

float aiStat::calcArraiveFrameY(float target) {
    return calc_arraive_f(target - m_pos.m_y, m_speed.m_y, m_accel.m_y);
}

// Distance covered after `frame` frames from speed `speed` under constant
// acceleration `accel` (the game's discrete-step form of v*t + a*t^2/2).
static inline float calc_arraive_d(float frame, float speed, float accel) {
    return speed * frame + (0.5f * ((0.5f + frame) * (accel * (0.5f + frame))) - 0.125f * accel);
}

float aiStat::calcArraivePosX(float frame) {
    return m_pos.m_x + calc_arraive_d(frame, m_speed.m_x, m_accel.m_x);
}

float aiStat::calcArraivePosY(float frame) {
    return m_pos.m_y + calc_arraive_d(frame, m_speed.m_y, m_accel.m_y);
}

float calc_arraive_f(float dist, float vel, float acc) {
    if (vel * acc >= 0.0f) {
        if (dist > 0.0f) {
            if (vel <= 0.0f && acc <= 0.0f) {
                return -1.0f;
            }
        } else if (vel >= 0.0f && acc >= 0.0f) {
            return -1.0f;
        }
    }
    float absAcc = __fabsf(acc);
    if (absAcc < 0.001f) {
        float absVel = __fabsf(vel);
        if (absVel < 0.001f) {
            return -1.0f;
        }
        return dist / vel;
    }
    float t = -(vel / acc);
    float r = mtSqrtf(__fabsf((0.125f * acc + (dist - calc_arraive_d(t, vel, acc))) / (0.5f * acc)));
    return (r - 0.5f) + t;
}

void aiStat::init(int chrIdx, int chrKind, aiInput* input, int unk) {
    gfMemFill(this, 0, sizeof(aiStat));
    if (chrIdx < 0 || chrKind == -1 || input == NULL) {
        m_chrIdx.m_idx = -1;
        m_chrKind = -1;
        m_input = NULL;
    } else {
        m_chrIdx.m_idx = chrIdx;
        m_chrKind = chrKind;
        m_input = input;
    }
    m_unkB0 = -1;
    m_unk1 = unk;
    m_flags = 0x8000;
    m_transition = 0;
    m_damageTeam = -1;
    m_taskId = 0;
    m_enableAway = -1;
    m_unk1B9 = 0;
    m_unk1BB = 0;
    m_hitCount = 0;
    m_markChecked = 0;
    m_markWeapon = NULL;
    m_chrStat = 0;
    m_center = Vec3f(0.0f, 0.0f, 0.0f);
    m_pos.m_x = 0.0f;
    m_pos.m_y = 0.0f;
    m_pos.m_z = 0.0f;
    m_scale = Vec3f(1.0f, 1.0f, 1.0f);
    m_accel = Vec2f(0.0f, 0.0f);
    m_speed = Vec2f(0.0f, 0.0f);
    m_sightSpeed.m_x = 0.0f;
    m_sightSpeed.m_y = 0.0f;
    m_sightPos.m_x = 0.0f;
    m_sightPos.m_y = 0.0f;
    m_lr = 1.0f;
    m_unkA4 = 0.0f;
    m_unkA8 = 0;
    m_unkB8 = 0;
    m_status = 0;
    m_floor = (AiClBlock*)g_aiMgr->m_work; // HYPOTHESIS: the manager's work area doubles as the "no floor" block
    m_unkC4 = 0.0f;
    m_unkCC = -1;
    m_team = -1;
    m_unkD0 = 0;
    m_unkD4 = 0;
    m_unkDC = 0.0f;
    m_unk4 = 0;
    m_unk1BD = 0;
    m_unk1BC = 0;
}

void aiStat::get_tgt_vector(float scale, Vec3f* out, aiChrIdx* target) {
    aiStat* stat = aiMgr::get_aiStat(target);
    if (m_chrIdx.m_idx == target->m_idx) {
        *out = Vec3f(9999.9f, 0.0f, 0.0f);
    } else {
        Vec2f relSpeed = stat->m_speed - m_speed;
        Vec3f diff = stat->m_center - m_center;
        float speed = relSpeed.length();
        if (speed >= 0.0001f) {
            float dist = aiLengthOf(diff.m_z * diff.m_z + (diff.m_x * diff.m_x + diff.m_y * diff.m_y));
            float time = dist / speed;
            if (time < scale) {
                scale = scale * 0.1f + time * 0.9f;
            }
            Vec3f hit;
            hit.m_x = stat->m_center.m_x + scale * (stat->m_speed.m_x - m_speed.m_x);
            hit.m_y = stat->m_center.m_y + scale * (stat->m_speed.m_y - m_speed.m_y);
            hit.m_z = stat->m_center.m_z;
            *out = hit;
            *out -= m_center;
        } else {
            *out = diff;
        }
    }
}

float aiStat::get_range(float scale, aiChrIdx* target) {
    aiStat* stat = aiMgr::get_aiStat(target);
    float range;
    if (scale <= 0.001f) {
        range = m_lr * (stat->m_pos.m_x - m_pos.m_x);
    } else {
        Vec3f vec;
        get_tgt_vector(scale, &vec, target);
        range = vec.m_x * m_lr;
    }
    if (range >= 0.0f) {
        if (m_input != 0) {
            float targetWidth = aiParam::get_width(target);
            float selfWidth = aiParam::get_width(&m_chrIdx);
            range = range - (selfWidth + targetWidth);
        }
        if (range < 0.0001f) {
            range = 0.0001f;
        }
    } else {
        if (m_input != 0) {
            float targetWidth = aiParam::get_width(target);
            float selfWidth = aiParam::get_width(&m_chrIdx);
            range = range + (selfWidth + targetWidth);
        }
        if (range > -0.0001f) {
            range = -0.0001f;
        }
    }
    return range;
}

float aiStat::get_distance(float scale, aiChrIdx* target) {
    aiStat* stat = aiMgr::get_aiStat(target);
    Vec3f vec;
    if (scale <= 0.001f) {
        vec = stat->m_center - m_center;
    } else {
        get_tgt_vector(scale, &vec, target);
    }
    float dist = aiLengthOf(vec.m_z * vec.m_z + (vec.m_x * vec.m_x + vec.m_y * vec.m_y));
    float targetWidth = aiParam::get_width(target);
    float selfWidth = aiParam::get_width(&m_chrIdx);
    dist = dist - (selfWidth + targetWidth);
    if (dist < 0.0001f) {
        dist = 0.0001f;
    }
    return dist;
}

float aiStat::get_range_floor(float scale, Vec3f* pos) {
    AiClBlock* floor = m_floor;
    Vec2f edgeL = floor->m_edgeL;
    Vec2f edgeR = floor->m_edgeR;
    float range;
    float sign = 1.0f;
    if (m_unkC0 == 2) {
        float x = pos->m_x;
        if (x < edgeL.m_x) {
            sign = -1.0f;
            range = __fabsf(x - edgeL.m_x);
        } else if (x > edgeR.m_x) {
            sign = -1.0f;
            range = __fabsf(x - edgeR.m_x);
        } else {
            float toLeft = __fabsf(x - edgeL.m_x);
            float toRight = __fabsf(x - edgeR.m_x);
            float d;
            if (toLeft < toRight) {
                d = -toLeft * scale;
            } else {
                d = toRight * scale;
            }
            range = __fabsf(d);
        }
    } else {
        float edge;
        if (scale > 0.0f) {
            edge = edgeR.m_x;
        } else {
            edge = edgeL.m_x;
        }
        range = scale * (edge - pos->m_x);
    }
    range -= aiParam::get_width(&m_chrIdx);
    if (range < 0.001f) {
        range = 0.001f;
    }
    return range * sign;
}

aiWeaponMark* aiStat::getMarkWeapon() {
    if (!m_markChecked) {
        aiWeaponMark* best = NULL;
        int bestFrames = 999999;
        float height = aiParam::get_height(&m_chrIdx);
        float radius = 3.0f + 0.5f * (aiParam::get_width(&m_chrIdx) + height);
        float speedSq = m_speed.m_x * m_speed.m_x + m_speed.m_y * m_speed.m_y;
        int frames = (int)(0.5f * m_input->m_par.m_rank) + 10;
        for (int i = 0; i < 4; i++) {
            if (m_marks[i].m_weapon != NULL && m_marks[i].m_frames <= 0 && m_team != m_marks[i].m_weapon->m_team) {
                Vec3f center = m_center;
                m_marks[i].m_hitFrames = m_marks[i].m_weapon->predict(&center, radius, frames);
                if (m_marks[i].m_hitFrames < 0 && speedSq > 0.09f) {
                    // BYTES: the original copies the sum from a temporary (lwz/stw) before the call.
                    Vec3f ahead = Vec3f(m_center + Vec3f(12.0f * m_speed.m_x, 12.0f * m_speed.m_y, 0.0f));
                    m_marks[i].m_hitFrames = m_marks[i].m_weapon->predict(&ahead, radius, frames);
                    if (m_marks[i].m_hitFrames >= 0) {
                        m_marks[i].m_hitFrames += 6;
                    }
                }
            }
        }
        m_markChecked = true;
        for (int i = 0; i < 4; i++) {
            if (m_marks[i].m_weapon != NULL && m_marks[i].m_frames <= 0 && m_team != m_marks[i].m_weapon->m_team &&
                m_marks[i].m_hitFrames >= 0 && bestFrames > m_marks[i].m_hitFrames)
            {
                bestFrames = m_marks[i].m_hitFrames;
                best = &m_marks[i];
            }
        }
        m_markWeapon = best;
    }
    return m_markWeapon;
}

bool aiStat::chkEnableAway(aiJumpPar* par) {
    if (m_enableAway < 0) {
        aiMgr* mgr = g_aiMgr;
        if (mgr->m_unk358 <= 1) {
            m_enableAway = 0;
        } else {
            Vec2f pos(m_pos.m_x, m_pos.m_y);
            float high = aiParam::get_jump_high(par, this);
            if (m_floor == mgr->get_via_blk_team(m_floor, 0, pos.m_x, m_team, &pos, 1, 0, aiParam::get_jump_length(par, this), high, 0.125f)) {
                m_enableAway = 0;
            } else {
                m_enableAway = 1;
            }
        }
    }
    return m_enableAway > 0;
}

bool aiStat::chkDangerZoneAway() {
    if (m_unkC0 == 0) {
        bool danger = false;
        AiClBlock* floor = m_floor;
        int team = m_team;
        if ((floor->m_flags & 0x1000) != 0 || floor->chk_fl_danger(team)) {
            danger = true;
        }
        if (danger) {
            return true;
        }
    }
    if (chk_stat_gr_free() || chk_stat_air_free()) {
        if (m_floor->chk_fl_danger(m_team) && aiMgr::chkDangerZone((Vec2f*)&m_center, m_team, 0)) {
            return true;
        }
    }
    return false;
}

void aiStat::update_enemy(aiEnemy* enemy, const aiChrIdx* chrIdx) {
    init(-1, -1, NULL, 0);
    m_chrIdx = *chrIdx;
    m_flags = 0x80000004;
    if ((enemy->m_flags & 2) == 0) {
        m_flags |= 1;
    }
    m_status = enemy->m_status;
    m_center.m_x = enemy->m_pos.m_x;
    m_center.m_y = enemy->m_pos.m_y;
    m_center.m_z = enemy->m_pos.m_z;
    m_pos.m_x = m_center.m_x;
    m_pos.m_y = m_center.m_y;
    m_pos.m_z = m_center.m_z;
    m_speed.m_x = enemy->m_move.m_x;
    m_speed.m_y = enemy->m_move.m_y;
    m_lr = enemy->m_lr;
    set_floor_info(0);
}

// TODO: clean up, give variables real names
namespace jj_207364 {
extern const float lbl_27_rodata_2F68[];

extern "C" int fn_27_207364(int a, unsigned int b, int c, float f)
{
    const float* k = lbl_27_rodata_2F68;
    if (a == 0x16 && f >= k[2]) {
        return 1;
    }
    switch (b) {
    case 0:
        switch (a) {
        case 0x113:
        case 0x114:
            return 0x12;
        }
        break;
    case 1:
        switch (a) {
        case 0x113:
        case 0x114:
        case 0x115:
        case 0x130:
        case 0x131:
        case 0x132:
            return 0x12;
        case 0x112:
        case 0x12e:
            return 0x13;
        case 0x117:
        case 0x118:
            return 1;
        case 0x11d:
            return 2;
        case 0x120:
        case 0x121:
        case 0x122:
        case 0x123:
        case 0x124:
        case 0x125:
        case 0x126:
        case 0x127:
        case 0x128:
        case 0x129:
            return 0xa;
        case 0x12a:
        case 0x12b:
        case 0x12c:
        case 0x12d:
            return 0xb;
        }
        break;
    case 2:
        switch (a) {
        case 0x118:
            return 0x12;
        case 0x114:
        case 0x117:
            return 0x13;
        }
        break;
    case 41:
        switch (a) {
        case 0x118:
            return 0x12;
        case 0x114:
        case 0x117:
            return 0x13;
        }
        break;
    case 3:
        switch (a) {
        case 0x114:
            return 0x12;
        case 0x112:
        case 0x117:
        case 0x118:
            return 0x13;
        }
        break;
    case 4:
        switch (a) {
        case 0x113:
        case 0x115:
        case 0x119:
        case 0x11a:
        case 0x11b:
        case 0x11c:
            return 0x12;
        case 0x112:
        case 0x117:
        case 0x118:
            return 0x14;
        }
        break;
    case 5:
        switch (a) {
        case 0x113:
        case 0x114:
        case 0x115:
            return 0x12;
        case 0x112:
        case 0x117:
            return 0x14;
        }
        if (a >= 0x117 && a <= 0x1ba) {
            return 0x12;
        }
        break;
    case 6:
        switch (a) {
        case 0x113:
        case 0x114:
        case 0x115:
            return 0x12;
        }
        if (a >= 0x117 && a <= 0x11c) {
            return 0x12;
        }
        break;
    case 19:
        switch (a) {
        case 0x113:
        case 0x114:
        case 0x115:
            return 0x12;
        }
        if (a >= 0x117 && a <= 0x119) {
            return 0x12;
        }
        break;
    case 44:
        switch (a) {
        case 0x112:
        case 0x113:
        case 0x114:
        case 0x115:
            return 0x12;
        }
        if (a >= 0x117 && a <= 0x11c) {
            return 0x12;
        }
        break;
    case 7:
        switch (a) {
        case 0x114:
            return 0x12;
        case 0x113:
        case 0x119:
            return 0x13;
        }
        if (a >= 0x117 && a <= 0x11c) {
            return 0x12;
        }
        break;
    case 8:
        switch (a) {
        case 0x114:
        case 0x115:
            return 0x12;
        case 0x113:
        case 0x117:
            return 0x13;
        }
        if (a >= 0x117 && a <= 0x11b) {
            return 0x12;
        }
        break;
    case 9:
        switch (a) {
        case 0x113:
        case 0x115:
            return 0x12;
        case 0x112:
        case 0x117:
            if (f < k[3]) {
                return 0x13;
            }
            return 0x12;
        case 0x114:
        case 0x119:
        case 0x11a:
            return 0x14;
        }
        if (a >= 0x117 && a <= 0x11c) {
            return 0x12;
        }
        break;
    case 20:
        switch (a) {
        case 0x113:
        case 0x115:
            return 0x12;
        case 0x112:
        case 0x117:
            if (f < k[4]) {
                return 0x13;
            }
            return 0x12;
        case 0x114:
        case 0x11c:
        case 0x11d:
            return 0x14;
        }
        if (a >= 0x117 && a <= 0x11f) {
            return 0x12;
        }
        break;
    case 10:
        switch (a) {
        case 0x113:
        case 0x11a:
            return 0x12;
        }
        break;
    case 26:
        switch (a) {
        case 0x113:
        case 0x11a:
            return 0x12;
        }
        break;
    case 11:
        switch (a) {
        case 0x114:
        case 0x115:
            return 0x12;
        case 0x113:
            return 0x14;
        }
        if (a >= 0x11c && a <= 0x121) {
            return 0x14;
        }
        if (a >= 0x117 && a <= 0x11b) {
            return 0x12;
        }
        break;
    case 48:
        switch (a) {
        case 0x114:
        case 0x115:
            return 0x12;
        case 0x113:
            return 0x14;
        }
        if (a >= 0x11c && a <= 0x121) {
            return 0x14;
        }
        if (a >= 0x117 && a <= 0x11b) {
            return 0x12;
        }
        break;
    case 12:
        switch (a) {
        case 0x113:
        case 0x114:
            return 0x12;
        case 0x11e:
            switch (c) {
            case 0x62:
            case 0x63:
            case 0x64:
            case 0x65:
            case 0x66:
                return 0x12;
            }
            break;
        }
        if (a >= 0x117 && a <= 0x11c) {
            return 0x12;
        }
        break;
    case 13:
        switch (a) {
        case 0x112:
            return 0x12;
        }
        break;
    case 14:
        switch (a) {
        case 0x113:
        case 0x114:
            return 0x12;
        case 0x112:
        case 0x117:
            return 0x13;
        }
        if (a >= 0x11a && a <= 0x11d) {
            return 0x12;
        }
        break;
    case 15:
    case 16:
        switch (a) {
        case 0x113:
            return 0x12;
        }
        break;
    case 17:
        if (a >= 0x117 && a <= 0x11c) {
            return 0x12;
        }
        switch (a) {
        case 0x113:
        case 0x114:
            return 0x12;
        case 0x112:
        case 0x117:
            return 0x13;
        }
        break;
    case 34:
        switch (a) {
        case 0x114:
            return 0x12;
        case 0x112:
        case 0x113:
        case 0x117:
        case 0x11a:
            return 0x13;
        }
        if (a >= 0x117 && a <= 0x120) {
            return 0x12;
        }
        break;
    case 18:
        switch (a) {
        case 0x113:
        case 0x114:
            return 0x12;
        }
        if (a >= 0x117 && a <= 0x118) {
            return 0x12;
        }
        break;
    case 21:
    case 49:
        switch (a) {
        case 0x113:
        case 0x114:
        case 0x115:
            return 0x12;
        case 0x112:
        case 0x117:
            return 0x14;
        }
        if (a >= 0x117 && a <= 0x12f) {
            return 0x12;
        }
        break;
    case 22:
        switch (a) {
        case 0x112:
        case 0x113:
        case 0x114:
            return 0x12;
        }
        if (a >= 0x117 && a <= 0x11e) {
            return 0x12;
        }
        break;
    case 23:
        switch (a) {
        case 0x113:
            return 0x12;
        }
        if (a >= 0x11b && a <= 0x11c) {
            return 0x12;
        }
        break;
    case 24:
        switch (a) {
        case 0x113:
        case 0x114:
        case 0x11b:
        case 0x11f:
            return 0x12;
        }
        break;
    case 25:
        switch (a) {
        case 0x114:
            return 0x12;
        }
        break;
    case 27:
        switch (a) {
        case 0x114:
            return 0x12;
        case 0x117:
            return 0x13;
        case 0x113:
        case 0x11b:
            return 0x14;
        }
        if (a >= 0x11b && a <= 0x129) {
            return 0x12;
        }
        break;
    case 29:
        switch (a) {
        case 0x114:
            return 0x12;
        }
        break;
    case 30:
        switch (a) {
        case 0x113:
        case 0x114:
            return 0x12;
        case 0x112:
        case 0x117:
        case 0x118:
            return c == 0x1d1 ? 0x12 : 0;
        }
        if (a >= 0x119 && a <= 0x11c) {
            return 0x12;
        }
        break;
    case 31:
        switch (a) {
        case 0x112:
        case 0x114:
            return 0x12;
        }
        if (a >= 0x117 && a <= 0x118) {
            return 0x12;
        }
        break;
    case 32:
        switch (a) {
        case 0x114:
        case 0x115:
        case 0x137:
            return 0x12;
        case 0x112:
        case 0x117:
            return 0x14;
        }
        if (a >= 0x117 && a <= 0x128) {
            return 0x12;
        }
        if (a >= 0x12a && a <= 0x12e) {
            return 0x12;
        }
        break;
    case 33:
        switch (a) {
        case 0x113:
            if (f < k[5]) {
                return 0x14;
            }
            return 0x12;
        case 0x112:
        case 0x117:
        case 0x118:
            return 0x13;
        }
        if (a >= 0x117 && a <= 0x11a) {
            return 0x12;
        }
        break;
    case 35:
        switch (a) {
        case 0x112:
        case 0x113:
            return 0x12;
        case 0x115:
        case 0x11b:
            return 0x13;
        }
        if (a >= 0x117 && a <= 0x118) {
            return 0x12;
        }
        break;
    case 37:
        switch (a) {
        case 0x113:
        case 0x114:
        case 0x115:
            return 0x12;
        case 0x112:
        case 0x117:
        case 0x118:
            return 0x13;
        }
        if (a >= 0x117 && a <= 0x11d) {
            return 0x12;
        }
        break;
    case 47:
        switch (a) {
        case 0x112:
        case 0x125:
            return 0x12;
        case 0x113:
        case 0x115:
        case 0x11d:
        case 0x124:
            return 0x13;
        }
        if (a >= 0x117 && a <= 0x122) {
            return 0x12;
        }
        break;
    }
    return 0;
}
}

