#pragma once

#include <havok/hkObjectInspector.h>
#include <havok/hkPackfile.h>
#include <havok/hkStream.h>
#include <havok/hkStructureLayout.h>

// Header at the start of every binary packfile (0x40 bytes).
struct hkPackfileHeader {
    hkPackfileHeader() {
        hkString::memSet(this, -1, 0x40);
        m_magic[0] = 0x57E0E057;
        m_magic[1] = 0x10C0C010;
        m_contentsVersion[0] = 0;
    }

    int m_magic[2];                          // 0x00
    int m_userTag;                           // 0x08
    int m_fileVersion;                       // 0x0C
    hkStructureLayout::LayoutRules m_layoutRules; // 0x10
    int m_numSections;                       // 0x14
    int m_contentsSectionIndex;              // 0x18
    int m_contentsSectionOffset;             // 0x1C
    int m_contentsClassNameSectionIndex;     // 0x20
    int m_contentsClassNameSectionOffset;    // 0x24
    char m_contentsVersion[16];              // 0x28
    int m_flags;                             // 0x38
    int m_pad;                               // 0x3C
};

// Description of one section of a packfile (0x30 bytes).
struct hkPackfileSectionHeader {
    char m_sectionTag[20];        // 0x00
    int m_absoluteDataStart;      // 0x14
    int m_localFixupsOffset;      // 0x18
    int m_globalFixupsOffset;     // 0x1C
    int m_virtualFixupsOffset;    // 0x20
    int m_exportsOffset;          // 0x24
    int m_importsOffset;          // 0x28
    // BYTES: one member is mutable (getExports/getImports keep their loads after the stores to the output array).
    // HYPOTHESIS: this one.
    mutable int m_endOffset;      // 0x2C

    void getExports(void* sectionData, hkArray<hkPackfileData::Export>& exports) const;
    void getImports(void* sectionData, hkArray<hkPackfileData::Import>& imports) const;
};

struct hkPackfileObjectUpdateTracker;

// Loads a binary packfile (from a stream, or in place from memory) and resolves its fixups.
struct hkBinaryPackfileReader : hkPackfileReader {
    struct BinaryPackfileData : hkPackfileData {};

    hkPackfileData* m_data;                      // 0x08
    hkPackfileHeader* m_header;                  // 0x0C
    hkPackfileSectionHeader* m_sectionHeaders;   // 0x10
    hkInplaceArray<void*, 16> m_sections;        // 0x14
    int m_startOffset;                           // 0x60
    hkArray<hkVariant>* m_loadedObjects;         // 0x64
    hkPackfileObjectUpdateTracker* m_tracker;    // 0x68

    HK_DECLARE_REF_ALLOCATOR(6)

    hkBinaryPackfileReader();
    virtual ~hkBinaryPackfileReader();

    virtual hkResult loadEntireFile(hkStreamReader* reader);                                     // 0x10
    virtual void* getContentsWithRegistry(const char* expectedClassName,
                                          hkFinishLoadedObjectRegistry* registry);               // 0x14
    virtual const char* getContentsClassName();                                                  // 0x1C
    virtual hkArray<hkVariant>& getLoadedObjects();                                              // 0x20
    virtual hkObjectUpdateTracker& getUpdateTracker();                                           // 0x24
    virtual const char* getOriginalContentsVersion();                                            // 0x28
    virtual hkPackfileData* getPackfileData();                                                   // 0x2C
    virtual hkResult loadEntireFileInplace(void* fileInMemory);                                  // 0x30
    virtual int getSectionIndex(const char* sectionTag);                                         // 0x34
    virtual void* getSectionDataByIndex(int sectionIndex, int offset);                           // 0x38

    hkClassNameRegistry* getClassNameRegistry();
    hkResult loadFileHeader(hkStreamReader* reader, void* buffer);
    hkResult loadSectionHeadersNoSeek(hkStreamReader* reader, void* buffer);
    hkResult loadSectionNoSeek(hkStreamReader* reader, int sectionIndex, void* buffer);
    hkResult fixupGlobalReferences();
    hkResult finishLoadedObjects(hkFinishLoadedObjectRegistry* registry);
    void* getOriginalContents();
    const char* getOriginalContentsClassName();
};
