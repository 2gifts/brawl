#include <gf/gf_camera.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_task.h>
#include <nw4r/g3d/g3d_anmscn.h>
#include <nw4r/g3d/g3d_camera.h>
#include <nw4r/g3d/g3d_obj.h>
#include <nw4r/g3d/g3d_resfile.h>
#include <nw4r/g3d/g3d_scnroot.h>
#include <revolution/GX/GXTypes.h>
#include <ty/ty_fig_disp1_root_task.h>
#include <types.h>

// The size of the two scene roots, and the cameras they are drawn with.
static const u32 s_layerSizes[tyFigDisp1RootTask::LayerNum][2] = {{10, 2000}, {3, 3}};
static const int s_layerCameras[tyFigDisp1RootTask::LayerNum] = {0, 5};

namespace nw4r {
namespace g3d {
void G3DState_Invalidate(u32 flags);
}
}
extern "C" void G3DState_Invalidate__FUl(u32 flags);

inline void tyFigDisp1RootTask::createLayers() {
    m_layers = static_cast<Layer*>(gfHeapManager::alloc(Heaps::MenuInstance, sizeof(Layer) * LayerNum));
    for (int i = 0; i < LayerNum; i++) {
        Layer* layer = getLayer(i);
        layer->m_root = NULL;
        layer->m_anim = NULL;
    }
    for (int i = 0; i < LayerNum; i++) {
        MEMAllocator* allocator = gfHeapManager::getMEMAllocator(Heaps::MenuInstance);
        Layer* layer = getLayer(i);
        layer->m_root = nw4r::g3d::ScnRoot::Construct(allocator, NULL, s_layerSizes[i][0], s_layerSizes[i][1], 0x80, 0x80);
        layer->m_anim = NULL;
    }
}

tyFigDisp1RootTask::tyFigDisp1RootTask() : gfTask("FigDispRoot", Category_Menu, 15, 8, true), m_layers(NULL) {
    unk2C_b1 = false;
    createLayers();
}

tyFigDisp1RootTask* tyFigDisp1RootTask::create() {
    return new (Heaps::System) tyFigDisp1RootTask();
}

tyFigDisp1RootTask::~tyFigDisp1RootTask() {
    if (m_layers != NULL) {
        for (int i = 0; i < LayerNum; i++) {
            Layer* layer = getLayer(i);
            if (layer->m_anim != NULL) {
                layer->m_root->RemoveAnmScn();
                layer->m_anim->Destroy();
                layer->m_anim = NULL;
            }
            layer = getLayer(i);
            if (layer->m_root != NULL) {
                layer->m_root->Destroy();
                layer->m_root = NULL;
            }
        }
        gfHeapManager::free(m_layers);
        m_layers = NULL;
    }
}

// Takes over the camera of a scene root with all its parameters.
static inline void setFromNwCamera(gfCamera* camera, nw4r::g3d::ScnRoot* root) {
    nw4r::g3d::Camera nwCamera = root->GetCamera(0);
    camera->setFromNwCameraAllParam(&nwCamera);
}

// Gives the camera of a scene root what a camera of the game sees.
static inline void setNwCamera(gfCamera* camera, nw4r::g3d::ScnRoot* root) {
    nw4r::g3d::Camera nwCamera = root->GetCamera(0);
    camera->setNwCamera(&nwCamera);
}

void tyFigDisp1RootTask::renderPre() {
    GXSetClipMode(GX_CLIP_ENABLE);
    for (int i = 0; i < LayerNum; i++) {
        nw4r::g3d::ScnRoot* root = getRoot(i);
        if (root != NULL) {
            root->CalcWorld();
            root->CalcMaterial();
            root->CalcVtx();
            root->SetCurrentCamera(0);
            setNwCamera(gfCameraManager::getManager()->getCamera(s_layerCameras[i]), root);
            root->CalcView();
            root->GatherDrawScnObj();
            root->ZSort();
        }
    }
    updateAnim();
}

void tyFigDisp1RootTask::renderOpa() {
    for (int i = 0; i < LayerNum; i++) {
        nw4r::g3d::ScnRoot* root = getRoot(i);
        if (root != NULL) {
            G3DState_Invalidate__FUl(0x7FF);
            root->DrawOpa();
        }
    }
}

void tyFigDisp1RootTask::renderXlu() {
    for (int i = 0; i < LayerNum; i++) {
        nw4r::g3d::ScnRoot* root = getRoot(i);
        if (root != NULL) {
            G3DState_Invalidate__FUl(0x7FF);
            root->DrawXlu();
        }
    }
}

void tyFigDisp1RootTask::updateAnim() {
    for (int i = 0; i < LayerNum; i++) {
        Layer* layer = getLayer(i);
        if (layer->m_root != NULL) {
            layer->m_root->UpdateFrame();
        }
        if (layer->m_anim != NULL) {
            layer->m_anim->UpdateFrame();
        }
    }
}

// Gives a scene root another scene animation; the camera of the second one is taken from it at once.
void tyFigDisp1RootTask::setScnAnm(int index, void* anm) {
    Layer* layer;
    MEMAllocator* allocator = gfHeapManager::getMEMAllocator(Heaps::MenuInstance);
    layer = getLayer(index);
    if (layer->m_anim != NULL) {
        layer->m_root->RemoveAnmScn();
        layer->m_anim->Destroy();
        layer->m_anim = NULL;
    }
    nw4r::g3d::ResAnmScn scn = *static_cast<nw4r::g3d::ResAnmScn*>(anm);
    layer->m_anim = nw4r::g3d::AnmScnRes::Construct(allocator, NULL, scn, false);
    nw4r::g3d::ScnRoot* root = layer->m_root;
    root->SetAnmScn(layer->m_anim);
    root->CalcWorld();
    if (index == 1) {
        gfCamera* camera = gfCameraManager::getManager()->getCamera(s_layerCameras[index]);
        setFromNwCamera(camera, root);
        camera->calc();
        setNwCamera(camera, root);
    }
}

void tyFigDisp1RootTask::addObj(int layer, void* obj) {
    m_layers[layer].m_root->Insert(m_layers[layer].m_root->Size(), static_cast<nw4r::g3d::ScnObj*>(obj));
}

void tyFigDisp1RootTask::removeObj(int layer, void* obj) {
    m_layers[layer].m_root->Remove(static_cast<nw4r::g3d::ScnObj*>(obj));
}

// Removes all objects of a scene root. HYPOTHESIS: the name; nobody calls it (force_active in config.yml).
void tyFigDisp1RootTask::clearObj(int layer) {
    nw4r::g3d::ScnRoot* root = m_layers[layer].m_root;
    while (root->Size() != 0) {
        root->PopBack();
    }
}
