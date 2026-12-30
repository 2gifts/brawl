#ifndef RVL_SDK_SO_INTERNAL_H
#define RVL_SDK_SO_INTERNAL_H

#include "revolution.h"
#include "revolution/ipc.h"
#include <cstdio>
#include <cstring>
#include <cstdarg>

#define SO_EALREADY -7
#define SO_EAGAIN -6
#define SO_EAFNOSUPPORT -5
#define SO_EBUSY -10
#define SO_EINVAL -28
#define SO_EINPROGRESS -26
#define SO_ENETRESET -39
#define SO_ENOMEM -49
#define SO_ENOBUFS -42
#define SO_ERR_NETRM_NOTAVAIL 0x80000000

#define NET_SO_ACCEPT 0x01
#define NET_SO_BIND 0x02
#define NET_SO_CLOSE 0x03
#define NET_SO_CONNECT 0x04
#define NET_SO_FCNTL 0x05
#define NET_SO_GETPEERNAME 0x06
#define NET_SO_GETSOCKNAME 0x07
#define NET_SO_GETSOCKOPT 0x08
#define NET_SO_SETSOCKOPT 0x09
#define NET_SO_LISTEN 0x0A
#define NET_SO_POLL 0x0B
#define NET_SO_RECVFROM 0x0C
#define NET_SO_SENDTO 0x0D
#define NET_SO_SHUTDOWN 0x0E
#define NET_SO_SOCKET 0x0F
#define NET_SO_GETHOSTID 0x10
#define NET_SO_GETHOSTBYNAME 0x11
#define NET_SO_INETATON 0x15
#define NET_SO_GETADDRINFO 0x18
#define NET_SO_INIT 0x1F

// names for the alloc/free callbacks (second arg of SOLibraryConfig.alloc)
#define SO_MEM_ADDRINFO 10
#define SO_MEM_IPCBUF 11 // HYPOTHESIS: the 0x460 byte scratch block SOInit hands out
#define SO_MEM_IPC 12    // HYPOTHESIS: ioctl argument blocks
#define SO_MEM_IPCDATA 13 // HYPOTHESIS: bounce buffer for unaligned send/recv data

typedef struct SOLibraryConfig {
    void *(*alloc)(u32 name, s32 size);
    void (*free)(u32 name, void *ptr, s32 size);
} SOLibraryConfig;

typedef struct SOSockAddr {
    u8 len;
    u8 family;
    u8 data[6];
} SOSockAddr;

typedef struct SOInAddr {
    u32 addr;
} SOInAddr;

typedef struct SOHostEnt {
    char *name;
    char **aliases;
    s16 addrType;
    s16 length;
    u8 **addrList;
} SOHostEnt;

typedef struct SOPollFD {
    int fd;
    int events;
    int revents;
} SOPollFD;

typedef struct SOAddrInfo SOAddrInfo;
struct SOAddrInfo {
    int flags;
    int family;
    int sockType;
    int protocol;
    u32 addrLen;
    char *canonName;
    SOSockAddr *addr;
    SOAddrInfo *next;
};

// 0x18 bytes of library state
typedef struct SOLib {
    void *(*alloc)(u32 name, s32 size); // 0x00
    void (*free)(u32 name, void *ptr, s32 size); // 0x04
    s32 status;                          // 0x08, -2 = just initialised, -1 = starting up, >= 0 = running
    s32 fd;                              // 0x0C, /dev/net/ip/top
    void *scratch;                       // 0x10, 0x460 bytes from the first allocation (used by getHostByName)
    s32 allocCount;                      // 0x14
} SOLib;

SOLib *SOiGetLib(void);
int SOiGetCheckMem2(void);
BOOL SOiIsInitialized(void);
void *SOiAlloc(u32 name, s32 size);
void SOiFree(u32 name, void *ptr, s32 size);
int SOiEnter(int unused, int *fd);
int SOiLeave(int unused, int rv);
int SOiEnterConfig(int unused, int *fd, int *flag);
int SOiLeaveConfig(int unused, int rv, int flag);
int SOGetHostID(void);
int SOiGetInterfaceOpt(int unused, int level, int optname, void *optval, int *optlen);

#endif
