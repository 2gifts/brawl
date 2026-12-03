#define SO_LINK_MODULE_IMPL_FULL
#include <so/link/so_link_connection_server.h>
#include <so/link/so_link_module_impl.h>
#include <so/stageobject.h>
#include <types.h>

soLinkModuleImpl* soLinkNode::getLinkModule() {
    return m_linkModule;
}

void soLinkConnection::reset() {
    m_node.m_taskId = 0;
    m_node.m_linkModule = NULL;
    m_node.m_connection = this;
    m_parent.m_taskId = 0;
    m_parent.m_linkModule = NULL;
    m_parent.m_connection = this;
    m_attribute = 0;
    m_isLinked = false;
}

soLinkConnectionServer::~soLinkConnectionServer() { }

void soLinkConnectionServer::entry(utListNode* node) {
    if (isExistNode(node) == -1) {
        addTail(node);
    }
}

void soLinkConnectionServer::exit(utListNode* node) {
    if (isExistNode(node) != -1) {
        remove(node);
    }
}

soLinkConnectionServer lbl_27_bss_110;

// HYPOTHESIS: the notification record that fn_27_6AA44 (the link event dispatcher) takes: a kind and a flag.
struct soLinkEventData {
    u32 m_kind;
    u8 m_flag;
};
extern "C" void fn_27_6AA44(soLinkModuleImpl* module, soLinkModuleImpl* other, soLinkEventData* event, u32 id);

// HYPOTHESIS: the entries of the server list are the m_serverNode of the modules, followed by the module itself.
struct soLinkServerEntry : utListNode {
    soLinkModuleImpl* m_module;
};

bool soLinkConnectionServer::link(soLinkModuleImpl* child, int taskId, soLinkConnection* connection) {
    soLinkModuleImpl* parent;
    utListNode* node = getNode(0);
    while (node != NULL) {
        if (static_cast<u32>(taskId) == static_cast<soLinkServerEntry*>(node)->m_module->getOwner()->getTaskId()) {
            parent = static_cast<soLinkServerEntry*>(node)->m_module;
            goto done;
        }
        node = node->m_next;
    }
    parent = NULL;
done:
    if (parent != NULL) {
        connection->m_node.m_taskId = child->getOwner()->getTaskId();
        connection->m_node.m_linkModule = child;
        connection->m_parent.m_taskId = taskId;
        connection->m_parent.m_linkModule = parent;
        connection->m_isLinked = true;
        child->m_parents.addTail(&connection->m_parent);
        parent->m_nodes.addTail(&connection->m_node);
        u32 id = connection->m_id;
        soLinkEventData linked;
        linked.m_kind = 0x3B;
        linked.m_flag = false;
        fn_27_6AA44(parent, child, &linked, id);
        return true;
    }
    return false;
}

void soLinkConnectionServer::disconnect(soLinkConnection* connection) {
    soLinkModuleImpl* child = connection->m_node.m_linkModule;
    soLinkModuleImpl* parent = connection->m_parent.m_linkModule;
    child->onUnlink(connection->m_id);
    child->m_parents.remove(&connection->m_parent);
    parent->m_nodes.remove(&connection->m_node);
    connection->m_isLinked = false;
    u32 id = connection->m_id;
    connection->reset();
    soLinkEventData unlinked;
    unlinked.m_kind = 0x3D;
    unlinked.m_flag = false;
    fn_27_6AA44(child, parent, &unlinked, id);
    id = connection->m_id;
    soLinkEventData unlinkedParent;
    unlinkedParent.m_kind = 0x3C;
    unlinkedParent.m_flag = false;
    fn_27_6AA44(parent, child, &unlinkedParent, id);
}

#include <ut/ut_list.h>
// TODO: clean up, give variables real names
namespace jj_6F5F8 {

struct Object {
    u8 pad[0x14];
    utList incoming;
    utList outgoing;
};
struct Link {
    u8 pad[8];
    utListNode node;
    u32 source;
    Link* self1;
    Object* owner;
    utListNode node2;
    u32 target;
    Link* self2;
    Object* found;
    union {
        u32 flags;
        struct { u32 unused : 31; u32 active : 1; } bits;
    };
};
struct ListEntry : utListNode {
    u32 field8;
    Link* data;
};
struct Event {
    u32 type;
    u8 flag;
};
extern "C" void onUnlink__16soLinkModuleImplFi(Object*, u32);
extern "C" void fn_27_6AA44(Object*, Object*, Event*, u32);

extern "C" void disconnectAll__22soLinkConnectionServerFP16soLinkModuleImpl(void*, Object* obj) {
    Event e2;
    Event e1;
    while (*(s32*)((u8*)obj + 0x28) != 0) {
        Link* link = ((ListEntry*)obj->outgoing.getNode(0))->data;
        Object* owner = link->owner;
        Object* found = link->found;
        onUnlink__16soLinkModuleImplFi(owner, (link->flags >> 1) & 0x7f);
        owner->outgoing.remove(&link->node2);
        found->incoming.remove(&link->node);
        link->source = 0;
        link->owner = 0;
        link->self1 = link;
        link->target = 0;
        link->found = 0;
        link->self2 = link;
        link->bits.active = 0;
        u32 flags = link->flags;
        link->flags = (u8)flags;
        e1.type = 0x3d;
        e1.flag = 0;
        fn_27_6AA44(owner, found, &e1, (flags >> 1) & 0x7f);
        flags = (link->flags >> 1) & 0x7f;
        e2.type = 0x3c;
        e2.flag = 0;
        fn_27_6AA44(found, owner, &e2, flags);
    }
}
}

// TODO: clean up, give variables real names
namespace jj_6F6E8 {
struct Object { u8 pad[0x14]; utList incoming; utList outgoing; };
struct Link {
    u8 pad[8]; utListNode node; u32 source; Link* self1; Object* owner;
    utListNode node2; u32 target; Link* self2; Object* found;
    union { u32 flags; struct { u32 unused : 31; u32 active : 1; } bits; };
};
struct ListEntry : utListNode { u32 field8; Link* data; };
struct HeadEntry : utListNode { u32 field8; u32 fieldc; Object* data; };
struct Info { u8 pad[0x28]; u32 id; };
struct Event { u32 type; u8 flag; };
extern "C" Info* getOwner__16soLinkModuleImplFv(void*);
extern "C" void onUnlink__16soLinkModuleImplFi(Object*, u32);
extern "C" void fn_27_6AA44(Object*, Object*, Event*, u32);
extern "C" void fn_27_6F6E8(void*, Object* obj) {
    ListEntry* node;
    u32 id;
    Object* owner;
    Object* found;
    Link* link;
    Event e1;
    Event e2;
    while (*(s32*)((u8*)obj + 0x1c) != 0) {
        HeadEntry* head = (HeadEntry*)obj->incoming.getNode(0);
        id = getOwner__16soLinkModuleImplFv(obj)->id;
        node = (ListEntry*)head->data->outgoing.getNode(0);
        while (node) {
            link = node->data;
            if (link->target == id) {
                owner = link->owner;
                found = link->found;
                onUnlink__16soLinkModuleImplFi(owner, (link->flags >> 1) & 0x7f);
                owner->outgoing.remove(&link->node2);
                found->incoming.remove(&link->node);
                link->source = 0;
                link->owner = 0;
                link->self1 = link;
                link->target = 0;
                link->found = 0;
                link->self2 = link;
                link->bits.active = 0;
                u32 flags = link->flags;
                link->flags = (u8)flags;
                e1.type = 0x3d;
                e1.flag = 0;
                fn_27_6AA44(owner, found, &e1, (flags >> 1) & 0x7f);
                flags = (link->flags >> 1) & 0x7f;
                e2.type = 0x3c;
                e2.flag = 0;
                fn_27_6AA44(found, owner, &e2, flags);
            }
            node = (ListEntry*)node->m_next;
        }
    }
}
}

