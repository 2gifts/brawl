#pragma once

#include <gf/gf_collection_io.h>
#include <gf/gf_task.h>
#include <types.h>

// The task of the stage selection that lists and loads the custom stage files (module sora_menu_sel_stage). The class is
// only described by the members the decompiled functions touch.
/// Function names come from the sora_menu_sel_stage map.

// HYPOTHESIS: one listed file (the name, then flags).
struct muSelectStageFileInfo {
    char m_name[0x17];
    u8 m_delivery : 1; // 0x17
    u8 m_flags : 7;
};

// HYPOTHESIS: the list of the files of one device.
struct muSelectStageFileList {
    int m_revision;                  // 0x00
    int m_numFile;                   // 0x04
    muSelectStageFileInfo* m_files;  // 0x08
    int m_unkC;
};

// HYPOTHESIS: the data of one stage file that is loaded.
struct muSelectStageFileData {
    int m_state;  // 0x00
    int m_device; // 0x04 the device of the file (0: the NAND, 1: the SD card)
    int m_index;  // 0x08 the index of the file in the list of the device
    u8 m_unkC;    // 0x0C HYPOTHESIS: copied from the summary (non-zero or zero)
    void* m_image;              // 0x10 HYPOTHESIS: the decoded image of the file
    wchar_t m_name[6];          // 0x14
    wchar_t m_comment[0x14];    // 0x20
    u64 m_time;                 // 0x48 the time of the file (the original task is 0x3A0 bytes, so 8-aligned)
    int m_type;                 // 0x50 the type byte of the summary
    u8 m_unk54[0x58 - 0x54];
};

// HYPOTHESIS: the head of the list of one device (the list from getList starts at the revision).
struct muSelectStageFileListHead {
    u8 m_isListed : 1; // 0x00 HYPOTHESIS: the lists of the custom stages are in use
    u8 m_rest : 7;
    int m_revision;
    int m_numFile;
    muSelectStageFileInfo* m_files;
};

class muSelectStageFileTask : public gfTask {
public:
    int m_state;                     // 0x40
    int m_curData;                   // 0x44
    muSelectStageFileListHead m_lists[2]; // 0x48 (the listed files of the NAND, then of the SD card)
    gfCollectionIO* m_io;            // 0x68
    u8 m_unk6C[0x70 - 0x6C];
    muSelectStageFileData m_data[9]; // 0x70
    int m_editDevice;                // 0x388
    int m_editIndex;                 // 0x38C
    int m_editState;                 // 0x390
    int m_editError;                 // 0x394 HYPOTHESIS: non-zero when the stage could not be loaded
    u8 m_devNotReady;                // 0x398 HYPOTHESIS
    int m_unk39C;                    // 0x39C

    muSelectStageFileTask();
    void exit();
    int getFileListRevesion(int device);
    int getNumFile(int device);
    int isDeliveryData(int device, int index);
    const char* getFileName(int device, int index);
    void deleteFileData(int index);
    muSelectStageFileData* getFileData(int index);
    int isDropReady();
    int mainStepDevNotReady();
    void initStepNANDListing();
    void copyFileData(gfCollSummaryStageEdit* summary, int device, int index, muSelectStageFileData* data);
    void initStepSDListing();
    void deleteAllFileData();
    void cancelAllLoadFileData();
    void initStepLoading();
    void initStepEditDataLoading();
    int mainStepLoading();
    int loadFileData(int device, int index);

    // HYPOTHESIS: starts loading the stage itself (when no load is running).
    void requestLoad(int device, int index) {
        if (m_editState == 0) {
            m_editState = 1;
            m_editDevice = device;
            m_editIndex = index;
        }
    }

    muSelectStageFileList* getList(int device) {
        return (muSelectStageFileList*)((u8*)this + 0x4C) + device;
    }
};
