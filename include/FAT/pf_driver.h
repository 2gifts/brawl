#ifndef FAT_PF_DRIVER_H
#define FAT_PF_DRIVER_H

#include <FAT/pf2.h>
#include <revolution/OS/OSSemaphore.h>

// HYPOTHESIS: layout of the disk and partition handles of this build, from the offsets the code uses.
typedef struct PF2_PDM_CALLBACK {
    u32 func;
    u32 arg;
} PF2_PDM_CALLBACK;

// HYPOTHESIS: driver function table of a disk, offsets from the indirect calls.
typedef struct PF2_PDM_DRIVER {
    s32 (*init)(PF2_PDM_DISK* p_disk);
    u32 unk4;
    s32 (*mount)(PF2_PDM_DISK* p_disk);
    s32 (*finalize)(PF2_PDM_DISK* p_disk);
    s32 (*format)(PF2_PDM_DISK* p_disk, const u8* param);
    s32 (*physical_read)(PF2_PDM_DISK* p_disk, u8* buf, u32 block, u32 num_block, u32* p_num_success);
    s32 (*physical_write)(PF2_PDM_DISK* p_disk, const u8* buf, u32 block, u32 num_block, u32* p_num_success);
    s32 (*get_media_information)(PF2_PDM_DISK* p_disk, PDM_DISK_INFO* p_info);
} PF2_PDM_DRIVER;

struct PF2_PDM_PARTITION {
    u32 status;
    struct PF2_PDM_DISK* p_disk;
    u32 partition_id;
    u32 start_sector;
    u32 end_sector;
    s32 driver_last_error;
    u32 unk18;
    u32 unk1C;
    PF2_PDM_CALLBACK callback;
};

struct PF2_PDM_DISK {
    u32 status;
    PF2_PDM_DRIVER* p_driver;
    u32 driver_param;
    s16 init_count;
    s16 mount_count;
    u32 unk10;
    s32 semaphore;
    PDM_DISK_INFO media_attribute;
    struct PF2_PDM_PARTITION* p_cur_part;
    OSSemaphore semaphore_work;
};

// HYPOTHESIS: the driver a disk was opened with, filled in by the init function the caller supplies.
typedef struct PF2_PDM_DRIVER_SLOT {
    PF2_PDM_DRIVER* p_driver;
    u32 driver_param;
} PF2_PDM_DRIVER_SLOT;

struct PF2_PDM_INIT_DISK {
    s32 (*init_driver)(PF2_PDM_DRIVER_SLOT* p_slot, u32 param);
    u32 param;
};

#define PDM_MAX_DISKS 26
#define PDM_MAX_PARTITIONS 26

// HYPOTHESIS: the disk manager: the counts, then the disk and partition tables.
typedef struct PF2_PDM_MANAGER {
    u16 num_partitions;
    u16 num_disks;
    PF2_PDM_DISK disk[PDM_MAX_DISKS];
    PF2_PDM_PARTITION partition[PDM_MAX_PARTITIONS];
} PF2_PDM_MANAGER;

extern PF2_PDM_MANAGER pdm_manager;

// pdm_disk_notify_media_eject, pdm_disk_notify_media_insert and pdm_part_is_opened (the map names)
void fn_803D80B0(PF2_PDM_DISK* p_disk);
void fn_803D80C4(PF2_PDM_DISK* p_disk);
int fn_803D8988(const PF2_PDM_PARTITION* p_part);

#endif
