#pragma once

#include <havok/hkArray.h>
#include <havok/hkError.h>
#include <havok/hkMemory.h>
#include <havok/hkPointerMapBase.h>
#include <havok/hkMap.h>
#include <havok/hkSingleton.h>
#include <havok/hkIostream.h>
#include <havok/hkStackTracer.h>
#include <havok/hkString.h>
#include <havok/hkStream.h>
#include <havok/hkThreadMemory.h>

// Prints every report through a callback, and keeps a list of the ids that are switched off.
struct hkDefaultError : hkError {
    hkPointerMap<int, int> m_disabled;        // 0x08 (the destructor tests the wrapper, then destroys its map)
    hkArray<int> m_sections;                  // 0x14
    void (*m_outputFunc)(const char*, void*); // 0x20
    void* m_outputContext;                    // 0x24

    hkDefaultError(void (*outputFunc)(const char*, void*), void* outputContext)
        : m_outputFunc(outputFunc), m_outputContext(outputContext) {}

    virtual void setEnabled(int id, hkBool enabled) {
        if (enabled) {
            m_disabled.remove((unsigned long)id);
        } else {
            m_disabled.insert(id, 1);
        }
    }

    virtual void enableAll() {
        m_disabled.clear();
    }

    virtual hkBool isEnabled(int id) {
        return hkBool(m_disabled.getWithDefault(id, 0) == 0);
    }

    void showMessage(const char* levelName, int id, const char* description, const char* file, int line,
                     hkBool printTrace) {
        char idText[12];
        hkString::sprintf(idText, "0x%x", id);
        {
            char buf[0x200];
            hkOstream os(buf, 0x200, true);
            os << file << '(' << line << "): [" << idText << "] " << levelName << " : '" << description
               << "'\n";
            m_outputFunc(buf, m_outputContext);
            if (printTrace) {
                hkStackTracer tracer;
                unsigned long trace[20];
                int n = tracer.getStackTrace(trace, 20);
                if (n > 2) {
                    m_outputFunc("Stack trace is:\n", m_outputContext);
                    tracer.dumpStackTrace(trace + 2, n - 2, m_outputFunc, m_outputContext);
                }
            }
        }
    }

    virtual int message(int level, int id, const char* description, const char* file, int line) {
        if (id == -1 && m_sections.getSize() != 0) {
            id = m_sections[m_sections.m_size - 1];
        }
        if (!isEnabled(id).m_bool) {
            return 0;
        }
        const char* levelName = "";
        hkBool printTrace(false);
        switch (level) {
        case 0:
            levelName = "Report";
            break;
        case 1:
            levelName = "Warning";
            break;
        case 2:
            printTrace = true;
            levelName = "Assert";
            break;
        case 3:
            printTrace = true;
            levelName = "Error";
            break;
        }
        showMessage(levelName, id, description, file, line, printTrace);
        return level == 2 || level == 3;
    }

    virtual void sectionBegin(const char* name) {
        m_sections.pushBack((int)name);
    }

    virtual void sectionEnd() {
        m_sections.m_size--;
    }
};

// Opens readers/writers for named streams.
struct hkStreambufFactory : hkSingleton<hkStreambufFactory> {
    virtual hkStreamReader* openReader(const char* name) = 0;
    virtual hkStreamWriter* openWriter(const char* name) = 0;
};

// Disc reader for the Wii/GameCube DVD (read sizes are rounded up to 32 bytes).
struct hkGameCubeDvdReader : hkStreamReader {
    char m_fileInfo[0x3C];  // 0x08 (DVDFileInfo)
    int m_position;         // 0x44
    int m_fileSize;         // 0x48

    HK_DECLARE_REF_ALLOCATOR(HK_MEMORY_CLASS_STREAM)

    inline hkGameCubeDvdReader(const char* name);
    virtual ~hkGameCubeDvdReader();
    virtual hkBool isOk() const;
    virtual int read(void* buf, int nbytes);
    virtual hkBool seekTellSupported() const;
    virtual hkResult seek(int offset, int whence);
    virtual int tell() const;
};

struct hkNullStreamWriter : hkStreamWriter {
    HK_DECLARE_REF_ALLOCATOR(HK_MEMORY_CLASS_STREAM)

    virtual hkBool isOk() const;
    virtual int write(const void* buf, int nbytes);
    virtual void flush();
};

struct hkDefaultStreambufFactory : hkStreambufFactory {
    hkDefaultStreambufFactory() {}

    virtual hkStreamReader* openReader(const char* name);
    virtual hkStreamWriter* openWriter(const char* name);
};

// Touches the singleton so it is always linked.
struct hkDummySingleton : hkSingleton<hkDummySingleton> {
    virtual void forceLinkage();

    static void* create();
};

struct hkBaseSystem {
    static hkResult init(hkMemory* memory, hkThreadMemory* threadMemory,
                         void (*errorReport)(const char*, void*), void* errorReportContext);
    static hkResult quit();
    static hkResult initThread(hkThreadMemory* threadMemory);
    static hkResult clearThreadResources();
    static void initSingletons();
    static void quitSingletons();
    static void showHavokBuild();

    static hkBool isInitialized() {
        return hkBool(s_initialized.m_bool == true);
    }

    static hkBool s_initialized;
    // HYPOTHESIS: a variable that nothing in the image reads or writes; the four bytes are there in the original.
    static int s_unk805A0EA4;
};
