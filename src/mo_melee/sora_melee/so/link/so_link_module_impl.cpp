#define MT_VEC3F_SCALE_XY_IN_PLACE
#define SO_ANIM_CMD_ADDRESS_PACK_ARGS
#define SO_LINK_PHYSICS_SLOTS
#define SO_GLOW_MODULE_ATTACK_API
#define SO_LINK_MODULE_IMPL_FULL
#define SO_LINK_ANM_FILE_INT_INDEX
#define WN_ARTICLE_ANIMCMD_INT // the observer base has the int index too, so one function serves both notifyEventAnimCmd slots
#define SO_RESOURCE_MOTION_MODULE_ARGS
#define FT_ENTRY_UNIT // the event presenter lookup of ftEntry (one fresh read of the manage ID); onNotifyEvent has the same one
#include <so/link/so_link_module_impl.h>
#include <so/item/so_item_manage_module_impl.h>
#include <so/so_module_accesser.h>
#include <so/stageobject.h>
#include <types.h>
#include <so/color/so_color_blend_module_impl.h>
#include <so/controller/so_controller_module_impl.h>
#include <so/damage/so_damage_module_impl.h>
#include <so/stop/so_stop_module_impl.h>
#include <so/visibility/so_visibility_module_simple.h>
#include <so/param/so_param_customize_module_impl.h>
#include <so/resource/so_resource_module_impl.h>
#include <so/article/so_generate_article_manage_module.h>
#include <so/ground/so_ground_module_impl.h>
#include <so/glow/so_glow_module_simple.h>
#include <so/kinetic/so_kinetic_module_impl.h>
#include <so/shake/so_shake_module_simple.h>
#include <so/slow/so_slow_module_impl.h>
#include <so/camera/so_camera_module_impl.h>
#include <so/slope/so_slope_module_impl.h>
#include <so/event/so_event_manage_module_impl.h>
#include <so/so_module_hyp.h>

soLinkModuleImpl::soLinkModuleImpl(soModuleAccesser* moduleAccesser, soArray<soLinkConnection>* connections)
    : soAnimCmdEventObserver(5, static_cast<soEventManager&>(moduleAccesser->getEventManageModule()).getManageId()) {
    m_modelConstraintNo = -1;
    m_modelConstraintFlag.m_mask = 0;
    m_isModelConstraintMutual = false;
    m_anmFileTransactorLinkNo = -1;
    m_moduleAccesser = moduleAccesser;
    m_connections = connections;
    m_modelConstraintNode = -1;
    m_modelConstraintTargetNode = -1;
    m_serverNode.m_next = NULL;
    m_serverNode.m_prev = NULL;
    m_serverNodeOwner = this;
    for (s32 i = 0; i < m_connections->size(); i++) {
        soLinkConnection& connection = m_connections->at(i);
        connection.m_id = i;
        connection.reset();
    }
    m_nodes.m_tail = NULL;
    m_nodes.m_head = NULL;
    m_nodes.m_length = 0;
    m_parents.m_tail = NULL;
    m_parents.m_head = NULL;
    m_parents.m_length = 0;
}

soLinkModule::~soLinkModule() {
}

soLinkModuleImpl::~soLinkModuleImpl() {
    deactivate();
}

static inline float getVectorLength(const Vec3f& v) {
    float lengthSquared = v.m_x * v.m_x + v.m_y * v.m_y + v.m_z * v.m_z;
    float magnitude = __fabs(lengthSquared);
    if (magnitude <= 1.17549435e-38f) {
        return 0.0f;
    }
    return lengthSquared * rsqrtf(lengthSquared);
}

static inline Vec3f getCrossProduct(const Vec3f& a, const Vec3f& b) {
    Vec3f result;
    result.m_x = a.m_y * b.m_z - a.m_z * b.m_y;
    result.m_y = a.m_z * b.m_x - a.m_x * b.m_z;
    result.m_z = a.m_x * b.m_y - a.m_y * b.m_x;
    return result;
}

static inline void getMatrixColumn(const Matrix& mtx, int column, Vec3f* out) {
    out->set(mtx.m[0][column], mtx.m[1][column], mtx.m[2][column]);
}

// Shows a link event to the link observers (unit 7) of one stage object.
class soLinkEventPresenter : public soEventPresenter<soLinkEventObserver> {
public:
    soLinkEventPresenter(s16 manageId);
    virtual ~soLinkEventPresenter() { }

    void notify(soLinkEventArgs* args, soModuleAccesser* moduleAccesser, StageObject* sender, int linkNo);
};

// BYTES: the manage ID is read through the accessor here too, so the lookup shares the read of the contain test where the
// notify function is inlined. HYPOTHESIS: one spelling for every presenter; so_event_presenter.h reads the member.
template <>
inline void soEventPresenter<soLinkEventObserver>::lookupObserverListSub(soInstanceManagerFullProperty<soLinkEventObserver*>*& result) {
    s16 unitId = getPresenterUnitId();
    soEventManager* manager = soEventSystem::getInstance()->getManager(getPresenterManageId());
    if (manager->SO_EVENT_MANAGER_IS_EXIST(unitId) == 0) {
        result = NULL;
        return;
    }
    soEventUnitWrapper<soLinkEventObserver>* wrapper = dynamic_cast<soEventUnitWrapper<soLinkEventObserver>*>(manager->getEventUnit(unitId));
    result = (!wrapper) ? NULL : wrapper->getObserverListSub();
}

inline soLinkEventPresenter::soLinkEventPresenter(s16 manageId)
    : soEventPresenter<soLinkEventObserver>(manageId, 7, soEventPresenterLocalStore) { }

inline void soLinkEventPresenter::notify(soLinkEventArgs* args, soModuleAccesser* moduleAccesser, StageObject* sender, int linkNo) {
    soInstanceManagerFullProperty<soLinkEventObserver*>* list = getObserverList();
    for (int i = 0; i < (int)list->size(); i++) {
        list->atIndex(i)->notifyEventLink(args, moduleAccesser, sender, linkNo);
    }
}

// The deactivation events sent to both ends of every connection (soLinkEventArgs keeps its constructor protected).
struct soLinkDeactivateEvent : public soLinkEventArgs {
    soLinkDeactivateEvent(int eventKind) : soLinkEventArgs(eventKind) { }
};

// The events the anim cmd scripts send.
struct soLinkAnimCmdEvent : public soLinkEventArgs {
    soLinkAnimCmdEvent(int eventKind) : soLinkEventArgs(eventKind) { }
};

// Sends an event of an anim cmd script, which only gives its kind.
static inline void sendAnimCmdEventParents(soLinkModuleImpl* module, int connectionId, int eventKind) {
    soLinkAnimCmdEvent event(eventKind);
    module->sendEventParents(connectionId, event);
}

static inline void sendAnimCmdEventNodes(soLinkModuleImpl* module, int connectionId, int eventKind) {
    soLinkAnimCmdEvent event(eventKind);
    module->sendEventNodes(connectionId, event, 0);
}

// HYPOTHESIS: glow module slots past isGlow, named from the soLinkModuleImpl callers.
class soGlowModuleLinkView : public soGlowModule {
public:
    virtual int getWeaponGlowDefense();    // 0x24
    virtual int unk28();
    virtual int unk2C();
    virtual float getWeaponGlowEff();      // 0x30
    virtual float getWeaponGlowDamageMin(); // 0x34
    virtual float getWeaponGlowDamageMax(); // 0x38
    virtual int unk3C();
    virtual int unk40();
    virtual int unk44();
    virtual int unk48();
    virtual int unk4C();
    virtual int unk50();
    virtual int unk54();
    virtual int getGlowAttackAdd(soCollisionAttackData* data); // 0x58
    virtual int getGlowAttackData(soCollisionAttackData* data); // 0x5C
    virtual int unk60();
    virtual int getWeaponGlowAttack();     // 0x64
};

#define SO_PARENT_GLOW(index) (*reinterpret_cast<soGlowModuleLinkView*>(m_connections->at(index).m_parent.getLinkModule()->m_moduleAccesser->m_enumerationStart->m_glowModule))

#include <ut/ut_list.h>
#include <so/event/so_event_system.h>
void soLinkModuleImpl::activate() {
    g_soLinkConnectionServer.entry(&m_serverNode);
    unlinkAll();
    unlinkNodeAll();
}

// TODO: clean up, give variables real names
void soLinkModuleImpl::deactivate() {
    soLinkDeactivateEvent nodeEvent(StageObject::Link::Event_Deactivate_Node);
    sendEventParents(-1, nodeEvent);
    soLinkDeactivateEvent parentEvent(StageObject::Link::Event_Deactivate_Parent);
    sendEventNodes(-1, parentEvent, 0);
    unlinkAll();
    unlinkNodeAll();
    g_soLinkConnectionServer.exit(&m_serverNode);
}

StageObject* soLinkModuleImpl::getOwner() {
    return m_moduleAccesser->m_stageObject;
}

// TODO: clean up, give variables real names
bool soLinkModuleImpl::link(u32 index, int taskId) {
    return g_soLinkConnectionServer.link(this, taskId, &m_connections->at(index));
}

void soLinkModuleImpl::unlinkAll() {
    g_soLinkConnectionServer.disconnectAll(this);
}

void soLinkModuleImpl::unlinkNodeAll() {
    g_soLinkConnectionServer.disconnectNodeAll(this);
}

void soLinkModuleImpl::unlinkNode(u32 index) {
    soLinkNode* node = static_cast<soLinkNode*>(m_nodes.getNode(0));
    while (node != NULL) {
        soLinkNode* next = static_cast<soLinkNode*>(node->m_next);
        if (static_cast<int>(index) == static_cast<int>(node->m_connection->m_id)) {
            node->getLinkModule()->unlink(index);
        }
        node = next;
    }
}

void soLinkModuleImpl::unlink(u32 index) {
    g_soLinkConnectionServer.disconnect(&m_connections->at(index));
}

bool soLinkModuleImpl::isLink(int index) {
    if (index != -1) {
        return m_connections->at(index).m_isLinked;
    }
    return m_parents.m_length != 0;
}

bool soLinkModuleImpl::isLinked(int index) {
    if (index != -1) {
        for (soLinkNode* node = static_cast<soLinkNode*>(m_nodes.getNode(0)); node != NULL; node = static_cast<soLinkNode*>(node->m_next)) {
            if (index == static_cast<int>(node->m_connection->m_id)) {
                return true;
            }
        }
        return false;
    }
    return m_nodes.m_length != 0;
}

void soLinkModuleImpl::setAttribute(u32 index, soLinkConnection::Attribute attribute, bool enable) {
    soLinkConnection& connection = m_connections->at(index);
    if (enable == true) {
        connection.m_attribute |= 1 << attribute;
    } else {
        connection.m_attribute &= ~(1 << attribute);
    }
}

bool soLinkModuleImpl::chkAttribute(int index, soLinkConnection::Attribute attribute) {
    if (index >= 0) {
        u32 bit = 1 << attribute;
        u32 attr = m_connections->at(index).m_attribute;
        return (attr & bit) != 0;
    }
    if (isLink(-1)) {
        for (soLinkNode* node = static_cast<soLinkNode*>(m_parents.getNode(0)); node != NULL; node = static_cast<soLinkNode*>(node->m_next)) {
            if (node->m_connection->m_attribute & (1 << attribute)) {
                return true;
            }
        }
    }
    return false;
}

bool soLinkModuleImpl::chkLinkedAttribute(soLinkConnection::Attribute attribute) {
    for (soLinkNode* node = static_cast<soLinkNode*>(m_nodes.getNode(0)); node != NULL; node = static_cast<soLinkNode*>(node->m_next)) {
        if (node->m_connection->m_attribute & (1 << attribute)) {
            return true;
        }
    }
    return false;
}

void soLinkModuleImpl::onUnlink(int id) {
    if (isModelConstraint() && m_modelConstraintNo == id) {
        static_cast<soLinkModule*>(this)->removeModelConstraint(true);
    }
}

bool soLinkModuleImpl::isModelConstraint() {
    return m_modelConstraintNo != -1;
}

// Passes an event another link module sent on to the link observers of this module's owner.
void soLinkModuleImpl::onNotifyEvent(soLinkModuleImpl* sender, soLinkEventArgs* args, int linkNo) {
    int manageId = static_cast<soEventManager&>(m_moduleAccesser->getEventManageModule()).getManageId();
    soLinkEventPresenter presenter(manageId);
    StageObject* senderObject = sender->m_moduleAccesser->m_stageObject;
    presenter.notify(args, m_moduleAccesser, senderObject, linkNo);
}

// Sends a link event to the parents, over the connection with the given number (-1: over every connection).
void soLinkModuleImpl::sendEventParents(s32 connectionId, soLinkEventArgs& args) {
    soLinkNode* node = static_cast<soLinkNode*>(m_parents.getNode(0));
    if (node == NULL) {
        return;
    }
    // The receivers are collected first: an event can unlink its receiver.
    soLinkNode* receivers[64];
    int count = 0;
    if (connectionId == -1) {
        soLinkNode** out = receivers;
        while (node != NULL) {
            count++;
            *out++ = node;
            if (count >= 64) {
                break;
            }
            node = static_cast<soLinkNode*>(node->m_next);
        }
    } else {
        soLinkNode** out = receivers;
        while (node != NULL) {
            if (connectionId == static_cast<int>(node->m_connection->m_id)) {
                count++;
                *out++ = node;
                if (count >= 64) {
                    break;
                }
            }
            node = static_cast<soLinkNode*>(node->m_next);
        }
    }
    for (int i = 0; i < count; i++) {
        soLinkNode* current = receivers[i];
        if (current->m_connection->m_isLinked) {
            current->getLinkModule()->onNotifyEvent(this, &args, current->m_connection->m_id);
        }
    }
}

// Sends a link event to the children, over the connection with the given number (-1: over every connection) or over the
// connections that have one of the attributes.
void soLinkModuleImpl::sendEventNodes(s32 connectionId, const soLinkEventArgs& args, u32 attributeMask) {
    soLinkNode* node = static_cast<soLinkNode*>(m_nodes.getNode(0));
    if (node == NULL) {
        return;
    }
    soLinkNode* receivers[64];
    int count = 0;
    if (connectionId == -1) {
        soLinkNode** out = receivers;
        while (node != NULL) {
            if (attributeMask == 0 || (attributeMask & node->m_connection->m_attribute)) {
                count++;
                *out++ = node;
                if (count >= 64) {
                    break;
                }
            }
            node = static_cast<soLinkNode*>(node->m_next);
        }
    } else {
        soLinkNode** out = receivers;
        while (node != NULL) {
            soLinkConnection* connection = node->m_connection;
            if ((connectionId == static_cast<int>(connection->m_id) && attributeMask == 0) ||
                (attributeMask & connection->m_attribute)) {
                count++;
                *out++ = node;
                if (count >= 64) {
                    break;
                }
            }
            node = static_cast<soLinkNode*>(node->m_next);
        }
    }
    for (int i = 0; i < count; i++) {
        soLinkNode* current = receivers[i];
        if (current->m_connection->m_isLinked) {
            current->getLinkModule()->onNotifyEvent(this, const_cast<soLinkEventArgs*>(&args), current->m_connection->m_id);
        }
    }
}

// HYPOTHESIS: the walk reads the next node through a helper (its result is allocated before the event's values).
static inline soLinkNode* getNextNode(soLinkNode* node) {
    soLinkNode* next = static_cast<soLinkNode*>(node->m_next);
    return next;
}

// Sends a link event to one child object, over the connection with the given number (-1: over every connection to it).
void soLinkModuleImpl::sendEventNodes(s32 connectionId, int taskId, soLinkEventArgs& args) {
    soLinkNode* node = static_cast<soLinkNode*>(m_nodes.getNode(0));
    while (node != NULL) {
        soLinkNode* next = getNextNode(node);
        if ((connectionId == -1 || connectionId == static_cast<int>(node->m_connection->m_id)) && taskId == node->m_taskId) {
            node->getLinkModule()->onNotifyEvent(this, &args, node->m_connection->m_id);
        }
        node = next;
    }
}

StageObject* soLinkModuleImpl::getNode(u8 id) {
    for (soLinkNode* node = static_cast<soLinkNode*>(m_nodes.getNode(0)); node != NULL; node = static_cast<soLinkNode*>(node->m_next)) {
        if (id == static_cast<int>(node->m_connection->m_id)) {
            return node->getLinkModule()->getOwner();
        }
    }
    return NULL;
}

int soLinkModuleImpl::getNodeTaskId(u8 id) {
    for (soLinkNode* node = static_cast<soLinkNode*>(m_nodes.getNode(0)); node != NULL; node = static_cast<soLinkNode*>(node->m_next)) {
        if (id == static_cast<int>(node->m_connection->m_id)) {
            return node->getLinkModule()->getOwner()->m_taskId;
        }
    }
    return -1;
}

bool soLinkModuleImpl::isNodeDamageReaction(u8 id) {
    for (soLinkNode* node = static_cast<soLinkNode*>(m_nodes.getNode(0)); node != NULL; node = static_cast<soLinkNode*>(node->m_next)) {
        if (id == static_cast<int>(node->m_connection->m_id)) {
            return node->getLinkModule()->m_moduleAccesser->getDamageModule().isReaction();
        }
    }
    return false;
}

bool soLinkModuleImpl::isNodeDamageCaptureCut(u8 id) {
    for (soLinkNode* node = static_cast<soLinkNode*>(m_nodes.getNode(0)); node != NULL; node = static_cast<soLinkNode*>(node->m_next)) {
        if (id == static_cast<int>(node->m_connection->m_id)) {
            return node->getLinkModule()->m_moduleAccesser->getDamageModule().isCaptureCut();
        }
    }
    return false;
}

s8 soLinkModuleImpl::getParentModelLoupeNo(u32 index) const {
    return m_connections->at(index).m_parent.getLinkModule()->m_moduleAccesser->getModelModule().getLoupeNo();
}

StageObject* soLinkModuleImpl::getParent(u32 index) const {
    soLinkConnection& connection = m_connections->at(index);
    if (connection.m_isLinked) {
        return connection.m_parent.getLinkModule()->getOwner();
    }
    return NULL;
}

StageObject* soLinkModuleImpl::searchParent(int taskId) {
    for (soLinkNode* node = static_cast<soLinkNode*>(m_parents.getNode(0)); node != NULL; node = static_cast<soLinkNode*>(node->m_next)) {
        if (taskId == node->m_taskId) {
            return node->getLinkModule()->getOwner();
        }
    }
    return NULL;
}

StageObject* soLinkModuleImpl::searchParentAttr(soLinkConnection::Attribute attribute) {
    for (soLinkNode* node = static_cast<soLinkNode*>(m_parents.getNode(0)); node != NULL; node = static_cast<soLinkNode*>(node->m_next)) {
        if (node->m_connection->m_attribute & (1 << attribute)) {
            return node->getLinkModule()->getOwner();
        }
    }
    return NULL;
}

StageObject* soLinkModuleImpl::searchNode(int taskId) {
    for (soLinkNode* node = static_cast<soLinkNode*>(m_nodes.getNode(0)); node != NULL; node = static_cast<soLinkNode*>(node->m_next)) {
        if (taskId == node->m_taskId) {
            return node->getLinkModule()->getOwner();
        }
    }
    return NULL;
}

bool soLinkModuleImpl::chkLinkStop() {
    if (isLink(-1)) {
        for (soLinkNode* node = static_cast<soLinkNode*>(m_parents.getNode(0)); node != NULL; node = static_cast<soLinkNode*>(node->m_next)) {
            if (node->m_connection->m_attribute & (1 << soLinkConnection::Attribute_Reference_Parent_Stop)) {
                return node->getLinkModule()->m_moduleAccesser->getStopModule().isStop();
            }
        }
    }
    return false;
}

void soLinkModuleImpl::toLinkStop() {
    for (soLinkNode* node = static_cast<soLinkNode*>(m_nodes.getNode(0)); node != NULL; node = static_cast<soLinkNode*>(node->m_next)) {
        if (node->m_connection->m_attribute & (1 << soLinkConnection::Attribute_Reference_Parent_Stop)) {
            node->getLinkModule()->m_moduleAccesser->getStopModule().setLinkStop(1);
        }
    }
}

void soLinkModuleImpl::leaveLinkStop() {
    for (soLinkNode* node = static_cast<soLinkNode*>(m_nodes.getNode(0)); node != NULL; node = static_cast<soLinkNode*>(node->m_next)) {
        if (node->m_connection->m_attribute & (1 << soLinkConnection::Attribute_Reference_Parent_Stop)) {
            node->getLinkModule()->m_moduleAccesser->getStopModule().setLinkStop(0);
        }
    }
}

bool soLinkModuleImpl::isValidLinkStop() {
    if (isLink(-1)) {
        for (soLinkNode* node = static_cast<soLinkNode*>(m_parents.getNode(0)); node != NULL; node = static_cast<soLinkNode*>(node->m_next)) {
            if (node->m_connection->m_attribute & (1 << soLinkConnection::Attribute_Reference_Parent_Stop)) {
                return true;
            }
        }
    }
    return false;
}

bool soLinkModuleImpl::chkLinkShake(Vec2f* offset) {
    if (isLink(-1)) {
        for (soLinkNode* node = static_cast<soLinkNode*>(m_parents.getNode(0)); node != NULL; node = static_cast<soLinkNode*>(node->m_next)) {
            if (node->m_connection->m_attribute & (1 << soLinkConnection::Attribute_Reference_Parent_Shake)) {
                return reinterpret_cast<soShakeModule*>(node->getLinkModule()->m_moduleAccesser->m_enumerationStart->m_shakeModule)->getOffset(offset);
            }
        }
    }
    return false;
}

soColorBlend* soLinkModuleImpl::getLinkColorBlend() {
    if (isLink(-1)) {
        for (soLinkNode* node = static_cast<soLinkNode*>(m_parents.getNode(0)); node != NULL; node = static_cast<soLinkNode*>(node->m_next)) {
            if (node->m_connection->m_attribute & (1 << soLinkConnection::Attribute_Reference_Parent_Color_Blend)) {
                return node->getLinkModule()->m_moduleAccesser->getColorBlendModule().getColorBlend();
            }
        }
    }
    return NULL;
}

s8 soLinkModuleImpl::getLinkLightSet() {
    if (isLink(-1)) {
        for (soLinkNode* node = static_cast<soLinkNode*>(m_parents.getNode(0)); node != NULL; node = static_cast<soLinkNode*>(node->m_next)) {
            if (node->m_connection->m_attribute & (1 << soLinkConnection::Attribute_Reference_Parent_Light_Set)) {
                return node->getLinkModule()->m_moduleAccesser->getColorBlendModule().getLightSet();
            }
        }
    }
    return 0;
}

bool soLinkModuleImpl::chkLinkVisibility() {
    if (isLink(-1)) {
        for (soLinkNode* node = static_cast<soLinkNode*>(m_parents.getNode(0)); node != NULL; node = static_cast<soLinkNode*>(node->m_next)) {
            if (node->m_connection->m_attribute & (1 << soLinkConnection::Attribute_Reference_Parent_Visibility)) {
                return node->getLinkModule()->m_moduleAccesser->getVisibilityModule().isVisible();
            }
        }
    }
    return true;
}

soController* soLinkModuleImpl::getLinkController() {
    if (isLink(-1)) {
        for (soLinkNode* node = static_cast<soLinkNode*>(m_parents.getNode(0)); node != NULL; node = static_cast<soLinkNode*>(node->m_next)) {
            if (node->m_connection->m_attribute & (1 << soLinkConnection::Attribute_Reference_Parent_Unknown_4)) {
                return node->getLinkModule()->m_moduleAccesser->getControllerModule().getController();
            }
        }
    }
    return &g_soControllerNull;
}

float soLinkModuleImpl::getLinkScale() {
    if (isLink(-1)) {
        for (soLinkNode* node = static_cast<soLinkNode*>(m_parents.getNode(0)); node != NULL; node = static_cast<soLinkNode*>(node->m_next)) {
            if (node->m_connection->m_attribute & (1 << soLinkConnection::Attribute_Reference_Parent_Scale)) {
                return node->getLinkModule()->m_moduleAccesser->getPostureModule().getScale();
            }
        }
    }
    return 1.0f;
}

float soLinkModuleImpl::getParentScale(u32 index) const {
    return m_connections->at(index).m_parent.getLinkModule()->m_moduleAccesser->getPostureModule().getScale();
}

bool soLinkModuleImpl::isParentEnableSubColor(u32 index) const {
    return m_connections->at(index).m_parent.getLinkModule()->m_moduleAccesser->getColorBlendModule().isEnableSubColor();
}

GXColor soLinkModuleImpl::getParentSubColor(u32 index) const {
    return m_connections->at(index).m_parent.getLinkModule()->m_moduleAccesser->getColorBlendModule().getSubColor();
}

void soLinkModuleImpl::adjustLinkGroundCollision(int unk1, float* unk2) {
    for (soLinkNode* node = static_cast<soLinkNode*>(m_nodes.getNode(0)); node != NULL; node = static_cast<soLinkNode*>(node->m_next)) {
        if (node->m_connection->m_attribute & (1 << soLinkConnection::Attribute_Reference_Parent_Ground_Collision)) {
            node->getLinkModule()->getOwner()->adjustParentGroundCollision(unk1, unk2);
        }
    }
}

void soLinkModuleImpl::setConstraint2ndWind(u8 wind) {
    for (soLinkNode* node = static_cast<soLinkNode*>(m_nodes.getNode(0)); node != NULL; node = static_cast<soLinkNode*>(node->m_next)) {
        if (static_cast<soLinkModule*>(node->getLinkModule())->isModelConstraint() == true) {
            static_cast<soHyp::soPhysicsModuleHyp*>(node->getLinkModule()->m_moduleAccesser->m_enumerationStart->m_physicsModule)->unkD8(wind);
        }
    }
}

Vec3f soLinkModuleImpl::getParentModelNodeGlobalPosition(u32 index, u32 correctNodeId, bool p3) {
    return m_connections->at(index).m_parent.getLinkModule()->m_moduleAccesser->getModelModule().getNodeGlobalPosition(correctNodeId, p3);
}

Vec3f soLinkModuleImpl::getParentModelNodeGlobalPosition(u32 index, const char* nodeName, bool p3) {
    soLinkConnection& connection = m_connections->at(index);
    int nodeId = connection.m_parent.getLinkModule()->m_moduleAccesser->getModelModule().getNodeId(nodeName);
    return connection.m_parent.getLinkModule()->m_moduleAccesser->getModelModule().getNodeGlobalPosition(nodeId, p3);
}

float soLinkModuleImpl::getParentMotionFrame(u32 index) {
    return m_connections->at(index).m_parent.getLinkModule()->m_moduleAccesser->getMotionModule().getFrame();
}

SituationKind soLinkModuleImpl::getParentSituationKind(u32 index) {
    return m_connections->at(index).m_parent.getLinkModule()->m_moduleAccesser->getSituationModule().getKind();
}

float soLinkModuleImpl::getParentLr(u32 index) {
    return m_connections->at(index).m_parent.getLinkModule()->m_moduleAccesser->getPostureModule().getLr();
}

Vec2f soLinkModuleImpl::getParentSumSpeed(u32 index) {
    soLinkConnection& connection = m_connections->at(index);
    soKineticEnergy::AttributeFlag flag(1);
    return connection.m_parent.getLinkModule()->m_moduleAccesser->getKineticModule().getSumSpeed(flag);
}

int soLinkModuleImpl::getParentTaskId(u32 index) {
    return m_connections->at(index).m_parent.getLinkModule()->getOwner()->m_taskId;
}

Vec3f soLinkModuleImpl::getParentRot(u32 index) {
    return m_connections->at(index).m_parent.getLinkModule()->m_moduleAccesser->getPostureModule().getRot(0);
}

float soLinkModuleImpl::getParentDamage(u32 index) {
    return m_connections->at(index).m_parent.getLinkModule()->m_moduleAccesser->getDamageModule().getDamage(0);
}

float soLinkModuleImpl::getParentDamageReaction(u32 index) {
    return m_connections->at(index).m_parent.getLinkModule()->m_moduleAccesser->getDamageModule().getReaction(0);
}

float soLinkModuleImpl::getParentDamagePowerMax(u32 index) {
    return m_connections->at(index).m_parent.getLinkModule()->m_moduleAccesser->getDamageModule().getPowerMax(0);
}

bool soLinkModuleImpl::isParentDamageReaction(u32 index) {
    return m_connections->at(index).m_parent.getLinkModule()->m_moduleAccesser->getDamageModule().isReaction();
}

bool soLinkModuleImpl::isParentDamageCatchCut(u32 index) {
    return m_connections->at(index).m_parent.getLinkModule()->m_moduleAccesser->getDamageModule().isCatchCut();
}

int soLinkModuleImpl::getParentTotalHitStatus(u32 index) {
    return m_connections->at(index).m_parent.getLinkModule()->m_moduleAccesser->getCollisionHitModule().getTotalStatus(0);
}

void* soLinkModuleImpl::getParentAnmFile(u32 index, int fileIndex) {
    return m_connections->at(index).m_parent.getLinkModule()->getAnmFile(fileIndex);
}

float soLinkModuleImpl::getOwnerAttackPowerMulArticle(u32 index) const {
    return m_connections->at(index).m_parent.getLinkModule()->m_moduleAccesser->getParamCustomizeModule().getAttackPowerMulArticle();
}

bool soLinkModuleImpl::isParentEnableEnvMap(u32 index) const {
    return m_connections->at(index).m_parent.getLinkModule()->m_moduleAccesser->getModelModule().isEnvMap();
}

bool soLinkModuleImpl::isParentRefFB(u32 index) const {
    return m_connections->at(index).m_parent.getLinkModule()->m_moduleAccesser->getModelModule().isRefFB();
}

int soLinkModuleImpl::getParentTexResourceId(u32 index) const {
    return m_connections->at(index).m_parent.getLinkModule()->m_moduleAccesser->getResourceModule().getResourceIdAccesser()->getTexResId();
}

bool soLinkModuleImpl::isParentEffectSyncScale(u32 index) const {
    return m_connections->at(index).m_parent.getLinkModule()->m_moduleAccesser->getEffectModule().isSyncScale();
}

void soLinkModuleImpl::sendEnvMapNodes(bool enable) {
    for (soLinkNode* node = static_cast<soLinkNode*>(m_nodes.getNode(0)); node != NULL; node = static_cast<soLinkNode*>(node->m_next)) {
        if (node->m_connection->m_attribute & (1 << soLinkConnection::Attribute_Reference_Parent_Env_Map)) {
            node->getLinkModule()->m_moduleAccesser->getModelModule().switchEnvMap(enable);
        }
    }
}

bool soLinkModuleImpl::isParentGlow(u32 index) const {
    return SO_PARENT_GLOW(index).isGlow();
}

int soLinkModuleImpl::getParentGlowAttack(u32 index, soCollisionAttackData* data) const {
    return SO_PARENT_GLOW(index).getGlowAttackData(data);
}

int soLinkModuleImpl::getParentWeaponGlowAttack(u32 index) const {
    return SO_PARENT_GLOW(index).getWeaponGlowAttack();
}

int soLinkModuleImpl::getParentWeaponGlowDefense(u32 index) const {
    return SO_PARENT_GLOW(index).getWeaponGlowDefense();
}

int soLinkModuleImpl::getParentGlowAttackAdd(soCollisionAttackData* data) {
    if (isLink(-1)) {
        for (soLinkNode* node = static_cast<soLinkNode*>(m_parents.getNode(0)); node != NULL; node = static_cast<soLinkNode*>(node->m_next)) {
            if (node->m_connection->m_attribute & (1 << soLinkConnection::Attribute_Reference_Parent_Power_Up)) {
                return reinterpret_cast<soGlowModuleLinkView*>(node->getLinkModule()->m_moduleAccesser->m_enumerationStart->m_glowModule)->getGlowAttackAdd(data);
            }
        }
    }
    return 0;
}

float soLinkModuleImpl::getParentWeaponGlowEff(u32 index) const {
    return SO_PARENT_GLOW(index).getWeaponGlowEff();
}

float soLinkModuleImpl::getParentWeaponGlowDamageMin(u32 index) const {
    return SO_PARENT_GLOW(index).getWeaponGlowDamageMin();
}

float soLinkModuleImpl::getParentWeaponGlowDamageMax(u32 index) const {
    return SO_PARENT_GLOW(index).getWeaponGlowDamageMax();
}

void soLinkModuleImpl::setParentHitStopFrame(u32 index, u32 frame, bool unk) {
    m_connections->at(index).m_parent.getLinkModule()->m_moduleAccesser->getStopModule().setHitStop(static_cast<s32>(frame), unk);
}

void soLinkModuleImpl::setParentAttackerInfo(u32 index, StageObject* attacker) {
    soLinkConnection& connection = m_connections->at(index);
    soDamageAttackerInfo info;
    info.clear();
    connection.m_parent.getLinkModule()->m_moduleAccesser->getDamageModule().getAttackerInfo(&info);
    info.set(connection.m_parent.m_taskId, attacker);
    connection.m_parent.getLinkModule()->m_moduleAccesser->getDamageModule().restoreAttackerInfo(&info);
}

bool soLinkModuleImpl::getParentAttachItemVisibility(u32 index) const {
    return m_connections->at(index).m_parent.getLinkModule()->m_moduleAccesser->getItemManageModule().getAttachItemVisibility();
}

void* soLinkModuleImpl::getAnmFile(int fileIndex) {
    if (m_anmFileTransactorLinkNo != -1) {
        return getParentAnmFile(m_anmFileTransactorLinkNo, fileIndex);
    }
    return m_moduleAccesser->getResourceModule().getAnmFile(fileIndex, 0xFFFF, 0);
}

void soLinkModuleImpl::setAnmFileTransactorLinkNo(int no) {
    m_anmFileTransactorLinkNo = no;
}

soSlopeStatusParam::Status soLinkModuleImpl::getLinkSlopeStatus(int index) {
    if (index >= 0) {
        return static_cast<soSlopeModule*>(m_connections->at(index).m_parent.getLinkModule()->m_moduleAccesser->m_enumerationStart->m_slopeModule)->getStatus();
    }
    if (isLink(-1)) {
        for (soLinkNode* node = static_cast<soLinkNode*>(m_parents.getNode(0)); node != NULL; node = static_cast<soLinkNode*>(node->m_next)) {
            if (node->m_connection->m_attribute & (1 << soLinkConnection::Attribute_Reference_Parent_Slope)) {
                return static_cast<soSlopeModule*>(node->getLinkModule()->m_moduleAccesser->m_enumerationStart->m_slopeModule)->getStatus();
            }
        }
    }
    return static_cast<soSlopeStatusParam::Status>(0);
}

bool soLinkModuleImpl::getLinkSlopeRotation(int index, Vec3f* rotation) {
    rotation->m_x = rotation->m_y = rotation->m_z = 0.0f;
    if (index >= 0) {
        return getNodeRotation(index, 0, rotation);
    }
    if (isLink(-1)) {
        for (soLinkNode* node = static_cast<soLinkNode*>(m_parents.getNode(0)); node != NULL; node = static_cast<soLinkNode*>(node->m_next)) {
            if (node->m_connection->m_attribute & (1 << soLinkConnection::Attribute_Reference_Parent_Slope)) {
                Vec3f rot = node->m_connection->m_parent.getLinkModule()->m_moduleAccesser->getModelModule().getNodeGlobalRotation(0, false);
                rotation->m_x = rot.m_x;
                rotation->m_y = rot.m_y;
                rotation->m_z = rot.m_z;
                return true;
            }
        }
    }
    return false;
}

soArticle* soLinkModuleImpl::generateArticleLinkParents(u32 connectionIndex, int id, soModuleAccesser* moduleAccesser) {
    return m_connections->at(connectionIndex).m_parent.getLinkModule()->m_moduleAccesser->getGenerateArticleManageModule().generate(id, moduleAccesser, false);
}

void soLinkModuleImpl::getCmdAddressPackParents(u32 linkConnectionIndex, soArray<soAnimCmdAddressPack>* pack, int motionKind, short* ids) {
    soLinkModuleImpl* parent = m_connections->at(linkConnectionIndex).m_parent.getLinkModule();
    int linkNo = parent->m_anmFileTransactorLinkNo;
    if (linkNo != -1) {
        static_cast<soLinkModule*>(parent)->getCmdAddressPackParents(linkNo, pack, motionKind, ids);
    } else {
        parent->m_moduleAccesser->getAnimCmdModule().setAddressPackList(pack, motionKind, ids);
    }
}

bool soLinkModuleImpl::correctParent2ndBoth(u32 index, Vec3f* pos, float value) const {
    soLinkModuleImpl* parent = m_connections->at(index).m_parent.getLinkModule();
    return static_cast<soHyp::soPhysicsModuleHyp*>(parent->m_moduleAccesser->m_enumerationStart->m_physicsModule)->unk38(pos, value);
}

void soLinkModuleImpl::setModelConstraintPosOrt(u32 modelConstraintNo, int modelConstraintNode, int modelConstraintTargetNode, u16 modelConstraintFlag, bool modelConstraintAttribute) {
    u32 taskId;
    u32 parentTaskId;
    soLinkConnection& connection = m_connections->at(modelConstraintNo);
    int correctedNode = m_moduleAccesser->getModelModule().getCorrectNodeId(modelConstraintNode);
    m_moduleAccesser->getModelModule().getNodeGlobalPosition(correctedNode, false);
    m_moduleAccesser->getModelModule().clearSetUpMtx();
    soLinkModuleImpl* parentImpl = connection.m_parent.getLinkModule();
    soLinkModule* parent = parentImpl;
    m_modelConstraintNo = modelConstraintNo;
    m_modelConstraintNode = correctedNode;
    m_modelConstraintTargetNode = parentImpl->m_moduleAccesser->getModelModule().getCorrectNodeId(modelConstraintTargetNode);
    m_modelConstraintFlag.m_mask = modelConstraintFlag;
    if (parent->isModelConstraint() == true && (taskId = getOwner()->m_taskId, parentTaskId = parent->getParentTaskId(parent->getModelConstraintNo()), parentTaskId == taskId)) {
        m_isModelConstraintMutual = true;
    } else {
        m_isModelConstraintMutual = false;
    }
    static_cast<soLinkModule*>(this)->setModelConstraintAttribute(modelConstraintNo, modelConstraintAttribute);
}

u32 soLinkModuleImpl::getModelConstraintNo() {
    return m_modelConstraintNo;
}

void soLinkModuleImpl::setModelConstraintPosOrt(u32 modelConstraintNo, int modelConstraintNode, const char* modelConstraintTargetNode, u16 modelConstraintFlag, bool modelConstraintAttribute) {
    u32 nodeId = m_connections->at(modelConstraintNo).m_parent.getLinkModule()->m_moduleAccesser->getModelModule().getNodeId(modelConstraintTargetNode);
    if (nodeId != 0xFFFFFFFF) {
        static_cast<soLinkModule*>(this)->setModelConstraintPosOrt(modelConstraintNo, modelConstraintNode, nodeId, modelConstraintFlag, modelConstraintAttribute);
    }
}

void soLinkModuleImpl::removeModelConstraint(bool resetParent) {
    if (!static_cast<soLinkModule*>(this)->isModelConstraint()) {
        return;
    }
    soLinkConnection& connection = m_connections->at(m_modelConstraintNo);
    static_cast<soLinkModule*>(this)->setModelConstraintAttribute(m_modelConstraintNo, false);
    m_modelConstraintNo = -1;
    m_modelConstraintNode = -1;
    m_modelConstraintTargetNode = -1;
    m_modelConstraintFlag.m_mask = 0;
    m_isModelConstraintMutual = false;
    if (resetParent == true) {
        if (!connection.m_parent.getLinkModule()->m_moduleAccesser->getGroundModule().isNull()) {
            Vec2f center = connection.m_parent.getLinkModule()->m_moduleAccesser->getGroundModule().getCenterPos(0);
            Vec3f pos;
            pos.m_x = center.m_x;
            pos.m_y = center.m_y;
            pos.m_z = 0.0f;
            m_moduleAccesser->getGroundModule().relocate(reinterpret_cast<Vec2f*>(&pos), 0);
        }
    }
    m_moduleAccesser->getModelModule().clearSetUpMtx();
}

void soLinkModuleImpl::setModelConstraintAttribute(u32 index, bool enable) {
    soLinkConnection& connection = m_connections->at(index);
    if (enable == true) {
        connection.m_attribute |= 1 << soLinkConnection::Attribute_Reference_Parent_Stop;
    } else {
        connection.m_attribute &= ~(1 << soLinkConnection::Attribute_Reference_Parent_Stop);
    }
    if (enable == true) {
        connection.m_attribute |= 1 << soLinkConnection::Attribute_Reference_Parent_Shake;
    } else {
        connection.m_attribute &= ~(1 << soLinkConnection::Attribute_Reference_Parent_Shake);
    }
    if (enable == true) {
        connection.m_attribute |= 1 << soLinkConnection::Attribute_Reference_Parent_Color_Blend;
    } else {
        connection.m_attribute &= ~(1 << soLinkConnection::Attribute_Reference_Parent_Color_Blend);
    }
    if (enable == true) {
        connection.m_attribute |= 1 << soLinkConnection::Attribute_Reference_Parent_Visibility;
    } else {
        connection.m_attribute &= ~(1 << soLinkConnection::Attribute_Reference_Parent_Visibility);
    }
    if (enable == true) {
        connection.m_attribute |= 1 << 13;
    } else {
        connection.m_attribute &= ~(1 << 13);
    }
    if (enable == true) {
        connection.m_attribute |= 1 << 14;
    } else {
        connection.m_attribute &= ~(1 << 14);
    }
}

void soLinkModuleImpl::adjustModelConstraintPosture(u16 flags, Vec3f* rot, const Vec3f* pos) {
    Matrix mtx(true);
    static_cast<soLinkModule*>(this)->getModelConstraintTargetNodeWorldMtx(&mtx, false);
    if ((flags & 1) != 0) {
        Vec3f outPos;
        mtx.mulPos(rot, &outPos);
        m_moduleAccesser->getPostureModule().setPos(&outPos);
    }
    if ((flags & 2) != 0) {
        Vec3f outRot;
        mtx.getRotate(&outRot);
        outRot.m_x = 57.29578f * outRot.m_x;
        outRot.m_y = 57.29578f * outRot.m_y;
        outRot.m_z = 57.29578f * outRot.m_z;
        Vec3fAdd(&outRot, &outRot, pos);
        m_moduleAccesser->getPostureModule().setRot(&outRot, 0);
    }
}

void soLinkModuleImpl::getModelConstraintTargetNodeWorldMtx(Matrix* mtx, bool unk) {
    m_connections->at(m_modelConstraintNo).m_parent.getLinkModule()->m_moduleAccesser->getModelModule().getNodeGlobalMtx(m_modelConstraintTargetNode, mtx, unk);
}

Vec3f soLinkModuleImpl::getModelConstraintTargetNodePosition() {
    return m_connections->at(m_modelConstraintNo).m_parent.getLinkModule()->m_moduleAccesser->getModelModule().getNodeGlobalPosition(m_modelConstraintTargetNode, false);
}

Vec3f soLinkModuleImpl::getModelConstraintNodeGlobalPosition(u32 nodeIndex) {
    return m_connections->at(m_modelConstraintNo).m_parent.getLinkModule()->m_moduleAccesser->getModelModule().getNodeGlobalPosition(nodeIndex, false);
}

Vec3f soLinkModuleImpl::getModelConstraintNodeGlobalPositionRecursive(u32 nodeIndex) {
    soModuleAccesser* accesser = m_connections->at(m_modelConstraintNo).m_parent.getLinkModule()->m_moduleAccesser;
    soLinkModule& link = accesser->getLinkModule();
    if (link.isModelConstraint() == true && !link.isModelConstraintMutual()) {
        return link.getModelConstraintNodeGlobalPositionRecursive(nodeIndex);
    }
    return accesser->getModelModule().getNodeGlobalPosition(nodeIndex, false);
}

Vec3f soLinkModuleImpl::getModelConstraintTargetNodeRotation() {
    return m_connections->at(m_modelConstraintNo).m_parent.getLinkModule()->m_moduleAccesser->getModelModule().getNodeGlobalRotation(m_modelConstraintTargetNode, false);
}

bool soLinkModuleImpl::isValidParentShape(u32 index) {
    return !m_connections->at(index).m_parent.getLinkModule()->m_moduleAccesser->getGroundModule().isNull();
}

Vec2f soLinkModuleImpl::getParentShapeCenterPos(u32 index) {
    return m_connections->at(index).m_parent.getLinkModule()->m_moduleAccesser->getGroundModule().getCenterPos(0);
}

bool soLinkModuleImpl::getParentShapeCenterPosTaskId(int taskId, Vec2f* outCenterPos) {
    for (soLinkNode* node = static_cast<soLinkNode*>(m_parents.getNode(0)); node != NULL; node = static_cast<soLinkNode*>(node->m_next)) {
        soLinkNode& parent = node->m_connection->m_parent;
        if (taskId == parent.m_taskId) {
            *outCenterPos = parent.getLinkModule()->m_moduleAccesser->getGroundModule().getCenterPos(0);
            return true;
        }
        if (parent.getLinkModule()->m_moduleAccesser->getLinkModule().getParentShapeCenterPosTaskId(taskId, outCenterPos) == true) {
            return true;
        }
    }
    return false;
}

bool soLinkModuleImpl::setUpModelConstraintTargetMtx() {
    soLinkConnection& connection = m_connections->at(m_modelConstraintNo);
    if (connection.m_parent.getLinkModule()->m_moduleAccesser->getLinkModule().isModelConstraint() == true) {
        connection.m_parent.getLinkModule()->m_moduleAccesser->getLinkModule().setUpModelConstraintTargetMtx();
    }
    connection.m_parent.getLinkModule()->m_moduleAccesser->getModelModule().setUpMtx(m_modelConstraintTargetNode);
    return true;
}

void soLinkModuleImpl::setModelConstraintNode(int node) {
    m_modelConstraintNode = node;
}

void soLinkModuleImpl::setModelConstraintTargetNode(int node) {
    m_modelConstraintTargetNode = node;
}

// Fills the matrix the constrained model is drawn with, from the parts of the target node's matrix the constraint uses.
void soLinkModuleImpl::calcModelConstraintNodeMtx(Matrix* mtx, bool unk) const {
    if ((m_modelConstraintFlag.m_mask & 8) != 0) {
        const_cast<soLinkModuleImpl*>(this)->getModelConstraintTargetNodeWorldMtx(mtx, unk);
        return;
    }
    Matrix target(true);
    const_cast<soLinkModuleImpl*>(this)->getModelConstraintTargetNodeWorldMtx(&target, unk);
    mtx->setIdentity();
    if ((m_modelConstraintFlag.m_mask & 1) != 0) {
        Vec3f pos = target.getTranslation();
        mtx->m[0][3] = pos.m_x;
        mtx->m[1][3] = pos.m_y;
        mtx->m[2][3] = pos.m_z;
    }
    if ((m_modelConstraintFlag.m_mask & 2) != 0) {
        // The target's up and forward axes without their scale; the side axis is rebuilt from them.
        Vec3f forward;
        Vec3f up;
        getMatrixColumn(target, 1, &up);
        getMatrixColumn(target, 2, &forward);
        float upLength = getVectorLength(up);
        float forwardLength = getVectorLength(forward);
        if (!(upLength < 0.00001f) && !(forwardLength < 0.00001f)) {
            Vec3fScale(&up, &up, 1.0f / upLength);
            mtx->m[0][1] = up.m_x;
            mtx->m[1][1] = up.m_y;
            mtx->m[2][1] = up.m_z;
            Vec3fScale(&forward, &forward, 1.0f / forwardLength);
            Vec3f side = getCrossProduct(up, forward);
            side.normalize();
            mtx->m[0][0] = side.m_x;
            mtx->m[1][0] = side.m_y;
            mtx->m[2][0] = side.m_z;
            forward = getCrossProduct(side, up);
            forward.normalize();
            mtx->m[0][2] = forward.m_x;
            mtx->m[1][2] = forward.m_y;
            mtx->m[2][2] = forward.m_z;
        }
    }
    if ((m_modelConstraintFlag.m_mask & 4) != 0) {
        Vec3f rot = m_moduleAccesser->getPostureModule().getRot(0);
        rot.m_y += m_moduleAccesser->getPostureModule().getRotYLr();
        rot.m_x = 0.017453292f * rot.m_x;
        rot.m_y = 0.017453292f * rot.m_y;
        rot.m_z = 0.017453292f * rot.m_z;
        mtx->rot(&rot);
    }
}

bool soLinkModuleImpl::getNodeRotation(u32 index, u32 nodeIndex, Vec3f* rotation) const {
    rotation->m_x = rotation->m_y = rotation->m_z = 0.0f;
    Vec3f rot = m_connections->at(index).m_parent.getLinkModule()->m_moduleAccesser->getModelModule().getNodeGlobalRotation(nodeIndex, false);
    rotation->m_x = rot.m_x;
    rotation->m_y = rot.m_y;
    rotation->m_z = rot.m_z;
    return true;
}

float soLinkModuleImpl::getConstraintModelScale() {
    if (isLink(-1)) {
        for (soLinkNode* node = static_cast<soLinkNode*>(m_parents.getNode(0)); node != NULL; node = static_cast<soLinkNode*>(node->m_next)) {
            if (node->m_connection->m_attribute & (1 << soLinkConnection::Attribute_Reference_Parent_Model_Scale)) {
                return node->getLinkModule()->m_moduleAccesser->getModelModule().getScale();
            }
        }
    }
    return 1.0f;
}

// HYPOTHESIS: attribute 0xD is the slow-motion reference (no other query tests it).
bool soLinkModuleImpl::isLinkParentSlow(int index) {
    if (index >= 0) {
        return m_connections->at(index).m_parent.getLinkModule()->m_moduleAccesser->getSlowModule().isSlow();
    }
    if (isLink(-1)) {
        for (soLinkNode* node = static_cast<soLinkNode*>(m_parents.getNode(0)); node != NULL; node = static_cast<soLinkNode*>(node->m_next)) {
            if (node->m_connection->m_attribute & (1 << 13)) {
                return node->getLinkModule()->m_moduleAccesser->getSlowModule().isSlow();
            }
        }
    }
    return false;
}

bool soLinkModuleImpl::getLinkParentSlowInfo(float* rate, bool* isSkip, int index) {
    if (index >= 0) {
        soLinkConnection& connection = m_connections->at(index);
        *rate = connection.m_parent.getLinkModule()->m_moduleAccesser->getSlowModule().getRate();
        *isSkip = connection.m_parent.getLinkModule()->m_moduleAccesser->getSlowModule().isSkip();
        return true;
    }
    if (isLink(-1)) {
        for (soLinkNode* node = static_cast<soLinkNode*>(m_parents.getNode(0)); node != NULL; node = static_cast<soLinkNode*>(node->m_next)) {
            if (node->m_connection->m_attribute & (1 << 13)) {
                *rate = node->getLinkModule()->m_moduleAccesser->getSlowModule().getRate();
                *isSkip = node->getLinkModule()->m_moduleAccesser->getSlowModule().isSkip();
                return true;
            }
        }
    }
    return false;
}

void soLinkModuleImpl::getLinkParentCameraInfo(u32 index, u8* playerNo, u8* pri, u8* advPri) const {
    soLinkConnection& connection = m_connections->at(index);
    *playerNo = connection.m_parent.getLinkModule()->m_moduleAccesser->getCameraModule().getPlayerNo(0);
    *pri = connection.m_parent.getLinkModule()->m_moduleAccesser->getCameraModule().getPri(0);
    *advPri = connection.m_parent.getLinkModule()->m_moduleAccesser->getCameraModule().getAdvPri(0);
}

bool soLinkModuleImpl::isNodeGroundCrush(float p1) {
    for (soLinkNode* node = static_cast<soLinkNode*>(m_nodes.getNode(0)); node != NULL; node = static_cast<soLinkNode*>(node->m_next)) {
        if (node->m_connection->m_attribute & (1 << soLinkConnection::Attribute_Reference_Parent_Ground_Crush)) {
            if (node->getLinkModule()->m_moduleAccesser->getGroundModule().isCrush(p1, 0) == true) {
                return true;
            }
        }
    }
    return false;
}

void soLinkModuleImpl::setNodeScalePowerMul(float mul) {
    for (soLinkNode* node = static_cast<soLinkNode*>(m_nodes.getNode(0)); node != NULL; node = static_cast<soLinkNode*>(node->m_next)) {
        if (node->m_connection->m_attribute & (1 << soLinkConnection::Attribute_Reference_Parent_Scale_Power_Mul)) {
            node->getLinkModule()->m_moduleAccesser->getParamCustomizeModule().setAttackPowerMulScale(mul);
        }
    }
}

// The link commands of the anim cmd scripts (HYPOTHESIS: the names of the arguments, from the calls they feed).
bool soLinkModuleImpl::notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, int unk3) {
    s8 group = acmd->getGroup();
    if (!isObserv(group)) {
        return false;
    }
    if (acmd->getType() <= -1 || acmd->getType() >= 10) {
        return false;
    }
    int value;
    switch (acmd->getType()) {
    case 0: {
        acCmdArg constraintNo;
        if (!acmd->getArg(&constraintNo, 0)) return true;
        int no = constraintNo.getIntData();
        acCmdArg nodeArg;
        if (!acmd->getArg(&nodeArg, 1)) return true;
        value = nodeArg.getIntData();
        acCmdArg targetArg;
        if (!acmd->getArg(&targetArg, 2)) return true;
        int target = targetArg.getIntData();
        acCmdArg flagArg;
        int flag = 3;
        if (acmd->getArg(&flagArg, 3) == true) {
            if (flagArg.getArgType() == 0) {
                flag = static_cast<u16>(flagArg.getIntData());
            }
        }
        setModelConstraintPosOrt(no, value, target, flag, true);
        return true;
    }
    case 1: {
        if (acmd->getArgNum() <= 0) {
            removeModelConstraint(true);
        } else {
            acCmdArg arg;
            if (!acmd->getArg(&arg, 0)) return true;
            removeModelConstraint(arg.getBoolData());
        }
        return true;
    }
    case 2: {
        Vec3f rot(0.0f, 0.0f, 0.0f);
        Vec3f pos(0.0f, 0.0f, 0.0f);
        adjustModelConstraintPosture(&rot, &pos);
        moduleAccesser->m_stageObject->updateNodeSRT();
        return true;
    }
    case 3: {
        acCmdArg noArg;
        if (!acmd->getArg(&noArg, 0)) return true;
        value = noArg.getIntData();
        acCmdArg kindArg;
        if (!acmd->getArg(&kindArg, 1)) return true;
        int kind = kindArg.getIntData();
        sendAnimCmdEventParents(this, value, kind);
        return true;
    }
    case 4: {
        acCmdArg noArg;
        if (!acmd->getArg(&noArg, 0) || noArg.getArgType() != 0) return true;
        acCmdArg kindArg;
        if (!acmd->getArg(&kindArg, 1) || kindArg.getArgType() != 0) return true;
        int no = noArg.getIntData();
        sendAnimCmdEventNodes(this, no, kindArg.getIntData());
        return true;
    }
    case 5:
    case 6: {
        bool enable;
        acCmdArg indexArg;
        if (!acmd->getArg(&indexArg, 0)) return true;
        int index = indexArg.getIntData();
        acCmdArg attributeArg;
        if (!acmd->getArg(&attributeArg, 1)) return true;
        int attribute = attributeArg.getIntData();
        enable = true;
        if (acmd->getType() == 6) enable = false;
        setAttribute(index, static_cast<soLinkConnection::Attribute>(attribute), enable);
        return true;
    }
    case 7: {
        acCmdArg arg;
        if (!acmd->getArg(&arg, 0)) return true;
        unlink(arg.getIntData());
        return true;
    }
    case 8: {
        acCmdArg arg;
        if (!acmd->getArg(&arg, 0)) return true;
        setModelConstraintNode(arg.getIntData());
        return true;
    }
    case 9: {
        acCmdArg arg;
        if (!acmd->getArg(&arg, 0)) return true;
        setModelConstraintTargetNode(arg.getIntData());
        return true;
    }
    default:
        return false;
    }
}

bool soLinkModuleImpl::isObserv(char group) {
    return group == 15;
}

void soLinkModuleImpl::adjustModelConstraintPosture(Vec3f* rot, Vec3f* pos) {
    static_cast<soLinkModule*>(this)->adjustModelConstraintPosture(m_modelConstraintFlag.m_mask, rot, pos);
}

bool soLinkModuleImpl::isModelConstraintMutual() {
    return m_isModelConstraintMutual;
}

int soLinkModuleImpl::getModelConstraintNode() {
    return m_modelConstraintNode;
}

void soLinkModuleImpl::offModelConstraintFlag(u16 flag) {
    m_modelConstraintFlag.m_mask &= ~flag;
}

void soLinkModuleImpl::setModelConstraintFlag(u16 flag) {
    m_modelConstraintFlag.m_mask = flag;
}

u16 soLinkModuleImpl::getModelConstraintFlag() {
    return m_modelConstraintFlag.m_mask;
}

