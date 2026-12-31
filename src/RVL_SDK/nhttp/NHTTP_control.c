#include <revolution/NHTTP/nhttp_internal.h>

int addHdrList(void* list, void* bgn, const char* name, const char* value) {
    NHTTPHdrNode** headp = (NHTTPHdrNode**)list;
    int found = 0;
    NHTTPHdrNode* node = *headp;
    NHTTPHdrNode* neu;
    if (node != 0) {
        if (fn_80392CD4(name, node->name) != 0) {
            node = node->prev;
            while (node != *headp) {
                if (fn_80392CD4(name, node->name) == 0) {
                    found = 1;
                    break;
                }
                node = node->prev;
            }
        } else {
            found = 1;
        }
    }
    if (found != 0) {
        node->value = value;
    } else {
        neu = (NHTTPHdrNode*)NHTTPi_alloc(0x18, 4);
        if (neu == 0) {
            printf("failed to allocate memory\n");
            NHTTPi_SetError((NHTTPBgnEndInfo*)bgn, 1);
            return 0;
        }
        neu->name = name;
        neu->value = value;
        neu->extra = 0;
        neu->extra2 = 0;
        if (*headp != 0) {
            neu->next = (*headp)->next;
            neu->prev = *headp;
            (*headp)->next->prev = neu;
            (*headp)->next = neu;
        } else {
            neu->prev = neu;
            neu->next = neu;
            *headp = neu;
        }
    }
    return 1;
}

NHTTPLink* NHTTPi_getHdrFromList(NHTTPLink** list) {
    NHTTPLink* node = *list;
    if (node != 0) {
        if (node != node->next) {
            node->next->prev = node->prev;
            node->prev->next = node->next;
            *list = node->prev;
        } else {
            *list = 0;
        }
    }
    return node;
}

int NHTTP_AddHeaderField(NHTTPReqHeader* req, void* bgn, const char* name, const char* value) {
    if (req->state != 0) {
        return 0;
    }
    return addHdrList((u8*)req + 0x30, bgn, name, value);
}

// next character of the delimiter alphabet: 0-9, A-Z, a-z, then around again
static inline char incAscii(u8 c) {
    c++;
    if (c == 'z' + 1) c = '0';
    else if (c == 'Z' + 1) c = 'a';
    else if (c == '9' + 1) c = 'A';
    return c;
}

static inline int makeBoundary(NHTTPThreadRequest* req, const char* value, int length) {
    int i;
    char c;
    if (fn_80392E18(value, length, req->boundary + 2, 18) < 0) {
        return 1;
    }
        for (i = 19; i >= 2; i--) {
            for (c = req->boundary[i];;) {
                c = incAscii((u8)c);
                req->boundary[i] = c;
                if (c == nhttpMultipartBound[i]) break;
                if (fn_80392E18(value, length, req->boundary + 2, 18) < 0) {
                    return 1;
                }
            }
        }
    return 0;
}

int NHTTP_AddPostDataAscii(NHTTPThreadRequest* req, void* bgn, const char* name, const char* value) {
    int result = 0;
    int length = 0;
    int unique;
    if (req->state != 0) return 0;
    if (req->rawPost != 0) {
        printf("already called NHTTPAddPostDataRaw (exclusive fucntion)\n");
        return 0;
    }
    if (value != 0) length = NHTTPi_strlen(value);
    unique = makeBoundary(req, value, length);
    if (unique != 0) {
        result = addHdrList(&req->postData, bgn, name, value);
        if (result != 0) req->postData->next->extra = length;
    }
    return result;
}
