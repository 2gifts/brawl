#define NW4R_G3D_FOG_TYPE_NEARFAR_SETTERS
#include <memory.h>
#include <nw4r/g3d/g3d_scnobj.h>
#include <nw4r/g3d/g3d_scnroot.h>
#include <revolution/GX/GXTypes.h>
#include <st/st_scn_obj_call_back.h>
#include <string.h>
#include <types.h>

// HYPOTHESIS: the light setting of the scene root (offsets are the words the callback reads).
struct stScnRootLightView {
    u8 _0[0x2878];
    u16 m_lightObjNum;                    // 0x2878
    u8 _287A[2];
    nw4r::g3d::LightObj* m_lightObjs;     // 0x287C
    GXColor* m_ambColors;                 // 0x2880
};

void ScnObj_EnableCallbackExecOp(nw4r::g3d::ScnObj*, u32);
void ScnObj_EnableCallbackTiming(nw4r::g3d::ScnObj*, u32);

stScnObjCallBack::stScnObjCallBack() {
    m_ambLightNum = 0;
    m_difLightNum = 0;
    m_specLightNum = 0;
    m_fogNum = 0;
    m_ambLights = NULL;
    m_difLights = NULL;
    m_specLights = NULL;
    m_fogs = NULL;
}

stScnObjCallBack::~stScnObjCallBack() {
    if (m_ambLights != NULL) {
        delete[] m_ambLights;
    }
    m_ambLights = NULL;
    m_ambLightNum = 0;
    if (m_difLights != NULL) {
        delete[] m_difLights;
    }
    m_difLights = NULL;
    m_difLightNum = 0;
    if (m_specLights != NULL) {
        delete[] m_specLights;
    }
    m_specLights = NULL;
    m_specLightNum = 0;
    if (m_fogs != NULL) {
        delete[] m_fogs;
    }
    m_fogs = NULL;
    m_fogNum = 0;
}

stDifLightParamSet::stDifLightParamSet() {
}

stSpecLightParamSet::stSpecLightParamSet() {
}

void stScnObjCallBack::initialize(nw4r::g3d::ResAnmScn* scn) {
    u32 fogNum, difLightNum, specLightNum, ambLightNum;
    fogNum = scn->GetResAnmFogNumEntries();
    specLightNum = scn->ptr()->m_specLightNum;
    difLightNum = scn->GetResAnmLightNumEntries();
    ambLightNum = scn->GetResAnmAmbLightNumEntries();
    m_ambLightNum = ambLightNum;
    m_ambLights = new (Heaps::StageResource) stAmbLightParamSet[ambLightNum];
    m_difLightNum = difLightNum;
    m_difLights = new (Heaps::StageResource) stDifLightParamSet[difLightNum];
    m_specLightNum = specLightNum;
    m_specLights = new (Heaps::StageResource) stSpecLightParamSet[specLightNum];
    m_fogNum = fogNum;
    m_fogs = new (Heaps::StageResource) stFogParamSet[fogNum];
    memset(m_ambLights, 0, ambLightNum * sizeof(stAmbLightParamSet));
    memset(m_difLights, 0, difLightNum * sizeof(stDifLightParamSet));
    memset(m_specLights, 0, specLightNum * sizeof(stSpecLightParamSet));
    memset(m_fogs, 0, fogNum * sizeof(stFogParamSet));
}

void stScnObjCallBack::SetCallBackCondition(nw4r::g3d::ScnObj* obj) {
    ScnObj_EnableCallbackTiming(obj, 1);
    ScnObj_EnableCallbackExecOp(obj, 1);
}

void stScnObjCallBack::ExecCallback_CALC_WORLD(nw4r::g3d::ScnObj::Timing timing, nw4r::g3d::ScnObj* obj, u32 param, void* arg) {
    if (obj != NULL && timing == nw4r::g3d::ScnObj::CALLBACK_TIMING_A) {
        stScnRootLightView* root = reinterpret_cast<stScnRootLightView*>(obj);
        nw4r::g3d::LightObj* light;
        nw4r::g3d::ScnRoot* scnRoot = static_cast<nw4r::g3d::ScnRoot*>(obj);
        u32 lightObjNum = root->m_lightObjNum;
        GXColor* ambColor = root->m_ambColors;
        u32 i;
        for (i = 0; i < m_ambLightNum; i++) {
            if (i < lightObjNum) {
                if (m_ambLights[i].m_flags & 1) {
                    ambColor[i].r = m_ambLights[i].m_color[0];
                    ambColor[i].g = m_ambLights[i].m_color[1];
                    ambColor[i].b = m_ambLights[i].m_color[2];
                    ambColor[i].a = m_ambLights[i].m_color[3];
                }
                m_ambLights[i].m_flags = 0;
            }
        }
        light = root->m_lightObjs;
        for (i = 0; i < m_difLightNum; i++) {
            nw4r::g3d::LightObj& lightObj = light[i];
            if (i < lightObjNum) {
                if (m_difLights[i].m_flags & 1) {
                    GXColor color = { (u8)m_difLights[i].m_color[0], (u8)m_difLights[i].m_color[1], (u8)m_difLights[i].m_color[2],
                                      (u8)m_difLights[i].m_color[3] };
                    lightObj.InitLightColor(color);
                }
                if (m_difLights[i].m_flags & 2) {
                    lightObj.InitLightPos(m_difLights[i].m_pos.m_x, m_difLights[i].m_pos.m_y, m_difLights[i].m_pos.m_z);
                }
                if (m_difLights[i].m_flags & 4) {
                    lightObj.InitLightDir(m_difLights[i].m_dir.m_x, m_difLights[i].m_dir.m_y, m_difLights[i].m_dir.m_z);
                }
                m_difLights[i].m_flags = 0;
            }
        }
        for (i = 0; i < m_fogNum; i++) {
            nw4r::g3d::Fog fog = scnRoot->GetFog(m_fogs[i].m_fogIndex);
            if (m_fogs[i].m_flags & 1) {
                fog.SetFogType(static_cast<GXFogType>(m_fogs[i].m_type));
            }
            if (m_fogs[i].m_flags & 2) {
                if (m_fogs[i].m_start >= m_fogs[i].m_end) {
                    m_fogs[i].m_start = m_fogs[i].m_end - 1.0f;
                }
                fog.SetZ(m_fogs[i].m_start, m_fogs[i].m_end);
            }
            if (m_fogs[i].m_flags & 4) {
                fog.SetNearFar(m_fogs[i].unk14, m_fogs[i].unk18);
            }
            if (m_fogs[i].m_flags & 8) {
                GXColor color = { (u8)m_fogs[i].m_color.m_c[0], (u8)m_fogs[i].m_color.m_c[1], (u8)m_fogs[i].m_color.m_c[2],
                                  (u8)m_fogs[i].m_color.m_c[3] };
                fog.SetFogColor(color);
            }
        }
    }
}

void stScnObjCallBack::setFogType(int index, int type) {
    if (type == m_fogs[index].m_type) {
        return;
    }
    m_fogs[index].m_flags |= 1;
    m_fogs[index].m_type = type;
}

void stScnObjCallBack::setFogStartEnd(int index, float start, float end) {
    if ((start != m_fogs[index].m_start) | (end != m_fogs[index].m_end)) {
        m_fogs[index].m_flags |= 2;
        m_fogs[index].m_start = start;
        m_fogs[index].m_end = end;
    }
}

// HYPOTHESIS: an inline inequality of the color (the result goes through a bool).
static inline bool stFogColorDiffers(const stFogColor& a, stFogColor b) {
    return (a.m_c[0] != b.m_c[0]) | (a.m_c[1] != b.m_c[1]) | (a.m_c[2] != b.m_c[2]) | (a.m_c[3] != b.m_c[3]);
}

void stScnObjCallBack::setFogColor(int index, stFogColor* color) {
    if (stFogColorDiffers(m_fogs[index].m_color, *color)) {
        m_fogs[index].m_flags |= 8;
        m_fogs[index].m_color = *color;
    }
}


// MSL's float fabs shape: the double result is its own value, then narrowed.
static inline double stFogColorAbsDouble(double x) {
    return __fabs(x);
}
static inline float stFogColorAbs(float x) {
    return stFogColorAbsDouble(x);
}

static inline bool stIsFogColorDelta(stFogColor& c) {
    float g = c.m_c[1];
    float r = c.m_c[0];
    float b = c.m_c[2];
    float a = c.m_c[3];
    return (stFogColorAbs(r) > 0.0001f) | (stFogColorAbs(g) > 0.0001f) | (stFogColorAbs(b) > 0.0001f) | (stFogColorAbs(a) > 0.0001f);
}
void stScnObjCallBack::addFog(stFogParamSet* fogs) {
    for (int i = 0; i < m_fogNum; i++) {
        m_fogs[i].m_flags = 0;
        m_fogs[i].m_fogIndex = fogs[i].m_fogIndex;
        addFogType(i, fogs[i].m_type);
        addFogStartEnd(i, fogs[i].m_start, fogs[i].m_end);
        addFogNearFar(i, fogs[i].unk14, fogs[i].unk18);
        if (stIsFogColorDelta(fogs[i].m_color)) {
            m_fogs[i].m_flags |= 8;
            stFogColor add = fogs[i].m_color;
            stFogParamSet* fog = &m_fogs[i];
            fog->m_color.m_c[0] += add.m_c[0];
            fog->m_color.m_c[1] += add.m_c[1];
            fog->m_color.m_c[2] += add.m_c[2];
            fog->m_color.m_c[3] += add.m_c[3];
        }
    }
}
