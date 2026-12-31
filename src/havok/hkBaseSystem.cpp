#include <havok/hkBaseSystem.h>
#include <havok/hkIostream.h>
#include <havok/hkMonitorStream.h>
#include <havok/hkMultiThreadLock.h>
#include <havok/hkStackTracer.h>
#include <havok/hkString.h>
#include <revolution/DVD.h>

extern "C" s32 DVDSeekPrio(DVDFileInfo* info, s32 offset, s32 prio);

extern void (*g_hkSocketShutdown)();
extern char g_hkSocketState;

hkBool hkBaseSystem::s_initialized;
int hkBaseSystem::s_unk805A0EA4;

template <>
hkDummySingleton* hkSingleton<hkDummySingleton>::s_instance = 0;

void hkBaseSystem::showHavokBuild() {}

void hkBaseSystem::initSingletons() {
    hkArray<hkSingletonInitNode*> pending;
    hkSingletonInitNode** link = &hkSingletonInitNode::s_head;
    hkSingletonInitNode* node = hkSingletonInitNode::s_head;
    while (node != 0) {
        if (*node->m_instance == 0) {
            void* inst = node->m_create();
            if (inst != 0) {
                *node->m_instance = inst;
                link = &node->m_next;
                node = node->m_next;
            } else {
                pending.pushBack(node);
                node = node->m_next;
                (*link)->m_next = 0;
                *link = node;
            }
        } else {
            link = &node->m_next;
            node = node->m_next;
        }
    }
    while (pending.m_size != 0) {
        hkSingletonInitNode* n;
        for (int i = pending.m_size - 1; i >= 0; i--) {
            n = pending[i];
            void* inst = n->m_create();
            if (inst != 0) {
                *n->m_instance = inst;
                *link = n;
                link = &n->m_next;
                pending.removeAt(i);
            }
        }
    }
}

void hkBaseSystem::quitSingletons() {
    hkInplaceArray<hkSingletonInitNode*, 128> nodes;
    for (hkSingletonInitNode* n = hkSingletonInitNode::s_head; n != 0; n = n->m_next) {
        nodes.pushBack(n);
    }
    for (int i = nodes.m_size - 1; i >= 0; i--) {
        ((hkReferencedObject*)*nodes[i]->m_instance)->removeReference();
        *nodes[i]->m_instance = 0;
    }
}

hkResult hkBaseSystem::initThread(hkThreadMemory* threadMemory) {
    hkThreadMemory::init();
    hkThreadMemory::replaceInstance(threadMemory);
    hkMonitorStream::init();
    return HK_SUCCESS;
}

hkResult hkBaseSystem::init(hkMemory* memory, hkThreadMemory* threadMemory,
                            void (*errorReport)(const char*, void*), void* errorReportContext) {
    if (!s_initialized) {
        hkMonitorStream::init();
        if (memory != 0) {
            hkMemory::replaceInstance(memory);
            if (threadMemory == 0) {
                threadMemory = ::new (g_hkMalloc(0x320, 0x10)) hkThreadMemory(memory, 0x10);
                initThread(threadMemory);
                threadMemory->removeReference();
            } else {
                initThread(threadMemory);
            }
        } else {
            *(int*)0 = 0;
            return HK_FAILURE;
        }
        hkSingleton<hkStreambufFactory>::replaceInstance(new hkDefaultStreambufFactory());
        hkSingleton<hkError>::replaceInstance(new hkDefaultError(errorReport, errorReportContext));
        initSingletons();
        hkDummySingleton::getInstance().forceLinkage();
        s_initialized = true;
        showHavokBuild();
        hkMultiThreadLock::staticInit();
    }
    return HK_SUCCESS;
}

void hkDummySingleton::forceLinkage() {}

hkResult hkBaseSystem::clearThreadResources() {
    hkMonitorStream::s_instance.quit();
    hkThreadMemory::s_instance->releaseCachedMemory();
    hkThreadMemory::replaceInstance(0);
    hkThreadMemory::quit();
    return HK_SUCCESS;
}

hkResult hkBaseSystem::quit() {
    if (isInitialized()) {
        hkMultiThreadLock::staticQuit();
        quitSingletons();
        if (g_hkSocketState && g_hkSocketShutdown) {
            g_hkSocketShutdown();
            g_hkSocketState = 0;
        }
        hkSingleton<hkError>::replaceInstance(0);
        hkSingleton<hkStreambufFactory>::replaceInstance(0);
        clearThreadResources();
        hkMemory::replaceInstance(0);
        s_initialized = false;
    }
    return HK_SUCCESS;
}

void* hkDummySingleton::create() {
    return new hkDummySingleton();
}

hkStreamWriter* hkDefaultStreambufFactory::openWriter(const char* name) {
    hkStreamWriter* sink = new hkNullStreamWriter();
    hkStreamWriter* writer = new hkBufferedStreamWriter(sink, 0x1000);
    sink->removeReference();
    return writer;
}

inline hkGameCubeDvdReader::hkGameCubeDvdReader(const char* name) {
    m_position = -1;
    m_fileSize = -1;
    if (DVDOpen(name, (DVDFileInfo*)m_fileInfo) == 1) {
        m_fileSize = ((DVDFileInfo*)m_fileInfo)->size;
        m_position = 0;
    }
}

hkStreamReader* hkDefaultStreambufFactory::openReader(const char* name) {
    hkGameCubeDvdReader* dvd = new hkGameCubeDvdReader(name);
    if (!dvd->markSupported()) {
        hkStreamReader* reader = new hkBufferedStreamReader(dvd, 0x1000);
        dvd->removeReference();
        return reader;
    }
    return dvd;
}

void hkNullStreamWriter::flush() {}

hkBool hkNullStreamWriter::isOk() const {
    return hkBool(false);
}

int hkNullStreamWriter::write(const void* buf, int nbytes) {
    return 0;
}

int hkGameCubeDvdReader::tell() const {
    return m_position;
}

hkResult hkGameCubeDvdReader::seek(int offset, int whence) {
    int pos = 0;
    switch (whence) {
    case 0:
        pos = offset;
        break;
    case 1:
        pos = m_position + offset;
        break;
    case 2:
        pos = m_fileSize + offset;
        break;
    }
    if (DVDSeekPrio((DVDFileInfo*)m_fileInfo, pos, 2) == 0) {
        m_position = pos;
        return HK_SUCCESS;
    }
    return HK_FAILURE;
}

hkBool hkGameCubeDvdReader::seekTellSupported() const {
    return hkBool(true);
}

int hkGameCubeDvdReader::read(void* buf, int nbytes) {
    if (isOk()) {
        if (m_position + nbytes > m_fileSize) {
            nbytes = (m_fileSize - m_position + 0x1F) & ~0x1F;
        }
        int n = DVDReadPrio((DVDFileInfo*)m_fileInfo, buf, nbytes, m_position, 2);
        if (n >= 1) {
            m_position += n;
            return n;
        }
        m_position = m_fileSize + 1;
    }
    return 0;
}

hkBool hkGameCubeDvdReader::isOk() const {
    return m_fileSize >= 0 && m_position <= m_fileSize;
}

hkGameCubeDvdReader::~hkGameCubeDvdReader() {
    if (m_fileSize != -1) {
        DVDClose((DVDFileInfo*)m_fileInfo);
    }
}

static hkSingletonInitNode hkDummySingleton_initNode(
    hkDummySingleton::create, (void**)&hkSingleton<hkDummySingleton>::s_instance);
