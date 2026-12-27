// BYTES: the observer's notifyEventAnimCmd takes the same int argument, so the override gets its thunk.
#define WN_ARTICLE_ANIMCMD_INT
// BYTES: notifyEventAnimCmd passes zoomIn an unconverted int frame and the offset by value.
#define SO_CAMERA_MODULE_IMPL_ZOOM_IN
#include <so/camera/so_camera_module_impl.h>
#include <so/posture/so_posture_module_simple.h>
#include <so/so_heap_module.h>
#include <so/so_module_accesser.h>
#include <so/so_value_accesser.h>
#include <st/stage.h>
#include <gf/gf_camera.h>
#include <cm/cm_camera_controller.h>
#include <mt/mt_common.h>
#include <mt/mt_matrix.h>
#include <nw4r/math/math_arithmetic.h>
#include <nw4r/ut/ut_algorithm.h>
#include <so/model/so_model_module_impl.h>

soCameraModuleImpl::soCameraModuleImpl(soModuleAccesser* acc, soArray<soCameraSubject>* subjects, soSet<soCameraRange>* rangeSet,
                                       soSet<soCameraClipSphere>* clipSet, soEventObserverRegistrationDesc* regDesc) :
    soCameraModuleSimple(acc, subjects, rangeSet, clipSet, regDesc), m_cameraSubjectArray(subjects), m_cameraRangeSet(rangeSet),
    m_cameraClipSphereSet(clipSet)
{ }

soCameraModuleImpl::~soCameraModuleImpl() { }

void soCameraModuleImpl::setup() {
    if (m_cameraRangeSet != 0) {
        setup(m_cameraRangeSet);
    }
}

void soCameraModuleImpl::setup(soSet<soCameraRange>* cameraRangeSet) {
    s32 size = m_cameraSubjectArray->size();
    for (s32 i = 0; i < size; i++) {
        soHeapModule* const& heapModule = &m_moduleAccesser->getHeapModule();
        soCameraSubject* const& subject = &m_cameraSubjectArray->at(i);
        subject->construct(heapModule->getInstanceHeap(), &cameraRangeSet->elements()[i], 0);
    }
}

void soCameraModuleImpl::setTrainingRangeData(soCameraRange* range, u32 index) {
    m_cameraSubjectArray->at(index).m_trainingRangeData = range;
}

void soCameraModuleImpl::setZoomParam(soCameraZoom* zoom, u32 index) {
    m_cameraSubjectArray->at(index).m_zoomParam = zoom;
}

void soCameraModuleImpl::activate() {
    soCameraModuleSimple::activate();
    s32 size = m_cameraSubjectArray->size();
    for (s32 i = 0; i < size; i++) {
        m_cameraSubjectArray->at(i).enable();
    }
    resetAll();
}

void soCameraModuleImpl::deactivate() {
    soCameraModuleSimple::deactivate();
    s32 size = m_cameraSubjectArray->size();
    for (s32 i = 0; i < size; i++) {
        m_cameraSubjectArray->at(i).deactivate();
    }
}

void soCameraModuleImpl::resetAll() {
    s32 size = m_cameraSubjectArray->size();
    for (s32 i = 0; i < size; i++) {
        m_cameraSubjectArray->at(i).reset();
    }
}

void soCameraModuleImpl::update() {
    if (m_isWhole) {
        soCameraModuleSimple::update();
    }
    s32 size = m_cameraSubjectArray->size();
    Vec3f pos = m_moduleAccesser->getPostureModule().getPos();
    Vec3f prevPos = m_moduleAccesser->getPostureModule().getPrevPos();
    soCameraSubject* subject;
    bool isActive;
    for (s32 i = 0; i < size; i++) {
        subject = &m_cameraSubjectArray->at(i);
        isActive = false;
        if (bool(m_isWhole) == true && m_cameraSubjectArray->at(i).isEnable() == true) {
            isActive = true;
        }
        subject->update(&pos, &prevPos, m_moduleAccesser, isActive);
    }
}

void soCameraModuleImpl::updateForce(u32 index, Vec3f* pos, Vec3f* prevPos) {
    bool isWhole = m_isWhole;
    if (isWhole) {
        bool isActive = false;
        if (isWhole == true && m_cameraSubjectArray->at(index).isEnable() == true) {
            isActive = true;
        }
        m_cameraSubjectArray->at(index).update(pos, prevPos, m_moduleAccesser, isActive);
    }
}

void soCameraModuleImpl::setEnableCamera(bool enable, int index) {
    if (index == -1) {
        s32 size = m_cameraSubjectArray->size();
        for (s32 i = 0; i < size; i++) {
            if (enable == true) {
                m_cameraSubjectArray->at(i).enable();
            } else {
                m_cameraSubjectArray->at(i).disable();
                m_cameraSubjectArray->at(i).sleep();
            }
        }
    } else if (enable == true) {
        m_cameraSubjectArray->at(index).enable();
    } else {
        m_cameraSubjectArray->at(index).disable();
        m_cameraSubjectArray->at(index).sleep();
    }
}

void soCameraModuleImpl::setEnableUpdatePos(bool enable, int index) {
    if (index == -1) {
        s32 size = m_cameraSubjectArray->size();
        for (s32 i = 0; i < size; i++) {
            m_cameraSubjectArray->at(i).m_isEnableUpdatePos = enable;
        }
    } else {
        m_cameraSubjectArray->at(index).m_isEnableUpdatePos = enable;
    }
}

void soCameraModuleImpl::setEnableInterpolatePos(bool enable, int index) {
    if (index == -1) {
        s32 size = m_cameraSubjectArray->size();
        for (s32 i = 0; i < size; i++) {
            m_cameraSubjectArray->at(i).m_isEnableInterpolatePos = enable;
        }
    } else {
        m_cameraSubjectArray->at(index).m_isEnableInterpolatePos = enable;
    }
}

soCameraRange* soCameraModuleImpl::getCameraRangeData(u32 index) {
    return &m_cameraRangeSet->elements()[index];
}

void soCameraModuleImpl::resetCameraRange(u32 index) {
    m_cameraSubjectArray->at(index).resetRange();
}

void soCameraModuleImpl::addCameraRangeOffset(Vec3f* offset, u32 index) {
    m_cameraSubjectArray->at(index).addOffset(offset);
}

void soCameraModuleImpl::addCameraRangeRect(Rect2D* rect, u32 index) {
    m_cameraSubjectArray->at(index).addRect(rect);
}

void soCameraModuleImpl::addCameraRangeZoom(float zoom, u32 index) {
    m_cameraSubjectArray->at(index).addZoom(zoom);
}

void soCameraModuleImpl::unRegistCamera(u32 index) {
    m_cameraSubjectArray->at(index).unRegist();
}

void soCameraModuleImpl::renderDebug() {
    renderDebugClip();
}

void soCameraModuleImpl::zoomIn(int frame, u32 index, Vec2f pos, float zoom) {
    m_cameraSubjectArray->at(index).zoomIn(frame, pos, zoom);
}

void soCameraModuleImpl::zoomOut() {
    soCameraSubject::zoomOut();
}

void soCameraModuleImpl::setPri(u8 pri, int index) {
    if (index == -1) {
        s32 size = m_cameraSubjectArray->size();
        for (s32 i = 0; i < size; i++) {
            m_cameraSubjectArray->at(i).setPri(pri);
        }
    } else {
        m_cameraSubjectArray->at(index).setPri(pri);
    }
}

u8 soCameraModuleImpl::getPri(u32 index) const {
    return m_cameraSubjectArray->at(index).getPri();
}

void soCameraModuleImpl::setAdvPri(u8 pri, int index) {
    if (index == -1) {
        s32 size = m_cameraSubjectArray->size();
        for (s32 i = 0; i < size; i++) {
            m_cameraSubjectArray->at(i).setAdvPri(pri);
        }
    } else {
        m_cameraSubjectArray->at(index).setAdvPri(pri);
    }
}

u8 soCameraModuleImpl::getAdvPri(u32 index) const {
    return m_cameraSubjectArray->at(index).getAdvPri();
}

void soCameraModuleImpl::setPlayerNo(u8 playerNo, int index) {
    if (index == -1) {
        s32 size = m_cameraSubjectArray->size();
        for (s32 i = 0; i < size; i++) {
            m_cameraSubjectArray->at(i).setPlayerNo(playerNo);
        }
    } else {
        m_cameraSubjectArray->at(index).setPlayerNo(playerNo);
    }
}

u8 soCameraModuleImpl::getPlayerNo(u32 index) const {
    return m_cameraSubjectArray->at(index).getPlayerNo();
}

void soCameraModuleImpl::setDemoDistScaleMul(float scale, u32 index) {
    m_cameraSubjectArray->at(index).m_demoDistScaleMul = scale;
}

void soCameraModuleImpl::setDamage(short damage, u32 index) {
    m_cameraSubjectArray->at(index).getInstance()->m_damage = damage;
}

void soCameraModuleImpl::setDamageFly(u32 index) {
    cmSubject* subject = m_cameraSubjectArray->at(index).getInstance();
    subject->m_isDamageFly = true;
}

void soCameraModuleImpl::exitDamageFly(u32 index) {
    cmSubject* subject = m_cameraSubjectArray->at(index).getInstance();
    subject->m_isDamageFly = false;
}

void soCameraModuleImpl::setRun(u32 index) {
    cmSubject* subject = m_cameraSubjectArray->at(index).getInstance();
    subject->m_isRun = true;
}

void soCameraModuleImpl::exitRun(u32 index) {
    cmSubject* subject = m_cameraSubjectArray->at(index).getInstance();
    subject->m_isRun = false;
}

void soCameraModuleImpl::getSubjectRange(Rect2D* outRange, u32 index) const {
    cmSubject* subject = m_cameraSubjectArray->at(index).getInstance();
    outRange->m_left = subject->m_60.m_left;
    outRange->m_right = subject->m_60.m_right;
    outRange->m_up = subject->m_60.m_up;
    outRange->m_down = subject->m_60.m_down;
}

Vec3f soCameraModuleImpl::getSubjectPos(u32 index) {
    return m_cameraSubjectArray->at(index).getInstance()->m_pos;
}

float soCameraModuleImpl::getSubjectOffsetY(u32 index) const {
    soPostureModule& posture = m_moduleAccesser->getPostureModule();
    soCameraSubject& subject = m_cameraSubjectArray->at(index);
    float scale = posture.getScale();
    float y = subject.getCenterY();
    return y * scale;
}

soCameraSubject* soCameraModuleImpl::getSubject(u32 index) {
    return &m_cameraSubjectArray->at(index);
}

bool soCameraModuleImpl::isLocked() {
    return g_Stage->isCameraLocked();
}

void getScalingFactor(const Matrix* matrix, Vec3f* scale);

bool soCameraModuleImpl::isClipIn(bool isInternal) {
    if (m_cameraClipSphereSet == NULL) {
        return true;
    }
    u32 size = m_cameraClipSphereSet->m_size;
    gfCamera* camera;
    if (!isInternal) {
        camera = gfCameraManager::getManager()->getCamera(0);
    } else {
        camera = CameraController::getInstance()->getCameraInternal();
    }
    u32 i;
    float z;
    for (i = 0; i < size; i++) {
        soCameraClipSphere* const& sphere = m_cameraClipSphereSet->m_elements + i;
        nw4r::math::MTX34 nodeMtx;
        gfCamera::ClipSphere clipSphere;
        Vec3f scaling;
        float offsetZ = sphere->m_offset.m_z;
        float offsetY = sphere->m_offset.m_y;
        float offsetX = sphere->m_offset.m_x;
        Vec3f center = m_moduleAccesser->getModelModule().getNodeGlobalPosition(sphere->m_nodeId, &Vec3f(offsetX, offsetY, offsetZ), false, false);
        float radius = sphere->m_radius;
        m_moduleAccesser->getModelModule().getNodeGlobalMtx(sphere->m_nodeId, reinterpret_cast<Matrix*>(&nodeMtx), false);
        getScalingFactor(reinterpret_cast<Matrix*>(&nodeMtx), &scaling);
        float lengthSquared = scaling.m_z * scaling.m_z + (scaling.m_x * scaling.m_x + scaling.m_y * scaling.m_y);
        double absolute = __fabs(lengthSquared);
        float magnitude = absolute;
        float scale;
        if (magnitude <= 1.17549435e-38f) {
            scale = 0.0f;
        } else {
            scale = lengthSquared * rsqrtf(lengthSquared);
        }
        radius *= scale;
        if (radius < 0.00001f) {
            radius = 0.00001f;
        }
        z = center.m_z;
        float y = center.m_y;
        clipSphere.center.m_x = center.m_x;
        clipSphere.center.m_y = y;
        clipSphere.center.m_z = z;
        clipSphere.radius = radius;
        if (camera->isClipIn(&clipSphere) == true) {
            return true;
        }
    }
    return false;
}

bool soCameraModuleImpl::isClipInAll(bool isInternal) {
    if (m_cameraClipSphereSet == NULL) {
        return true;
    }
    u32 size = m_cameraClipSphereSet->m_size;
    gfCamera* camera;
    if (!isInternal) {
        camera = gfCameraManager::getManager()->getCamera(0);
    } else {
        camera = CameraController::getInstance()->getCameraInternal();
    }
    u32 i;
    float z;
    for (i = 0; i < size; i++) {
        soCameraClipSphere* const& sphere = m_cameraClipSphereSet->m_elements + i;
        nw4r::math::MTX34 nodeMtx;
        gfCamera::ClipSphere clipSphere;
        Vec3f scaling;
        float offsetZ = sphere->m_offset.m_z;
        float offsetY = sphere->m_offset.m_y;
        float offsetX = sphere->m_offset.m_x;
        Vec3f center = m_moduleAccesser->getModelModule().getNodeGlobalPosition(sphere->m_nodeId, &Vec3f(offsetX, offsetY, offsetZ), false, false);
        float radius = sphere->m_radius;
        m_moduleAccesser->getModelModule().getNodeGlobalMtx(sphere->m_nodeId, reinterpret_cast<Matrix*>(&nodeMtx), false);
        getScalingFactor(reinterpret_cast<Matrix*>(&nodeMtx), &scaling);
        float lengthSquared = scaling.m_z * scaling.m_z + (scaling.m_x * scaling.m_x + scaling.m_y * scaling.m_y);
        double absolute = __fabs(lengthSquared);
        float magnitude = absolute;
        float scale;
        if (magnitude <= 1.17549435e-38f) {
            scale = 0.0f;
        } else {
            scale = lengthSquared * rsqrtf(lengthSquared);
        }
        radius *= scale;
        if (radius < 0.00001f) {
            radius = 0.00001f;
        }
        z = center.m_z;
        float y = center.m_y;
        clipSphere.center.m_x = center.m_x;
        clipSphere.center.m_y = y;
        clipSphere.center.m_z = z;
        clipSphere.radius = radius;
        if (camera->isClipInAll(&clipSphere) == true) {
            return true;
        }
    }
    return false;
}

u8 soCameraModuleImpl::getClipOutStatus(bool isInternal) {
    if (m_cameraClipSphereSet == NULL) {
        return 0xFF;
    }
    u32 size = m_cameraClipSphereSet->m_size;
    gfCamera* camera;
    if (!isInternal) {
        camera = gfCameraManager::getManager()->getCamera(0);
    } else {
        camera = CameraController::getInstance()->getCameraInternal();
    }
    u32 i;
    float z;
    for (i = 0; i < size; i++) {
        soCameraClipSphere* const& sphere = m_cameraClipSphereSet->m_elements + i;
        nw4r::math::MTX34 nodeMtx;
        gfCamera::ClipSphere clipSphere;
        Vec3f scaling;
        float offsetZ = sphere->m_offset.m_z;
        float offsetY = sphere->m_offset.m_y;
        float offsetX = sphere->m_offset.m_x;
        Vec3f center = m_moduleAccesser->getModelModule().getNodeGlobalPosition(sphere->m_nodeId, &Vec3f(offsetX, offsetY, offsetZ), false, false);
        float radius = sphere->m_radius;
        m_moduleAccesser->getModelModule().getNodeGlobalMtx(sphere->m_nodeId, reinterpret_cast<Matrix*>(&nodeMtx), false);
        getScalingFactor(reinterpret_cast<Matrix*>(&nodeMtx), &scaling);
        float lengthSquared = scaling.m_z * scaling.m_z + (scaling.m_x * scaling.m_x + scaling.m_y * scaling.m_y);
        double absolute = __fabs(lengthSquared);
        float magnitude = absolute;
        float scale;
        if (magnitude <= 1.17549435e-38f) {
            scale = 0.0f;
        } else {
            scale = lengthSquared * rsqrtf(lengthSquared);
        }
        radius *= scale;
        if (radius < 0.00001f) {
            radius = 0.00001f;
        }
        z = center.m_z;
        float y = center.m_y;
        clipSphere.center.m_x = center.m_x;
        clipSphere.center.m_y = y;
        clipSphere.center.m_z = z;
        clipSphere.radius = radius;
        u8 status = camera->getClipOutStatus(&clipSphere);
        if (status != 0) {
            return status;
        }
    }
    return 0;
}

soCameraClipSphere* soCameraModuleImpl::getClipSphere(u32 index) {
    return &m_cameraClipSphereSet->elements()[index];
}

// Walks the clip spheres and works out each one's world center and scaled radius for the debug draw; the drawing itself
// is gone from the retail build, which leaves the calculation.
void soCameraModuleImpl::renderDebugClip() {
    if (m_cameraClipSphereSet != NULL && m_cameraClipSphereSet->m_elements != NULL && m_cameraClipSphereSet->m_size != 0) {
        gfCameraManager::getManager();
        u32 size = m_cameraClipSphereSet->m_size;
        u32 i;
        float z;
        for (i = 0; i < size; i++) {
            soCameraClipSphere* const& sphere = m_cameraClipSphereSet->m_elements + i;
            nw4r::math::MTX34 nodeMtx;
            gfCamera::ClipSphere clipSphere;
            Vec3f position;
            Vec3f scaling;
            float offsetZ = sphere->m_offset.m_z;
            float offsetY = sphere->m_offset.m_y;
            float offsetX = sphere->m_offset.m_x;
            Vec3f center = m_moduleAccesser->getModelModule().getNodeGlobalPosition(sphere->m_nodeId, &Vec3f(offsetX, offsetY, offsetZ), false, false);
            float radius = sphere->m_radius;
            m_moduleAccesser->getModelModule().getNodeGlobalMtx(sphere->m_nodeId, reinterpret_cast<Matrix*>(&nodeMtx), false);
            getScalingFactor(reinterpret_cast<Matrix*>(&nodeMtx), &scaling);
            float lengthSquared = scaling.m_z * scaling.m_z + (scaling.m_x * scaling.m_x + scaling.m_y * scaling.m_y);
            double absolute = __fabs(lengthSquared);
            float magnitude = absolute;
            float scale;
            if (magnitude <= 1.17549435e-38f) {
                scale = 0.0f;
            } else {
                scale = lengthSquared * rsqrtf(lengthSquared);
            }
            radius *= scale;
            if (radius < 0.00001f) {
                radius = 0.00001f;
            }
            z = center.m_z;
            float y = center.m_y;
            clipSphere.center.m_x = center.m_x;
            clipSphere.center.m_y = y;
            clipSphere.center.m_z = z;
            clipSphere.radius = radius;
            position = clipSphere.center;
            // BYTES: the draw colors are only left in the constant pool.
            GXColor fillColor = { 0x80, 0xC0, 0x40, 0x80 };
            GXColor lineColor = { 0x40, 0x60, 0x20, 0x80 };
        }
    }
}

void soCameraModuleImpl::getCameraRangeGlobalRect(Rect2D* outRange, u32 index) const {
    m_cameraSubjectArray->at(index).getCameraRangeGlobalRect(outRange);
}

void soCameraModuleImpl::setCameraRangeGlobalRect(Rect2D* range, soModuleAccesser* moduleAccesser, u32 index) {
    m_cameraSubjectArray->at(index).setCameraRangeGlobalRect(range, moduleAccesser);
}

void soCameraModuleImpl::setOffsetGlobalRectCenter(Rect2D* range, soModuleAccesser* moduleAccesser, u32 index) {
    m_cameraSubjectArray->at(index).setOffsetGlobalRectCenter(range, moduleAccesser);
}

bool soCameraModuleImpl::notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, int unk3) {
    s8 group = acmd->getGroup();
    if (!isObserv(group)) {
        return false;
    }
    if (acmd->getType() <= -1 || acmd->getType() >= 14) {
        return false;
    }
    if (soCameraModuleSimple::notifyEventAnimCmd(acmd, moduleAccesser, unk3) == true) {
        return true;
    }
    switch (acmd->getType()) {
    case 1:
        resetCameraRange(0);
        return true;
    case 2: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        Vec3f offset(0.0f, 0.0f, 0.0f);
        offset.m_x = acGetCmdArg(args, 0).getFloatData();
        offset.m_y = acGetCmdArg(args, 1).getFloatData();
        if (static_cast<const soArrayContractible<const acCmdArgConv>&>(args).size() >= 3) {
            offset.m_z = acGetCmdArg(args, 2).getFloatData();
        }
        bool isLr = true;
        if (static_cast<const soArrayContractible<const acCmdArgConv>&>(args).size() >= 4) {
            isLr = acGetCmdArg(args, 3).getBoolData();
        }
        if (isLr == true) {
            offset.m_x *= (m_moduleAccesser->getPostureModule().getLr() < 0.0f) ? -1 : 1;
        }
        addCameraRangeOffset(&offset, 0);
        return true;
    }
    case 3: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        Rect2D rect;
        rect.m_left = acGetCmdArg(args, 1).getFloatData();
        rect.m_right = acGetCmdArg(args, 0).getFloatData();
        rect.m_up = acGetCmdArg(args, 2).getFloatData();
        rect.m_down = acGetCmdArg(args, 3).getFloatData();
        addCameraRangeRect(&rect, 0);
        return true;
    }
    case 4: {
        u32 index = 0;
        int frame;
        acCmdArg frameArg;
        acmd->getArg(&frameArg, 0);
        if (frameArg.getArgType() == 5) {
            frame = soValueAccesser::getValueInt(moduleAccesser, frameArg.getValueIndexData(), 0);
        } else {
            frame = frameArg.getIntData();
        }
        acCmdArg indexArg;
        if (acmd->getArg(&indexArg, 1) == true && indexArg.getArgType() == 0) {
            index = indexArg.getIntData();
        }
        float zoom = 1.0f;
        acCmdArg zoomArg;
        if (acmd->getArg(&zoomArg, 2) == true && zoomArg.getArgType() == 1) {
            zoom = zoomArg.getFloatData();
        }
        Vec2f pos(0.0f, 0.0f);
        if (acmd->getArgNum() > 3) {
            acCmdArg xArg;
            if (acmd->getArg(&xArg, 3) == true && xArg.getArgType() == 1) {
                pos.m_x = 0.017453292f * xArg.getFloatData();
            }
            acCmdArg yArg;
            if (acmd->getArg(&yArg, 4) == true && yArg.getArgType() == 1) {
                pos.m_y = 0.017453292f * yArg.getFloatData();
            }
        }
        zoomIn(frame, index, pos, zoom);
        return true;
    }
    case 6: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        bool enable = acGetCmdArg(args, 0).getBoolData();
        int index = -1;
        if (static_cast<const soArrayContractible<const acCmdArgConv>&>(args).size() > 1) {
            if (acGetCmdArg(args, 1).getArgType() == 5) {
                index = soValueAccesser::getValueInt(moduleAccesser, acGetCmdArg(args, 1).getValueIndexData(), 0);
            } else if (acGetCmdArg(args, 1).getArgType() == 0) {
                index = acGetCmdArg(args, 1).getIntData();
            } else {
                return true;
            }
        }
        setEnableCamera(enable, index);
        return true;
    }
    case 7: {
        acCmdArg arg;
        acmd->getArg(&arg, 0);
        if (arg.getArgType() != 3) {
            return true;
        }
        setWhole(arg.getBoolData());
        return true;
    }
    case 8:
        zoomOut();
        return true;
    case 9:
        resetAll();
        return true;
    case 11:
        if (CameraController::getInstance() != NULL) {
            CameraController::getInstance()->setDisableZoomStart();
        }
        return true;
    case 12:
        if (CameraController::getInstance() != NULL) {
            CameraController::getInstance()->setDisableZoomEnd();
        }
        return true;
    case 13:
        unRegistCamera(0);
        return true;
    }
    return false;
}
