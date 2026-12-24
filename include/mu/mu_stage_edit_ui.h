#pragma once

#include <StaticAssert.h>
#include <gf/gf_file_io_handle.h>
#include <gf/gf_pad_status.h>
#include <gf/gf_task.h>
#include <mu/mu_collection_viewer.h>
#include <mu/mu_object.h>
#include <mu/mu_scn_mdl_expand.h>
#include <nw4r/g3d/g3d_scngroup.h>
#include <stddef.h>

// HYPOTHESIS: the Stage Builder part table looked up by id; names and the 0x44-byte record
// follow the lookup, and the rest of the layout is not modeled.
class stDataMultiContainer;
struct stDataContainerData;
struct sndBgmTitleData;

class muStageEditDataManager {
public:
    struct Data {
        u32 m_id;
        u8 unk04[0x2B - 0x4];
        u8 unk2B;
        u8 unk2C[0x44 - 0x2C];
    };

    Data* m_data;           // 0x000
    u32 m_numData;          // 0x004
    union {
        u8 unk008[0x600 - 0x8];
        struct {
            u8 unk0008[0x5D0 - 0x8];
            int unk5D0;
        };
    };
    bool m_loaded;          // 0x600
    gfFileIOHandle unk604;
    bool unk608;
    stDataMultiContainer* unk60C;

    // HYPOTHESIS: the first argument indexes the stage-size string table.
    muStageEditDataManager(int size, int load);
    ~muStageEditDataManager();

    Data* getDataId(u32 id);
    bool isLoadFinish();
    void setData(stDataContainerData* data);
};

// Recovered behavior prefix, not a complete allocation layout. The constructor
// proves the gfTask base; only fields used by the grid/palette controls are named.
// HYPOTHESIS: descriptive field names inferred from these readers and writers.
class nteFileDataPhoto;

class muStageEditUI : public gfTask {
public:
    // HYPOTHESIS: a part that was put on the grid.
    struct Unk7DA98 {
        u32 unk00;                  // the id of the part
        int unk04;
        int unk08;
        int unk0C;
        float unk10;
        float unk14;
        float unk18;
        float unk1C;
    };
    // HYPOTHESIS: a part as the stage gets it (getSettingData).
    struct Unk110 {
        u32 unk00;
        int unk04;
        int unk08;
        u8 unk0C;
        u8 unk0D[3];
        float unk10;
        float unk14;
        float unk18;
        float unk1C;
        Vec3f unk20;
        Vec3f unk2C;
    };

    int m_state; // 40
    int m_exitRequest; // 0x44 HYPOTHESIS: nonzero when the editor wants to leave (scEditMenu::process)
    u8 unk0048[0x68 - 0x48];
    int unk68;
    u8 unk6C[8];
    u32 unk74;
    u8 unk78[0x10C - 0x78];
    int unk10C;                  // HYPOTHESIS: the sound group that the editor loaded
    Unk110 unk110[8000];
    u8 unk6D710[0x7D160 - 0x6D710];
    int m_stageSize; // 7D160: small/medium/large
    int m_paletteCategory;
    u8 unk7D168[8];
    u32 m_paletteSelection;
    u32 m_paletteCount;
    Vec3f m_palettePositions[36]; // 7D178
    Vec3f m_paletteSizes[36];     // 7D328
    bool m_paletteEnabled[36];   // 7D4D8
    Vec3f m_paletteTranslation;  // 7D4FC
    Vec3f m_paletteAnchor;       // 7D508
    u8 unk7D514[4];
    float m_paletteViewportHeight;
    float m_paletteScrollLimit;
    bool m_paletteScrolling;
    u8 unk7D521[3];
    float m_paletteScrollTarget;
    int m_hoverButton;
    bool m_gridScaling;
    bool m_gridPanning;
    u8 m_zoomLevel;
    u8 unk7D52F;
    Vec3f m_gridTranslation; // 7D530
    u32 m_gridCell;
    int m_scrollState[4];    // up/left/right/down
    u8 unk7D550[4];
    union {
        MuObject* unk7D554[74];  // every model of the editor; the ones with a known role are named below
        struct {
            u8 unk7D554_0[8];
            MuObject* m_grid;
            MuObject* m_gridPart;
            MuObject* m_gridCursor;
            MuObject* m_scrollArrows[4];
            u8 unk7D578[0x10];
            MuObject* m_zoomIn;
            MuObject* m_zoomOut;
            u8 unk7D590[0x1C];
            MuObject* m_paletteCursor;
            u8 unk7D5B0[0x9C];
            MuObject* m_paletteCursorVisible;
            MuObject* m_testModel;       // 7D650 HYPOTHESIS: a model attached when a test of the stage ends
            MuObject* m_thumbnail;       // 7D654 HYPOTHESIS: the model with the "thumbnail_mat" material
            u8 unk7D658[0x24];
        };
    };
    union {
        nw4r::g3d::ScnMdl* unk7D67C[5];
        struct {
            nw4r::g3d::ScnMdl* m_infoModel; // 7D67C HYPOTHESIS: a model attached to the info layer
            u8 unk7D680[4];
            nw4r::g3d::ScnMdlExpand* m_paletteGroup;
            nw4r::g3d::ScnMdlExpand* m_gridGroup;
            u8 unk7D68C[4];
        };
    };
    int unk7D690;
    u8 unk7D694[4];
    nw4r::g3d::ResFile unk7D698;
    nw4r::g3d::ResFile m_cameraResFile; // 7D69C HYPOTHESIS: the file whose first scene animation drives the camera
    nw4r::g3d::ResFile unk7D6A0;
    nw4r::g3d::ResFile unk7D6A4;
    u8 unk7D6A8[0x7DA98 - 0x7D6A8];
    Unk7DA98 unk7DA98[8000];
    u8 unkBC298[0xBC2A8 - 0xBC298];
    MuObject* unkBC2A8[8000];    // the models of the parts of unk7DA98
    MuObject* unkC3FA8[14][18];
    s16 m_settingDataNum;        // C4398
    u8 unkC439A[0xC44C4 - 0xC439A];
    float m_partColumn;
    float m_partRow;
    float m_partWidth;
    float m_partHeight;
    u8 unkC44D4[0x28];
    int m_previousState;
    u8 unkC4500[0x8C];
    bool m_partDragging;
    u8 unkC458D[0xC4648 - 0xC458D];
    MuMsg* unkC4648;
    MuMsg* unkC464C;
    u8 unkC4650[0xC474C - 0xC4650];
    nw4r::g3d::ScnMdl* unkC474C;
    nteFileDataPhoto* unkC4750;
    void* m_thumbnailData;       // C4754 HYPOTHESIS: the texture data of the stage thumbnail
    muStageEditDataManager* unkC4758;
    u8 unkC475C[0xC476C - 0xC475C];
    gfFileIOHandle unkC476C[7];
    gfArchive* unkC4788;

    virtual ~muStageEditUI();

    bool isPutOn(int count, Vec3f* position, int first);
    void setPalettCursorPos(int scrollIntoView);
    void setScroll2Palette();
    void setScaleGrid(int animate);
    void calcMoveGrid(int immediate);
    void setGridScroll(int direction, int clearOpposite);
    void setGridPartsCursor(int show);
    void ctrlSetup(gfPadStatus* output, int repeat);
    void setSaveProcess();
    void setTestEnd();
    Unk110* getSettingData();
#ifdef MU_STAGE_EDIT_UI_SETTING_NUM_U32
    u32 getSettingDataNum(); // HYPOTHESIS: the callers in sora_melee use the whole word
#else
    s16 getSettingDataNum();
#endif
    // HYPOTHESIS: the parameter type follows the material and texture calls it is passed to.
    void setStageThumbnail(_GXTexObj* texture);
};
static_assert(offsetof(muStageEditUI, m_stageSize) == 0x7D160, "Editor stage size offset");
static_assert(offsetof(muStageEditUI, m_gridTranslation) == 0x7D530, "Editor grid translation offset");
static_assert(offsetof(muStageEditUI, m_paletteGroup) == 0x7D684, "Editor attachment group offset");
static_assert(offsetof(muStageEditUI, m_partDragging) == 0xC458C, "Editor dragging flag offset");
static_assert(offsetof(muStageEditUI, m_thumbnail) == 0x7D654, "Editor thumbnail model offset");
static_assert(offsetof(muStageEditUI, m_settingDataNum) == 0xC4398, "Editor setting count offset");
static_assert(offsetof(muStageEditUI, m_cameraResFile) == 0x7D69C, "Editor scene file offset");
static_assert(offsetof(muStageEditUI, m_thumbnailData) == 0xC4754, "Editor thumbnail data offset");
static_assert(sizeof(muStageEditUI) == 0xC478C, "Editor size");

// HYPOTHESIS: a view of the muCollection words that the stage browser's pop-up check reads.
struct muStageEditCollection {
    u8 unk000[0x350];
    int unk350;
    int unk354;
};

// HYPOTHESIS: the Stage Builder stage-file browser; the overrides follow the muCollectionViewer
// vtable slots of its native vtable, and only the recovered ones are declared.
class muStageEditSelectTask : public muCollectionViewer {
public:
    class NewData {
    public:
        int unk0; // HYPOTHESIS: scEditSelect::exit stores it as a byte of the new stage
        int unk4; // HYPOTHESIS: an index (0..2) that scEditSelect::exit maps through a table
        int unk8;
        u32 unkC;

        sndBgmTitleData* getBgmData() const;
    };

    class Work : public muCollectionViewer::Work {
    public:
        virtual ~Work();

        u8 unk1D0C[0x1D3C - 0x1D0C];
        scCollectionScene* m_scene;     // 0x1D3C
        int m_exitMode;                 // 0x1D40 HYPOTHESIS: negative while browsing, 3 when cancelled
        int m_unk1D44;
        int m_unk1D48;
        int m_unk1D4C;                  // 0x1D4C HYPOTHESIS: cleared when a stage file is chosen
        int m_newDataSel;               // 0x1D50 HYPOTHESIS: the row of the new-stage settings the cursor is on
        int m_newDataBgm;               // 0x1D54 HYPOTHESIS: the music that is being tried out (negative: none)
        NewData m_newData;              // 0x1D58
        int m_pad;                      // 0x1D68 HYPOTHESIS: the controller the pad icon reads
    };

    virtual ~muStageEditSelectTask();
    virtual bool preLoad();
    virtual void getMineLabel(muCollectionMsgBuf* buf);
    virtual muCollectionFileName getFileHandle(int index);
    virtual void addObjCore(void* obj);
    virtual void removeObjCore(void* obj);
    virtual int getNumPic(int media) const;
    virtual int getNumPanel(int media) const;
    virtual int dispThumbnail(MuObject* object, void* summary);
    virtual void erasePreviewCore();
    virtual void* getScnRoot();
    virtual void cancelAndExit();
    virtual void controlExit();
    virtual void controlLoadFinish();
    virtual void onPreCheckFinished();
    virtual void onLoadFailed();
    virtual void controlBrowsing();
    virtual void controlBrowsingLoading();
    virtual void controlPopUpCheckStart();
    virtual void controlPopUpChecking();
    virtual void controlNewDataChecking();
    virtual void controlNewData();
    virtual void controlNewDataExit();
    virtual void setPadIcon();
    virtual void setNewDataCursor(int dx, int dy);
    virtual void controlPopUp();
    // HYPOTHESIS: nonzero when the no-free-block notice was shown.
    virtual int showNoFreeBlock();

    static void playBGM();
    // HYPOTHESIS: the message index is the label for a new stage, and the buffer is the one getMineLabel fills.
    void getNewLabel(muCollectionMsgBuf* buf);
    // HYPOTHESIS: stored as the pad the icon reads when the browser has no stage files.
    void onDecided(int pad);

    Work* getWork() const { return static_cast<Work*>(m_work); }
};
static_assert(offsetof(muStageEditSelectTask::Work, m_scene) == 0x1D3C, "Browser scene offset");
static_assert(offsetof(muStageEditSelectTask::Work, m_pad) == 0x1D68, "Browser pad offset");
static_assert(offsetof(muStageEditUI, m_testModel) == 0x7D650, "Editor test model offset");
static_assert(offsetof(muStageEditUI, m_infoModel) == 0x7D67C, "Editor info model offset");
