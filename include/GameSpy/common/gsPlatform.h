#ifndef GAMESPY_COMMON_GSPLATFORM_H
#define GAMESPY_COMMON_GSPLATFORM_H

// GameSpy SDK platform layer for the Wii (gsPlatform*.c, gsMemory.c): the
// BSD-style socket wrappers over the SO library, time helpers and the memory
// callbacks. Unnamed functions carry their SDK names in comments.
#include <types.h>
#include <revolution/OS/OSThread.h>

#ifdef __cplusplus
extern "C" {
#endif

// The SO calls as this build links them. OpenRVL's SOBasic.h declares a
// SOSendTo with an extra length argument, so the wrappers use these instead.
int SOConnect(int s, const void* to);
int SOGetSockOpt(int s, int level, int optname, void* optval, int* optlen);
int SOSocket(int domain, int type, int protocol);
int SOClose(int s);
int SOListen(int s, int backlog);
int SORecv(int s, void* buf, int len, int flags);
int SOSend(int s, const void* buf, int len, int flags);
int SOSendTo(int s, const void* buf, int len, int flags, const void* to);
int SOShutdown(int s, int how);
int SOiGetInterfaceOpt(int unused, int level, int optname, void* optval, int* optlen);

u16 SONtoHs(u16 netshort);
u16 SOHtoNs(u16 hostshort);
u32 SOHtoNl(u32 hostlong);

// The Wii socket address (SOSockAddrIn): length, family, port, address.
typedef struct gs_sockaddr_in {
    u8 sin_len;      // 0x0
    u8 sin_family;   // 0x1
    u16 sin_port;    // 0x2
    u32 sin_addr;    // 0x4
} gs_sockaddr_in;

typedef struct gs_in_addr {
    u32 s_addr;
} gs_in_addr;
char* SOInetNtoA(gs_in_addr in);

typedef struct gs_hostent {
    char* h_name;        // 0x0
    char** h_aliases;    // 0x4
    s16 h_addrtype;      // 0x8
    s16 h_length;        // 0xA
    char** h_addr_list;  // 0xC
} gs_hostent;

// HYPOTHESIS: an interface address entry as SOiGetInterfaceOpt returns it (the SO library's IPAddrEntry).
typedef struct gs_ip_addr_entry {
    u8 addr[4];       // 0x0
    u8 netMask[4];    // 0x4
    u8 bcastAddr[4];  // 0x8
} gs_ip_addr_entry;

gs_hostent* fn_8035C788(const char* name);  // gethostbyname
gs_hostent* getlocalhost(void);

// MSL's strcasecmp; this build's MSL headers do not declare it.
int strcasecmp(const char* s1, const char* s2);

// the last SO error of the wrappers
extern int lbl_805A1044;

typedef void* (*gsMallocCB)(u32 size);
typedef void (*gsFreeCB)(void* ptr);
typedef void* (*gsReallocCB)(void* ptr, u32 size);
typedef void* (*gsMemalignCB)(u32 boundary, u32 size);

// HYPOTHESIS: the memory callbacks lead the gsPlatform .bss. The 0x168 bytes after
// them are getlocalhost's function statics (one pooled base register in its code).
typedef struct gsPlatformData {
    gsMallocCB mallocCB;      // 0x0
    gsFreeCB freeCB;          // 0x4
    gsReallocCB reallocCB;    // 0x8
    gsMemalignCB memalignCB;  // 0xC
} gsPlatformData;

__static_assert(sizeof(gsPlatformData) == 0x10, "gsPlatformData");

extern gsPlatformData lbl_80534638;

// the Util_RandInt seed
extern int lbl_8059F598;

// a thread started by gsiStartThread; its stack is freed with it
typedef struct GSIThread {
    OSThread mThread;   // 0x0
    void* mStack;       // 0x318
    u32 unk31C;
} GSIThread;

typedef struct GSIThreadID {
    void* mUserData;    // 0x0
    int mResult;        // 0x4
    int mIsRunning;     // 0x8
    int unkC;
    GSIThread mThread;  // 0x10
} GSIThreadID;

// the base64 encode stream: the bytes left to encode and the alphabet variant
typedef struct B64StreamData {
    const char* input;  // 0x0
    int len;            // 0x4
    int encodingType;   // 0x8
} B64StreamData;

int socket(int domain, int type, int protocol);
int closesocket(int s);
int shutdown(int s, int how);                 // shutdown
void SocketStartUp(void);                          // SocketStartUp
void SocketShutDown(void);                          // SocketShutDown
int listen(int s, int backlog);
int recv(int s, char* buf, int len, int flags);
int send(int s, const char* buf, int len, int flags);
int sendto(int s, const char* buf, int len, int flags, const void* to, int tolen);
u32 inet_addr(const char* name);
int connect(int s, const void* to, int tolen);
int GetReceiveBufferSize(int sock);
int GetSendBufferSize(int sock);
char* goastrdup(const char* str);
char* _strlwr(char* str);
void B64InitEncodeStream(B64StreamData* stream, const char* input, int len, int encodingType);
int B64EncodeStream(B64StreamData* stream, char output[4]);
int GOAGetLastError(int s);                          // GOAGetLastError
int fn_8035C660(int s, int* readFlag, int* writeFlag, int* exceptFlag);  // GSISocketSelect
int CanReceiveOnSocket(int sock);
int CanSendOnSocket(int sock);
u32 gsiInterlockedIncrement(u32* value);
s32 gsiInterlockedDecrement(s32* value);
void gsiTimeInSec(s64* t);
int fn_8035D560(GSIThreadID* thread);            // gsiCleanupThread
u32 current_time(void);                           // current_time
void msleep(u32 msec);
void Util_RandSeed(int seed);
void gsiMemoryCallbacksSet(gsMallocCB p_malloc, gsFreeCB p_free, gsReallocCB p_realloc, gsMemalignCB p_memalign);  // gsiMemoryCallbacksSet
void* gsimalloc(u32 size);                     // gsimalloc
void* gsirealloc(void* ptr, u32 size);          // gsirealloc
void gsifree(void* ptr);                     // gsifree

#ifdef __cplusplus
}
#endif

#endif
