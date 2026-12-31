#include <revolution/NHTTP/nhttp_internal.h>

void NHTTPi_InitListInfo(NHTTPListInfo* list) {
    list->head = 0;
    list->tail = 0;
}

// NHTTPi_setReqQueue. Returns the id stored on the new node, or -1.
int fn_803906BC(void* list, void* data) {
    u8* node;
    u8* lp = (u8*)list;
    int id = -1;
    node = (u8*)NHTTPi_alloc(0x14, 4);
    if (node != 0) {
        s32 count;
        if (*(u8**)lp != 0) {
            *(u8**)node = **(u8***)lp;
            *(u8**)(node + 4) = *(u8**)lp;
            *(u8**)(*(u8**)(*(u8**)lp) + 4) = node;
            **(u8***)lp = node;
        } else {
            *(u8**)node = node;
            *(u8**)(node + 4) = node;
            *(u8**)lp = node;
        }
        count = *(s32*)(lp + 4);
        *(s32*)(node + 8) = count;
        *(s32*)(lp + 4) = count + 1;
        *(void**)(node + 0xc) = data;
        *(s32*)(node + 0x10) = -1;
        id = *(s32*)(node + 8);
        if (*(s32*)(lp + 4) < 0) {
            *(s32*)(lp + 4) = 0;
        }
    }
    return id;
}

int NHTTPi_freeReqQueue(NHTTPLink** list, int arg, void* data) {
    NHTTPLink* n;
    NHTTPLink* head;
    int ret = 0;
    NHTTPLink* found = 0;
    s32 id = (s32)data;
    head = *list;
    if (head != 0) {
        if ((s32)head->data == id) {
            found = head;
        } else {
            n = head->prev;
            while (n != head) {
                if ((s32)n->data == id) {
                    found = n;
                    break;
                }
                n = n->prev;
            }
        }
    }
    if (found != 0) {
        void* conn;
        if (head != head->next) {
            found->next->prev = found->prev;
            found->prev->next = found->next;
            if (*list == found) {
                *list = found->prev;
            }
        } else {
            *list = 0;
        }
        conn = NHTTPi_Request2Connection(arg, *(int*)((u8*)found + 0xc));
        fn_80391888((void*)arg, *(void**)((u8*)found + 0xc));
        NHTTPi_free(found);
        if (conn != 0) {
            *(s32*)((u8*)conn + 4) = 8;
            fn_803974A4((void*)arg, conn);
        }
        ret = 1;
    }
    return ret;
}

void NHTTPi_allFreeReqQueue(NHTTPLink** list, int arg) {
    while (*list != 0) {
        NHTTPi_freeReqQueue(list, arg, (*list)->data);
    }
}

NHTTPLink* NHTTPi_getReqFromReqQueue(NHTTPLink** list) {
    return NHTTPi_getHdrFromList(list);
}
