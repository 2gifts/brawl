#ifndef NHTTP_INTERNAL_H
#define NHTTP_INTERNAL_H

// The interface between the source files of the NHTTP library. The original SDK builds them as separate objects.
// HYPOTHESIS: file names, except NHTTP_bgnend.c, NHTTP_os_RVL.c and d_nhttp.c, which the library's own strings name.
// Many of the function bodies are taken from https://github.com/jj-link/brawl.
// TODO: clean up. Most of the library pokes request/response/connection structs through raw byte offsets
// (*(s32*)(req + 0xcc) etc.). Define NHTTPRequest/NHTTPResponse/NHTTPConn structs with named fields and rewrite the
// accesses, then re-verify codegen.
#include <types.h>
#include <stdio.h>
#include <string.h>
#include <revolution/OS/OSMessage.h>
#include <revolution/OS/OSMutex.h>
#include <revolution/NHTTP/d_nhttp.h>

// BYTES: every call between two functions of one source file stays a call in the original (NHTTP_thread.c, d_nhttp.c).
#pragma auto_inline off

// HYPOTHESIS: begin/end block inside the NHTTP system object. Offsets are the ones the stores use.
typedef struct NHTTPBgnEndInfo {
    u8 pad[0x7c4];
    void* alloc;     // HYPOTHESIS: allocator callback
    void* freeFn;    // HYPOTHESIS: free callback
    void* unk_7cc;
    s32 unk_7d0;
    s32 sslError;
    s32 error;
    s32 shutdown;
    s32 unk_7e0;
    s32 unk_7e4;
} NHTTPBgnEndInfo;

// HYPOTHESIS: OSMutex followed by an initialized flag. OSMutex is 0x18 bytes.
typedef struct NHTTPReqListLock {
    OSMutex mutex;
    s32 initialized;
} NHTTPReqListLock;

// HYPOTHESIS: message queue at the start, OSThread embedded at 0x30.
typedef struct NHTTPCommThread {
    OSMessageQueue queue;
    u8 pad[0x10];
    OSThread thread;
} NHTTPCommThread;

// HYPOTHESIS: flag at 0x348 of the thread-info block.
typedef struct NHTTPThreadInfo {
    u8 pad[0x348];
    s32 createMessageQueue;
} NHTTPThreadInfo;

// HYPOTHESIS: two list pointers, head then tail.
typedef struct NHTTPListInfo {
    void* head;
    void* tail;
} NHTTPListInfo;

// HYPOTHESIS: virtual content length at +0x2c.
typedef struct NHTTPVirtLen {
    u8 pad[0x2c];
    s32 virtualContentLength;
} NHTTPVirtLen;

// HYPOTHESIS: intrusive circular list node. The list pointer addresses the tail.
typedef struct NHTTPLink {
    struct NHTTPLink* next;
    struct NHTTPLink* prev;
    void* data;
} NHTTPLink;

// HYPOTHESIS: request state at +4; header list lives at +0x30.
typedef struct NHTTPReqHeader {
    u8 pad[4];
    s32 state;
} NHTTPReqHeader;

// HYPOTHESIS: connection list node; link to the next node is at +0x20.
typedef struct NHTTPConnNode {
    u8 pad[0x20];
    struct NHTTPConnNode* next;
} NHTTPConnNode;

struct NHTTPThreadRequest;
// Header node. next/prev match NHTTPLink; name sits where that struct keeps data.
typedef struct NHTTPHdrNode {
    struct NHTTPHdrNode* next;
    struct NHTTPHdrNode* prev;
    const char* name;
    const char* value;
    s32 extra;
    s32 extra2;
} NHTTPHdrNode;

// Address-info view used by the resolver. The IPv4 address is 4 bytes into ai_addr.
typedef struct NHTTPAddrInfo {
    u8 pad[0x18];
    u8* addr;
} NHTTPAddrInfo;

// HYPOTHESIS: header receive buffer; 0x400 inline bytes at +0x38, then a chain of 0x200-byte blocks (next pointer at +0, data at +4) starting at +0x34.
typedef struct NHTTPHdrBlock {
    struct NHTTPHdrBlock* next;
    s8 data[0x200];
} NHTTPHdrBlock;

typedef struct NHTTPHdrRecvBuf {
    // HYPOTHESIS: shared header length; the original reloads it during scanning.
    volatile s32 length;
    u8 pad[0x30];
    NHTTPHdrBlock* blocks;
    s8 inl[0x400];
} NHTTPHdrRecvBuf;

// HYPOTHESIS: request fields used by the connection thread, verified by its
// host lookup, connection and proxy steps; intervening fields remain unknown.
typedef struct NHTTPThreadRequest {
    s32 cancelled;
    s32 state;
    s32 ssl;
    s32 proxy;
    s32 rawPost;
    s32 hostLength;
    s32 pathOffset;
    s32 method;
    s32 port;
    char* url;
    char* host;
    struct NHTTPThreadResponse* response;
    NHTTPHdrNode* headers;
    NHTTPHdrNode* postData;
    char boundary[0x14];
    char authorization[0x5c];
    s32 authorizationLength;
    s32 sslHandle;
    u8 unkB0[0x20];
    s32 postMode;
    u8 unkD4[0xc];
    char proxyHost[0x100];
    s32 proxyPort;
    char proxyAuth[0x5c];
    s32 proxyAuthLength;
    s32 socketOption;
    void* rawData;
    s32 rawLength;
    int (*postCallback)(void*, void*, void*, int, void*);
} NHTTPThreadRequest;

// HYPOTHESIS: active queue entry layout also follows NHTTPi_setReqQueue.
typedef struct NHTTPActiveRequest {
    struct NHTTPActiveRequest* next;
    struct NHTTPActiveRequest* prev;
    s32 requestId;
    NHTTPThreadRequest* request;
    s32 socket;
} NHTTPActiveRequest;

// HYPOTHESIS: connection-thread state and cached endpoint fields.
typedef struct NHTTPThreadState {
    s32 unk0;
    char host[0x100];
    u8 unk104[0x200];
    char statusLine[0xe];
    u8 unk312[2];
    u32 address;
    u32 previousAddress;
    s32 port;
    s32 previousPort;
    s32 sent;
    s32 received;
    s32 contentLength;
    s32 error;
    s32 unk334;
    s32 reuseConnection;
    s32 chunked;
} NHTTPThreadState;

// HYPOTHESIS: response completion and body ownership fields used at request end.
typedef struct NHTTPThreadResponse {
    // HYPOTHESIS: published by the receive thread and observed by header readers.
    volatile s32 headerLength;
    s32 received;
    s32 totalReceived;
    s32 contentLength;
    s32 completed;
    s32 headerParsed;
    s32 statusCode;
    s32 capacity;
    u8 unk20[8];
    void* body;
    void* (*bufferCallback)(void**, s32*, int, void* (*)(u32, s32), void (*)(void*), void*);
    void* cleanupCallback;
    NHTTPHdrBlock* blocks;
    u8 inlineHeader[0x400];
    void* userContext;
} NHTTPThreadResponse;

// HYPOTHESIS: the public connection exposes status followed by error.
typedef struct NHTTPConnectionStatus {
    s32 status;
    s32 error;
    s32 sslError;
    s32 running;
    NHTTPThreadRequest* request;
    NHTTPThreadResponse* response;
    s32 requestId;
    void* callback;
    struct NHTTPConnectionStatus* next;
    void* postData;
    s32 postLength;
    s32 virtualLength;
    void (*completeCallback)(int, void*, void*);
} NHTTPConnectionStatus;

// HYPOTHESIS: network configuration stores enable flags, host, port and login.
typedef struct NHTTPProxyConfig {
    u8 enabled;
    u8 authenticated;
    u8 unk2[2];
    char host[0x100];
    u16 port;
    char user[0x21];
    char password[0x21];
} NHTTPProxyConfig;

// HYPOTHESIS: callback arguments carry a body pointer and two word-sized
// lengths/flags, with the post-data offset in the fourth word.
typedef struct NHTTPCallbackData {
    void* body;
    s32 length;
    s32 unk8;
    s32 offset;
} NHTTPCallbackData;

struct NHTTPBufferedConnection;
// NHTTPi_SocRecv_sub. The connection owns a buffered socket read.
// HYPOTHESIS: the public connection is followed by its aligned socket buffer.
typedef struct NHTTPBufferedConnection {
    NHTTPConnectionStatus status;
    u8 unk34[12];
    u8 buffer[0x8000];
    s32 offset;
    u32 available;
} NHTTPBufferedConnection;

int printf(const char*, ...);
extern int SOSend(int, void *, unsigned int, int);
void OSRegisterVersion(const char*);
void OSReport(const char*, ...);
void OSPanic(const char*, int, const char*, ...);
int SOiSocket(int, int, int);
int SOShutdown(int, int);
int SOClose(int);
int SOGetAddrInfo(const char*, const char*, const void*, void**);
void SOFreeAddrInfo(void*);
int SOSetSockOpt(int, int, int, const void*, int);
int NCDGetCurrentIpConfig(void*);
int SSLWrite(int, void*, unsigned int);
int SSLShutdown(int);
int SOConnect(int, void*);
unsigned short SOHtoNs(unsigned short);
int fn_803A88D4(int, int);
int fn_803A9558(int, int);
int SSLSetClientCert(int, int, int, int, int);
int SSLSetRootCA(int, int, int);
int fn_803A9490(int, int);
int fn_803A8A2C(int, int);
int fn_803A8AF4(int);
int fn_803A8BA0(int, void*, unsigned int);
int SORecv(int, void*, unsigned int, int);

// NHTTP_bgnend.c
void NHTTPi_InitBgnEndInfo(NHTTPBgnEndInfo* info);
void* NHTTPi_alloc(u32 size, s32 align);
void NHTTPi_free(void* ptr);
void NHTTPi_SetError(NHTTPBgnEndInfo* info, s32 err);
void NHTTPi_SetSSLError(NHTTPBgnEndInfo* info, s32 err);
s32 NHTTPi_GetSSLError(NHTTPBgnEndInfo* info);
int fn_803900FC(void*, void*, void*, int);
void NHTTPi_CleanupAsync(void* sys, void* callback);

// NHTTP_control.c
int addHdrList(void* list, void* bgn, const char* name, const char* value);
struct NHTTPLink* NHTTPi_getHdrFromList(struct NHTTPLink** list);
int NHTTP_AddHeaderField(NHTTPReqHeader* req, void* bgn, const char* name, const char* value);
int NHTTP_AddPostDataAscii(struct NHTTPThreadRequest*, void*, const char*, const char*);

// NHTTP_list.c
void NHTTPi_InitListInfo(NHTTPListInfo* list);
int fn_803906BC(void*, void*);
int NHTTPi_freeReqQueue(NHTTPLink** list, int arg, void* data);
void NHTTPi_allFreeReqQueue(NHTTPLink** list, int arg);
NHTTPLink* NHTTPi_getReqFromReqQueue(NHTTPLink** list);

// NHTTP_os_RVL.c
void NHTTPi_InitMutexInfo(NHTTPReqListLock* info);
void NHTTPi_initLockReqList(NHTTPReqListLock* info);
void NHTTPi_exitLockReqList(void);
void NHTTPi_lockReqList(OSMutex* mutex);
void NHTTPi_unlockReqList(OSMutex* mutex);
int fn_80390954(NHTTPCommThread*, int, void*);
void NHTTPi_destroyCommThread(NHTTPCommThread* thread, NHTTPBgnEndInfo* info);
void NHTTPi_idleCommThread(OSMessageQueue* queue);
void NHTTPi_kickCommThread(OSMessageQueue* queue);
void NHTTPi_CheckCurrentThread(void*, int);
void* NHTTPi_CommThreadProc(void* arg);

// NHTTP_recvbuf.c
int fn_80390B20(NHTTPHdrRecvBuf* buf, int pos, int end, int* colon, int* kind);
int fn_80390D18(NHTTPHdrRecvBuf* buf, int pos, int end);
int fn_80390E10(NHTTPHdrRecvBuf*, int, int, const char*, int);
int NHTTPi_loadFromHdrRecvBuf(void*, void*, int, int);
int fn_80391144(void*, unsigned int);
int fn_80391160(void*, void*, void*, unsigned int, int);
int fn_80391180(void*, void*, void*, unsigned int, int, int);

// NHTTP_request.c
void NHTTPi_InitRequestInfo(int *p);
int fn_803911C8(void*, int, int, int, int, int, int, int);
void fn_80391784(void*, int);
int fn_80391888(void*, void*);
int fn_80391960(void*, void*);
int NHTTP_CancelRequestAsync(void* sys, int conn);
int fn_80391AE4(void*);
int fn_80391B8C(void*, int);

// NHTTP_response.c
int NHTTPi_getHeaderValue(const NHTTPHdrRecvBuf*, const char*, int*);
int fn_80391D8C(u8*, const char*, char**);
int fn_80391ED0(void* req);
int fn_80391F5C(void* mutex, u8* req, int sock);

// NHTTP_socket_RVL.c
int fn_80391FC8(void* a, void* b, s32* c, int sock, int addr, int port);
int NHTTPi_SocSSLConnect(void*, void*, void*, int);
int fn_80392238(struct NHTTPBufferedConnection*, int, void*, unsigned int, int);
int NHTTPi_SocRecv();
int NHTTPi_SocSend_sub(int a, char *buf, unsigned int len, int d);
int fn_803925B8(const u8* obj, int sock, char* buf, unsigned int len, int flags);
void fn_80392664(void* mutex, void* unused, int sock);
u32 fn_803926B8(void* unused, const char* host);

// NHTTP_strutils.c
void* NHTTPi_memcpy(void*, const void*, int);
unsigned long NHTTPi_strlen(const char* s);
int NHTTPi_strcmp(const char* a, const char* b);
void* NHTTPi_memclr(void*, int);
int fn_80392744(const char*, const char*, int);
int fn_80392810(const char* s);
int fn_80392880(const char* s, int len);
int NHTTPi_encodeUrlChar(unsigned char *out, s8 in);
s32 fn_80392994(u8* s, s32 len);
s32 NHTTPi_strToInt(u8 *arg0, s32 arg1);
int NHTTPi_intToStr(char*, u32);
int fn_80392CD4(const char*, const char*);
int NHTTPi_strtonum(unsigned char *arg0, int arg1);
int fn_80392E18(const char*, int, const char*, int);
int fn_80392EC4(char*, const char*);

// NHTTP_thread.c
void NHTTPi_InitThreadInfo(NHTTPThreadInfo* info);
void NHTTPi_IsCreateCommThreadMessageQueueOn(NHTTPThreadInfo* info);
s32 NHTTPi_IsCreateCommThreadMessageQueue(NHTTPThreadInfo* info);
int NHTTP_GetProgress(void* sys, int a, int b);
int fn_803931A8(u8* buf, int len);
int fn_80393270(s32*, u8*, int, s32*, u8*, int);
int fn_80393350(int, s32*, void*, int*, int);
int NHTTPi_SendPostData(int, s32*, u8*, void*, int, s32*, int);
int fn_803935E4(int a, u32* b);
int fn_803936B0(u8* obj, void* buf, int len);
int fn_8039375C(NHTTPThreadState*);
int fn_80393A04(NHTTPThreadState*);
int fn_80393BFC(u8* obj);
int fn_80393CF4(u8* obj);
int fn_80393E7C(NHTTPThreadState* thread);
int fn_80394220(NHTTPThreadState* thread);
void fn_803944E4(NHTTPThreadState* thread);
int fn_80394664(s32* out);
int fn_8039471C(NHTTPThreadState* thread);
int fn_80394870(NHTTPThreadState* thread);
int fn_803949F0(NHTTPThreadState* thread);
int fn_80394B44(NHTTPThreadState*);
int fn_80394FE0(NHTTPThreadState*);
int fn_803951CC(NHTTPThreadState*);
int fn_803954C8(NHTTPThreadState*);
void NHTTPi_CommThreadProcMain(void* arg);

// d_nhttp.c
int NHTTPCreateConnection();
int NHTTPDeleteConnection(int id);
int NHTTPStartConnection(void* conn);
int NHTTPCancelConnection(int id);
int NHTTPGetConnectionStatus(int id);
int NHTTPGetBodyBuffer(void* conn, void* out, int* local);
void* fn_80396188(int id);
int NHTTPGetConnectionError(int id);
int NHTTPStartup(NHTTPAlloc alloc, NHTTPFree free, u32 priority);
void NHTTPCleanupAsync(void* callback);
s32 NHTTPSSLGetError(void);
int NHTTPi_TemplateConnectionCallback();
NHTTPRequestHandle* NHTTPCreateRequest(const char* url, NHTTPReqMethod method, char* buffer, size_t bufferSize, NHTTPReqCallback callback, void* userContext);
NHTTPRequestHandle* fn_8039651C(const char* url, NHTTPReqMethod method, char* buffer, size_t bufferSize, NHTTPReqCallback callback, void* userContext, int a, int b);
int NHTTPAddHeaderField(void* id, const char* name, const char* value);
int NHTTPAddPostDataAscii(void* id, const char* name, const char* value);
int NHTTPSendRequestAsync(NHTTPRequestHandle req);
int NHTTPCancelRequestAsync(int conn);
int NHTTPGetProgress(int a, int b);
void NHTTPDestroyResponse(NHTTPResponseHandle id);
int NHTTPGetHeaderField(int id, const char* name, char** out);
int NHTTPGetBodyAll(NHTTPResponseHandle id, char** out);
int NHTTPGetResultCode(NHTTPResponseHandle id);
int NHTTPSetVerifyOption(int id, s32 option);
int fn_80396A74(void*, const char*, int, const char*, const char*);
int NHTTPSetProxyDefault(int id);
int NHTTPSetRootCADefault(int id);
int NHTTPSetClientCertDefault(int id);
void fn_80396DE8(u8* obj);
void fn_80396E70(u8* obj);
int NHTTPi_ControlConnectionList(int, int, int);
int NHTTPi_CommitConnectionList(int a, int b);
int NHTTPi_OmitConnectionList(int a, int b);
void* NHTTPi_Connection2Request(int a, int b);
void* NHTTPi_Connection2Response(int a, int b);
void* NHTTPi_Request2Connection(int a, int b);
void* NHTTPi_Response2Connection(int a, int b);
void* NHTTPi_GetConnection(int a, int b);
void* NHTTPi_GetRequest(int a, int b);
void* NHTTPi_GetResponse(int a, int b);
int NHTTPi_GetConnectionListLength(void);
int NHTTPi_PostSendCallback(int, void*, void*, int);
void NHTTPi_BufferFullCallback(int, void*);
void fn_8039738C(int mutex, void* connection);
int fn_803974A4(void*, void*);
void* NHTTPi_GetSystemInfoP(void);
void* NHTTPi_GetBgnEndInfoP(void* sys);
void* NHTTPi_GetListInfoP(void* sys);
void* NHTTPi_GetReqInfoP(void* sys);
void* NHTTPi_GetThreadInfoP(void* sys);
void* NHTTPi_GetMutexInfoP(void* sys);
void NHTTPi_SetVirtualContentLength(NHTTPVirtLen* obj, s32 len);
s32 NHTTPi_GetVirtualContentLength(NHTTPVirtLen* obj);
void NHTTPi_InitConnectionList(void);

extern const char nhttpMultipartBound[]; // NHTTP_request.c

#endif
