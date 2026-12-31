#pragma once

#include <gf/gf_task.h>
#include <nw4r/g3d/g3d_anmscn.h>
#include <nw4r/g3d/g3d_scnroot.h>
#include <types.h>

// The root task of the figure display (its scene is sora_scene, sc_ty_fig_disp.cpp): draws two scene roots, each with its
// own camera and scene animation.
class tyFigDisp1RootTask : public gfTask {
public:
    enum { LayerNum = 2 };
    struct Layer {
        nw4r::g3d::ScnRoot* m_root;
        nw4r::g3d::AnmScnRes* m_anim;
    };

    Layer* m_layers;                    // 0x40

    tyFigDisp1RootTask();
    inline void createLayers();
    Layer* getLayer(int index) { return &m_layers[index]; }
    nw4r::g3d::ScnRoot* getRoot(int index) { return m_layers[index].m_root; }
    virtual void renderPre();
    virtual void renderOpa();
    virtual void renderXlu();
    virtual ~tyFigDisp1RootTask();
    virtual void updateAnim();

    static tyFigDisp1RootTask* create();
    void setScnAnm(int index, void* anm);
    void addObj(int layer, void* obj);
    void removeObj(int layer, void* obj);
    void clearObj(int layer);
};
static_assert(sizeof(tyFigDisp1RootTask) == 0x44, "Class is wrong size!");
