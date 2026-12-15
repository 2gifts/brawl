#include <types.h>
#include <FAT/pf2.h>

// Local calls such as PFFILE_Cursor_AdvanceToRead are called out of line in the original.
#pragma auto_inline off

// HYPOTHESIS: same layout as PF_DIR_ENT in the VF copy of PrFile2.
struct PF2_DIR_ENT {
    u16 long_name[261];
    u8 num_entry_LFNs;
    u8 ordinal;
    u8 check_sum;
    u8 align_pad[1];
    s8 short_name[13];
    u8 small_letter_flag;
    u8 attr;
    u8 create_time_ms;
    u16 create_time;
    u16 create_date;
    u16 access_date;
    u16 modify_time;
    u16 modify_date;
    u32 file_size;
    PF2_VOLUME* p_vol;
    u32 path_len;
    u32 start_cluster;
    u32 entry_sector;
    u16 entry_offset;
};

// HYPOTHESIS: the PrFile2 (second build) layouts; same as PF_SFD in the VF copy except for the volume type.
typedef struct PF2_SFD PF2_SFD;
struct PF2_SFD {
    u32 stat;
    union {
        PF_FFD ffd;
        struct {
            u8 _ffd_pad[0x34];
            PF2_VOLUME* ffd_p_vol;  // HYPOTHESIS: PF_FFD::p_vol seen as the PF2 volume
        };
    };
    PF2_DIR_ENT dir_entry;  // 0x3C
    PF_LOCK lock;           // 0x27C
    u8 unk28C[0xC];         // 0x28C
    u16 num_handlers;             // 0x298
};

struct PF2_FILE {
    u32 stat;
    s32 open_mode;
    PF2_SFD* p_sfd;
    PF_FAT_HINT hint;
    s32 last_error;
    PF_CURSOR cursor;
    u16 lock_count;
};

struct PF2_VOLUME {
    PF_BPB bpb;
    u32 num_free_clusters;
    u32 last_free_cluster;
    PF2_SFD sfds[5];
    PF2_FILE ufds[5];
    u8 unkE3C[0x7E0];
    s32 num_opened_files;  // 0x161C
    u8 unk1620[4];
    u32 cache_mode;        // 0x1624 (HYPOTHESIS: PF_SECTOR_CACHE mode)
    u8 unk1628[0x1C];
    s32 unk1644;
    u8 unk1648[0x938];
    s32 last_error;        // 0x1F80
    u8 unk1F84[4];
    u32 file_config;       // 0x1F88
    u8 unk1F8C[4];
    PF_CRITICAL critical;  // 0x1F90
    u8 unk1FA0[0x10];
    PF_CLUSTER_LINK_VOL cluster_link;  // 0x1FB0
    u8 unk1FBC[0xC];
};

// HYPOTHESIS: the PrFile2 volume set; last_error is at 0x40.
typedef struct PF2_VOLUME_SET {
    u8 unk0[0x40];
    s32 last_error;
    u8 unk44[0x1C];
    u32 flags;  // 0x60
} PF2_VOLUME_SET;
extern PF2_VOLUME_SET lbl_805644C0;

// HYPOTHESIS: same layout as PF_ENT_ITER in the VF copy of PrFile2.
typedef struct PF2_ENT_ITER_L {
    u32 index;
    PF_VOLUME* p_vol;
    PF_FFD ffd;
    u32 file_sector_index;
    u32 sector;
    u16 offset;
    u16 offset_mask;
    u8 buf[32];
    u8 log2_entries_per_sector;
} PF2_ENT_ITER_L;

extern int PFPATH_SplitPath(PF_STR* path, PF_STR* dir_path, PF_STR* filename);
extern int PFENT_ITER_GetEntryOfPath(PF2_ENT_ITER_L* iter, PF2_DIR_ENT* ent, PF2_VOLUME* vol, PF_STR* path, u32 no_look_last_token);
extern int PFENT_RemoveEntry(PF2_DIR_ENT* ent, PF2_ENT_ITER_L* iter);
extern int PFENT_updateEntry(PF2_DIR_ENT* p_ent, u32 is_archive);  // PFENT_updateEntry
extern int fn_803E7E14(s8* short_name, PF_STR* p_filename);  // PFPATH_parseShortName
extern void PFPATH_AdjustExtShortName(s8* short_name, s32 index);          // PFPATH_AdjustExtShortName
extern s32 PFENT_AdjustSFN(PF2_DIR_ENT* p_ent, s8* p_short_name);
extern void PFENT_storeLFNEntryFieldsToBuf(u8* buf, PF2_DIR_ENT* p_ent, u8 ord, u8 sum, u32 is_last);
extern s32 PFPATH_transformInUnicode(u16* dst, const s8* src);
extern u32 VFiPFSTR_GetCodeMode(PF_STR* p_str);
extern const s8* VFiPFSTR_GetStrPos(PF_STR* p_str, u32 target);
extern u16* VFipf_w_strcpy(u16* dst, const u16* src);
extern s32 PFPATH_transformFromUnicodeToNormal(s8* dst, const u16* src);
extern void VFiPFSTR_SetLocalStr(PF_STR* p_str, s8* p_local);
extern int PFFAT_FreeChain(PF_FFD* p_ffd, u32 start_cluster, u32 chain_index, u32 size);


static inline void PFFILE_Cursor_Recalc(PF2_FILE* p_file) {
    PF2_VOLUME* p_vol;

    if (p_file == 0) {
        p_vol = 0;
    } else {
        p_vol = p_file->p_sfd->dir_entry.p_vol;
    }

    p_file->cursor.file_sector_index = p_file->cursor.position >> p_vol->bpb.log2_bytes_per_sector;
    p_file->cursor.offset_in_sector = p_file->cursor.position & (p_vol->bpb.bytes_per_sector - 1);
}

static inline void PFFILE_Cursor_SetPosition(PF2_FILE* p_file, u32 pos) {
    PF2_VOLUME* p_vol;
    u32 pre_sec_off;
    u32 post_sec_off;

    if (p_file == 0) {
        p_vol = 0;
    } else {
        p_vol = p_file->p_sfd->dir_entry.p_vol;
    }

    pre_sec_off = (p_file->cursor.position >> p_vol->bpb.log2_bytes_per_sector) + ((p_file->cursor.position & (p_vol->bpb.bytes_per_sector - 1)) ? 1 : 0);
    post_sec_off = (pos >> p_vol->bpb.log2_bytes_per_sector) + ((pos & (p_vol->bpb.bytes_per_sector - 1)) ? 1 : 0);
    if (pre_sec_off != post_sec_off) {
        p_file->cursor.sector = -1;
    }

    p_file->cursor.position = pos;
    PFFILE_Cursor_Recalc(p_file);
}

// TODO: clean up, give variables real names
extern int PFVOL_InitModule(void);

int fn_803E3610(void) {
    return PFVOL_InitModule();
}

u32 PFFILE_Cursor_AdvanceToRead(PF2_FILE* p_file, u32 n, u32 sector) {
    u32 new_sector;
    u32 sector_offset;
    u32 ok;
    PF2_VOLUME* p_vol;
    PF2_VOLUME* p_vol_end;

    ok = 1;
    p_vol = (p_file == NULL) ? NULL : p_file->p_sfd->dir_entry.p_vol;
    sector_offset = p_file->cursor.offset_in_sector + n;
    new_sector = sector + (sector_offset >> p_vol->bpb.log2_bytes_per_sector);
    if (p_file->cursor.position + n < p_file->p_sfd->dir_entry.file_size) {
        if (((p_vol->bpb.bytes_per_sector - 1) & sector_offset) != 0) {
            p_file->cursor.sector = new_sector;
        } else {
            p_file->cursor.sector = 0xFFFFFFFF;
        }
        p_file->cursor.position = p_file->cursor.position + n;
    } else if (p_file->p_sfd->dir_entry.file_size == 0) {
        p_file->cursor.sector = 0xFFFFFFFF;
        p_file->cursor.position = 0;
        if (n != 0) {
            ok = 0;
        }
    } else {
        ok = 0;
        p_file->cursor.sector = 0xFFFFFFFF;
        p_file->cursor.position = p_file->p_sfd->dir_entry.file_size;
    }
    if (p_file == NULL) {
        p_vol_end = NULL;
    } else {
        p_vol_end = p_file->p_sfd->dir_entry.p_vol;
    }
    p_file->cursor.file_sector_index = p_file->cursor.position >> p_vol_end->bpb.log2_bytes_per_sector;
    p_file->cursor.offset_in_sector = p_file->cursor.position & (p_vol_end->bpb.bytes_per_sector - 1);
    PFCLUSTER_UpdateLastAccessCluster((PF_FILE*)p_file, new_sector);
    return ok;
}

int PFFILE_Cursor_ReadHeadSector(PF2_FILE* p_file, u8* p_buf, u32 size, u32* p_size_read) {
    s32 err;
    u32 max_readable_size;
    u32 success_size;
    u32 offset;
    PF2_VOLUME* p_vol;

    *p_size_read = 0;
    offset = p_file->cursor.offset_in_sector;
    if (offset == 0) {
        return 0;
    }
    p_vol = (p_file == NULL) ? NULL : p_file->p_sfd->dir_entry.p_vol;

    max_readable_size = p_vol->bpb.bytes_per_sector - offset;
    if (size > max_readable_size) {
        size = max_readable_size;
    }

    if (p_file->cursor.position + size > p_file->p_sfd->dir_entry.file_size) {
        size = p_file->p_sfd->dir_entry.file_size - p_file->cursor.position;
        if (size < max_readable_size) {
            return 0;
        }
    }

    if (p_file->cursor.sector == -1) {
        err = PFFAT_GetSectorSpecified(&p_file->p_sfd->ffd, p_file->cursor.file_sector_index, 0, &p_file->cursor.sector);
        if (err) {
            return err;
        }
        if (p_file->cursor.sector == -1) {
            p_file->cursor.position = p_file->p_sfd->dir_entry.file_size;
            PFFILE_Cursor_Recalc(p_file);
            return 28;
        }
        if (p_file->cursor.position + size > p_file->p_sfd->dir_entry.file_size) {
            p_file->cursor.position = p_file->p_sfd->dir_entry.file_size;
            PFFILE_Cursor_Recalc(p_file);
            return 27;
        }
    }

    err = PFSEC_ReadData((PF_VOLUME*)p_vol, p_buf, p_file->cursor.sector, p_file->cursor.offset_in_sector, size, &success_size, 1);
    if (err && success_size == 0) {
        return err;
    }
    *p_size_read = success_size;
    PFFILE_Cursor_AdvanceToRead(p_file, success_size, p_file->cursor.sector);

    if (success_size != size) {
        return err;
    }
    return 0;
}

int PFFILE_Cursor_ReadBodySectors(PF2_FILE* p_file, u8* p_buf, u32 size, u32* p_size_read) {
    s32 err;
    u32 num_sector;
    u32 success_size;
    PF2_VOLUME* p_vol;

    *p_size_read = 0;
    p_vol = (p_file == NULL) ? NULL : p_file->p_sfd->dir_entry.p_vol;
    num_sector = 0;

    err = PFFAT_getContinuousSector(&p_file->p_sfd->ffd, p_file->cursor.file_sector_index, size, &p_file->cursor.sector, &num_sector);
    if (err) {
        return err;
    }

    if (p_file->cursor.sector == -1) {
        p_file->cursor.position = p_file->p_sfd->dir_entry.file_size;
        PFFILE_Cursor_Recalc(p_file);
        return 28;
    }

    if (size > (num_sector << p_vol->bpb.log2_bytes_per_sector)) {
        size = num_sector << p_vol->bpb.log2_bytes_per_sector;
    }

    if (p_file->cursor.position + size > p_file->p_sfd->dir_entry.file_size) {
        size = p_file->p_sfd->dir_entry.file_size - p_file->cursor.position;
        size = size - (size & (p_vol->bpb.bytes_per_sector - 1));
        if (size < p_vol->bpb.bytes_per_sector) {
            return 0;
        }
    }

    err = PFSEC_ReadData((PF_VOLUME*)p_vol, p_buf, p_file->cursor.sector, p_file->cursor.offset_in_sector, size, &success_size, 1);
    if (err && success_size == 0) {
        return err;
    }
    *p_size_read = success_size;
    PFFILE_Cursor_AdvanceToRead(p_file, success_size, p_file->cursor.sector);

    if (success_size != size - (size & (p_vol->bpb.bytes_per_sector - 1))) {
        return err;
    }
    return 0;
}

int PFFILE_Cursor_ReadTailSector(PF2_FILE* p_file, u8* p_buf, u32 size, u32* p_size_read) {
    s32 err;
    u32 success_size;
    PF2_VOLUME* p_vol;

    *p_size_read = 0;
    p_vol = (p_file == NULL) ? NULL : p_file->p_sfd->dir_entry.p_vol;
    if (size == 0) {
        return 0;
    }

    if (p_file->cursor.position + size > p_file->p_sfd->dir_entry.file_size) {
        size = p_file->p_sfd->dir_entry.file_size - p_file->cursor.position;
        if (size == 0) {
            return 0;
        }
    }

    if (p_file->cursor.sector == -1) {
        err = PFFAT_GetSectorSpecified(&p_file->p_sfd->ffd, p_file->cursor.file_sector_index, 0, &p_file->cursor.sector);
        if (err) {
            return err;
        }
        if (p_file->cursor.sector == -1) {
            p_file->cursor.position = p_file->p_sfd->dir_entry.file_size;
            PFFILE_Cursor_Recalc(p_file);
            return 28;
        }
        if (p_file->cursor.position + size > p_file->p_sfd->dir_entry.file_size) {
            p_file->cursor.position = p_file->p_sfd->dir_entry.file_size;
            PFFILE_Cursor_Recalc(p_file);
            return 27;
        }
    }

    err = PFSEC_ReadData((PF_VOLUME*)p_vol, p_buf, p_file->cursor.sector, p_file->cursor.offset_in_sector, size, &success_size, 1);
    if (err && success_size == 0) {
        return err;
    }
    *p_size_read = success_size;
    PFFILE_Cursor_AdvanceToRead(p_file, success_size, p_file->cursor.sector);

    if (success_size != size) {
        return err;
    }
    return 0;
}

int PFFILE_Cursor_Read(PF2_FILE* p_file, u8* p_buf, u32 size, u32* p_size_read) {
    u32 num_read;
    s32 err;
    PF2_VOLUME* p_vol;

    p_file->p_sfd->ffd.p_hint = &p_file->hint;
    *p_size_read = 0;
    err = PFFILE_Cursor_ReadHeadSector(p_file, p_buf, size, &num_read);
    *p_size_read += num_read;
    if (err != 0) return err;
    if (num_read >= size) return 0;
    size -= num_read;
    p_vol = (p_file == NULL) ? NULL : p_file->p_sfd->dir_entry.p_vol;
    while (size >= p_vol->bpb.bytes_per_sector) {
        err = PFFILE_Cursor_ReadBodySectors(p_file, p_buf + *p_size_read, size, &num_read);
        *p_size_read += num_read;
        if (err != 0) return err;
        if (num_read == 0) break;
        size -= num_read;
    }
    err = PFFILE_Cursor_ReadTailSector(p_file, p_buf + *p_size_read, size, &num_read);
    *p_size_read += num_read;
    if (err != 0) return err;
    return 0;
}

static inline u32 PFFILE_Cursor_AdvanceToWrite(PF2_FILE* p_file, u32 n, u32 sector) {
    PF2_VOLUME* p_vol;
    u32 wk_sector;

    if (p_file == 0) {
        p_vol = 0;
    } else {
        p_vol = p_file->p_sfd->dir_entry.p_vol;
    }
    wk_sector = sector + ((p_file->cursor.offset_in_sector + n) >> p_vol->bpb.log2_bytes_per_sector);
    if (((p_vol->bpb.bytes_per_sector - 1) & (p_file->cursor.offset_in_sector + n)) != 0) {
        p_file->cursor.sector = sector + ((p_file->cursor.offset_in_sector + n) >> p_vol->bpb.log2_bytes_per_sector);
    } else {
        p_file->cursor.sector = -1;
    }
    p_file->cursor.position += n;
    if (p_file->cursor.position > p_file->p_sfd->dir_entry.file_size) {
        p_file->p_sfd->dir_entry.file_size = p_file->cursor.position;
    }

    PFFILE_Cursor_Recalc(p_file);
    PFCLUSTER_UpdateLastAccessCluster((PF_FILE*)p_file, wk_sector);
    return 1;
}

int PFFILE_Cursor_WriteHeadSector(PF2_FILE* p_file, u8* p_buf, u32 size, u32* p_size_write) {
    s32 err;
    u32 max_writable_size;
    u32 success_size;
    u32 offset;
    PF2_VOLUME* p_vol;

    *p_size_write = 0;
    offset = p_file->cursor.offset_in_sector;
    if (offset == 0) {
        return 0;
    }
    p_vol = (p_file == NULL) ? NULL : p_file->p_sfd->dir_entry.p_vol;

    max_writable_size = p_vol->bpb.bytes_per_sector - offset;
    if (size > max_writable_size) {
        size = max_writable_size;
    }

    if (p_file->cursor.sector == -1) {
        err = PFFAT_GetSectorSpecified(&p_file->p_sfd->ffd, p_file->cursor.file_sector_index, 0, &p_file->cursor.sector);
        if (err) {
            return err;
        }
        if (p_file->cursor.sector == -1) {
            p_file->cursor.position = p_file->p_sfd->dir_entry.file_size;
            PFFILE_Cursor_Recalc(p_file);
            return 28;
        }
    }
    err = PFSEC_WriteData((PF_VOLUME*)p_vol, p_buf, p_file->cursor.sector, p_file->cursor.offset_in_sector, size, &success_size, 1);
    if (err && success_size == 0) {
        return err;
    }
    *p_size_write = success_size;
    PFFILE_Cursor_AdvanceToWrite(p_file, success_size, p_file->cursor.sector);

    if (success_size != size) {
        return err;
    }
    return 0;
}

int PFFILE_Cursor_WriteBodySectors(PF2_FILE* p_file, u8* p_buf, u32 size, u32* p_size_write) {
    s32 err;
    u32 num_sector;
    u32 success_size;
    PF2_VOLUME* p_vol;

    *p_size_write = 0;
    num_sector = 0;

    err = PFFAT_getContinuousSector(&p_file->p_sfd->ffd, p_file->cursor.file_sector_index, size, &p_file->cursor.sector, &num_sector);
    if (err) {
        return err;
    }

    if (p_file->cursor.sector == -1) {
        p_file->cursor.position = p_file->p_sfd->dir_entry.file_size;
        PFFILE_Cursor_Recalc(p_file);
        return 28;
    }
    p_vol = (p_file == NULL) ? NULL : p_file->p_sfd->dir_entry.p_vol;

    if (size > (num_sector << p_vol->bpb.log2_bytes_per_sector)) {
        size = num_sector << p_vol->bpb.log2_bytes_per_sector;
    }

    err = PFSEC_WriteData((PF_VOLUME*)p_vol, p_buf, p_file->cursor.sector, p_file->cursor.offset_in_sector, size, &success_size, 1);
    if (err && success_size == 0) {
        return err;
    }
    *p_size_write = success_size;
    PFFILE_Cursor_AdvanceToWrite(p_file, success_size, p_file->cursor.sector);

    if (success_size != size - (size & (p_vol->bpb.bytes_per_sector - 1))) {
        return err;
    }
    return 0;
}

int PFFILE_Cursor_WriteTailSector(PF2_FILE* p_file, u8* p_buf, u32 size, u32* p_size_write) {
    s32 err;
    u32 success_size;
    PF2_VOLUME* p_vol;

    *p_size_write = 0;
    if (size == 0) {
        return 0;
    }
    p_vol = (p_file == NULL) ? NULL : p_file->p_sfd->dir_entry.p_vol;

    if (size > p_vol->bpb.bytes_per_sector - p_file->cursor.offset_in_sector || size > p_vol->bpb.bytes_per_sector) {
        return 26;
    }

    if (p_file->cursor.sector == -1) {
        err = PFFAT_GetSectorSpecified(&p_file->p_sfd->ffd, p_file->cursor.file_sector_index, 0, &p_file->cursor.sector);
        if (err) {
            return err;
        }
        if (p_file->cursor.sector == -1) {
            p_file->cursor.position = p_file->p_sfd->dir_entry.file_size;
            PFFILE_Cursor_Recalc(p_file);
            return 28;
        }
    }
    err = PFSEC_WriteData((PF_VOLUME*)p_vol, p_buf, p_file->cursor.sector, p_file->cursor.offset_in_sector, size, &success_size, 1);
    if (err && success_size == 0) {
        return err;
    }
    *p_size_write = success_size;
    PFFILE_Cursor_AdvanceToWrite(p_file, success_size, p_file->cursor.sector);

    if (success_size != size) {
        return err;
    }
    return 0;
}

extern int fn_803DABBC(PF2_FILE* p_file, u32 len, u32* p_extended);

int PFFILE_Cursor_Write(PF2_FILE* p_file, u8* p_buf, u32 size, u32* p_size_write) {
    u32 num_write;
    u32 num_alloc;
    u32 extend;
    u32 extended;
    s32 err;
    u32 max_size;
    PF2_VOLUME* p_vol;

    p_file->p_sfd->ffd.p_hint = &p_file->hint;
    *p_size_write = 0;
    max_size = 0xFFFFFFFF - p_file->cursor.position;
    if (max_size < size) {
        lbl_805644C0.last_error = 0x25;
        p_file->p_sfd->ffd_p_vol->last_error = 0x25;
        p_file->last_error = 0x25;
        size = max_size;
    }
    err = PFFILE_Cursor_WriteHeadSector(p_file, p_buf, size, &num_write);
    *p_size_write += num_write;
    if (err != 0) {
        return err;
    }
    if (num_write >= size) {
        return 0;
    }
    size -= num_write;
    PFFAT_CountAllocatedClusters(&p_file->p_sfd->ffd, p_file->cursor.position + size, &num_alloc);
    p_vol = (p_file == NULL) ? NULL : p_file->p_sfd->dir_entry.p_vol;
    {
        u32 alloc_bytes = num_alloc << (p_vol->bpb.log2_bytes_per_sector + p_vol->bpb.log2_sectors_per_cluster);
        u32 end = p_file->cursor.position + size;
        extended = 0;
        extend = (end > alloc_bytes) ? end - alloc_bytes : 0;
    }
    while (extend != 0 || size >= p_vol->bpb.bytes_per_sector) {
        if (extend != 0) {
            err = fn_803DABBC(p_file, extend, &extended);
            if (err != 0 && size == extend) {
                return err;
            }
            if (extended == 0) {
                extend = 0;
            }
            extend -= extended;
        }
        while (size >= extend + extended && size >= p_vol->bpb.bytes_per_sector) {
            err = PFFILE_Cursor_WriteBodySectors(p_file, p_buf + *p_size_write, size, &num_write);
            *p_size_write += num_write;
            if (err != 0) {
                return err;
            }
            if (num_write == 0) {
                return 0;
            }
            size -= num_write;
            if (size == 0) {
                break;
            }
        }
    }
    err = PFFILE_Cursor_WriteTailSector(p_file, p_buf + *p_size_write, size, &num_write);
    *p_size_write += num_write;
    if (err != 0) {
        return err;
    }
    return 0;
}

void PFFILE_Cursor_MoveToEnd(PF2_FILE* p_file) {
    PF2_VOLUME* p_vol;

    p_file->cursor.position = p_file->p_sfd->dir_entry.file_size;
    if (p_file == NULL) {
        p_vol = NULL;
    } else {
        p_vol = p_file->p_sfd->dir_entry.p_vol;
    }
    p_file->cursor.file_sector_index = p_file->cursor.position >> p_vol->bpb.log2_bytes_per_sector;
    p_file->cursor.offset_in_sector = p_file->cursor.position & (p_vol->bpb.bytes_per_sector - 1);
}

void PFFILE_Cursor_MoveToClusterEnd(PF2_FILE* p_file, u32 size) {
    PF2_VOLUME* p_vol;
    u32 num_alloc_clusters;

    if (p_file == NULL) {
        p_vol = NULL;
    } else {
        p_vol = p_file->p_sfd->dir_entry.p_vol;
    }
    PFFAT_CountAllocatedClusters(&p_file->p_sfd->ffd, size, &num_alloc_clusters);
    if (num_alloc_clusters > (0xFFFFFFFF >> (p_vol->bpb.log2_bytes_per_sector + p_vol->bpb.log2_sectors_per_cluster))) {
        p_file->cursor.position = 0xFFFFFFFF;
        if (p_file == NULL) {
            p_vol = NULL;
        } else {
            p_vol = p_file->p_sfd->dir_entry.p_vol;
        }
        p_file->cursor.file_sector_index = p_file->cursor.position >> p_vol->bpb.log2_bytes_per_sector;
        p_file->cursor.offset_in_sector = p_file->cursor.position & (p_vol->bpb.bytes_per_sector - 1);
    } else {
        p_file->cursor.position = num_alloc_clusters << (p_vol->bpb.log2_bytes_per_sector + p_vol->bpb.log2_sectors_per_cluster);
        if (p_file == NULL) {
            p_vol = NULL;
        } else {
            p_vol = p_file->p_sfd->dir_entry.p_vol;
        }
        p_file->cursor.file_sector_index = p_file->cursor.position >> p_vol->bpb.log2_bytes_per_sector;
        p_file->cursor.offset_in_sector = p_file->cursor.position & (p_vol->bpb.bytes_per_sector - 1);
    }
}

PF2_SFD* PFFILE_GetSFD(PF2_VOLUME* p_vol, PF2_DIR_ENT* p_ent) {
    u32 i;
    u32 sfd_num;
    PF2_SFD* p_first_free_SFD;

    sfd_num = 0;
    p_first_free_SFD = NULL;
    for (i = 0; i < 5; ++i) {
        if ((p_vol->sfds[i].stat & 1) == 0 || (p_vol->sfds[i].stat & 1) != 0 && ((p_vol->sfds[i].stat == 0) & 2) != 0) {
            if (!p_first_free_SFD) {
                p_first_free_SFD = &p_vol->sfds[i];
                sfd_num = i;
            }
        } else {
            if (p_ent->p_vol == p_vol->sfds[i].dir_entry.p_vol && p_ent->entry_sector == p_vol->sfds[i].dir_entry.entry_sector && p_ent->entry_offset == p_vol->sfds[i].dir_entry.entry_offset) {
                return &p_vol->sfds[i];
            }
        }
    }
    if (!p_first_free_SFD) {
        return NULL;
    }

    p_first_free_SFD->stat = 3;
    p_first_free_SFD->num_handlers = 0;
    p_first_free_SFD->dir_entry = *p_ent;
    p_first_free_SFD->lock.mode = 0;
    p_first_free_SFD->lock.count = 0;
    p_first_free_SFD->lock.wcount = 0;
    p_first_free_SFD->lock.owner = NULL;
    p_first_free_SFD->lock.resource = 0;
    PFFAT_InitFFD(&p_first_free_SFD->ffd, NULL, (PF_VOLUME*)p_ent->p_vol, &p_first_free_SFD->dir_entry.start_cluster);

    if ((p_vol->cluster_link.flag & 1) != 0) {
        p_first_free_SFD->ffd.cluster_link.buffer = &p_vol->cluster_link.buffer[sfd_num * p_vol->cluster_link.link_max];
        VFipf_memset(p_first_free_SFD->ffd.cluster_link.buffer, 0, 4 * p_vol->cluster_link.link_max);
        p_first_free_SFD->ffd.cluster_link.max_count = p_vol->cluster_link.link_max;
        p_first_free_SFD->ffd.cluster_link.interval = p_vol->cluster_link.interval;
        p_first_free_SFD->ffd.cluster_link.interval_offset = 0;
        p_first_free_SFD->ffd.cluster_link.position = 0;
        p_first_free_SFD->ffd.cluster_link.save_index = 0;
        if (p_ent->file_size) {
            if (p_first_free_SFD->ffd.cluster_link.max_count) {
                *p_first_free_SFD->ffd.cluster_link.buffer = p_ent->start_cluster;
                ++p_first_free_SFD->ffd.cluster_link.position;
            }
        }
    }

    return p_first_free_SFD;
}

int PFFILE_createEmptyFile(PF2_VOLUME* p_vol, PF2_DIR_ENT* p_file_ent, PF_STR* p_filename) {
    PF2_DIR_ENT ent;
    u8 buf[32];
    u32 position;
    u8 num_entry_LFNs;
    u32 i;
    u8 sum;
    u32 OldSector;
    u32 NextChain[2];
    PF_FFD ffd;
    PF_FAT_HINT hint;
    u32 success_size;
    s32 pozIdx;
    s32 err;
    s32 namelength;

    ent = *p_file_ent;
    namelength = (u16)PFSTR_StrNumChar(p_filename, 1);
    if (namelength + ent.path_len > 0x103) {
        return 1;
    }
    if (namelength > 0xFF) {
        return 1;
    }
    PFFAT_InitFFD(&ffd, &hint, (PF_VOLUME*)ent.p_vol, &ent.start_cluster);

    if (p_vol->num_opened_files >= 5) {
        return 21;
    }

    err = fn_803E7E14(p_file_ent->short_name, p_filename);
    if (err != 0) {
        if (p_file_ent->short_name[0] == 0) {
            return 1;
        }
    }

    if (err != 0) {
        err = PFENT_AdjustSFN(&ent, p_file_ent->short_name);
        if (err) {
            return err;
        }
        if (VFiPFSTR_GetCodeMode(p_filename) == 1) {
            PFPATH_transformInUnicode(p_file_ent->long_name, VFiPFSTR_GetStrPos(p_filename, 1));
        } else {
            VFipf_w_strcpy(p_file_ent->long_name, (const u16*)VFiPFSTR_GetStrPos(p_filename, 1));
        }
    } else {
        p_file_ent->long_name[0] = 0;
    }

    if (p_vol->bpb.fat_type == 2) {
        p_file_ent->start_cluster = 1;
    } else {
        p_file_ent->start_cluster = 0;
    }

    p_file_ent->file_size = 0;
    p_file_ent->p_vol = p_vol;
    p_file_ent->small_letter_flag = 0;
    p_file_ent->attr = 0x20;

    p_file_ent->create_time_ms = PFENT_getcurrentDateTimeForEnt((s16*)&p_file_ent->create_date, (s16*)&p_file_ent->create_time);
    p_file_ent->access_date = p_file_ent->create_date;
    p_file_ent->modify_time = p_file_ent->create_time;
    p_file_ent->modify_date = p_file_ent->create_date;

    if (p_file_ent->long_name[0] != 0 && (p_file_ent->small_letter_flag & 0x18) == 0) {
        num_entry_LFNs = namelength / 13 + (namelength % 13 != 0);
        err = PFENT_allocateEntryPos(p_file_ent, num_entry_LFNs + 1, &ffd, NextChain, (PF2_STR*)p_filename, (u32*)&pozIdx);
        if (err) {
            return err;
        }

        if ((lbl_805644C0.flags & 2) == 2) {
            PFPATH_AdjustExtShortName(p_file_ent->short_name, pozIdx);
        }

        p_file_ent->num_entry_LFNs = num_entry_LFNs;
        OldSector = p_file_ent->entry_sector;
        sum = PFENT_CalcCheckSum(p_file_ent);

        position = (u32)NextChain;
        for (i = num_entry_LFNs; i >= 1; i--) {
            PFENT_storeLFNEntryFieldsToBuf(buf, p_file_ent, i, sum, i == num_entry_LFNs);
            err = PFSEC_WriteData((PF_VOLUME*)p_vol, buf, OldSector, p_file_ent->entry_offset, 32, &success_size, 0);
            if (err) {
                return err;
            }
            if (success_size != 32) {
                return 17;
            }
            p_file_ent->entry_offset += 32;
            if (p_file_ent->entry_offset >= p_vol->bpb.bytes_per_sector) {
                p_file_ent->entry_offset = 0;
                OldSector = *(u32*)position;
                position += 4;
            }
        }
        p_file_ent->entry_sector = OldSector;
    } else {
        err = PFENT_allocateEntry(p_file_ent, 1, &ffd, NextChain, (PF2_STR*)p_filename);
        if (err) {
            return err;
        }
    }

    if (p_file_ent->start_cluster == 1) {
        p_file_ent->start_cluster = 0;
    }

    return PFENT_updateEntry(p_file_ent, 1);
}

static inline int PFFILE_IsOpened(PF2_DIR_ENT* p_ent) {
    PF2_SFD* p_sfd = p_ent->p_vol->sfds;
    int i;

    for (i = 0; i < 5; i++, p_sfd++) {
        if ((p_sfd->stat & 1) && (p_sfd->stat & 2) && p_ent->p_vol == p_sfd->dir_entry.p_vol &&
            p_ent->entry_sector == p_sfd->dir_entry.entry_sector && p_ent->entry_offset == p_sfd->dir_entry.entry_offset) {
            return 1;
        }
    }
    return 0;
}

int PFFILE_p_remove(PF2_VOLUME* p_vol, PF_STR* p_path_str) {
    PF_STR dir_path;
    PF_STR filename;
    PF2_ENT_ITER_L iter;
    PF2_DIR_ENT ent;
    PF_FAT_HINT hint;
    u32 start_cluster;
    int err;
    int opened;

    err = PFPATH_SplitPath(p_path_str, &dir_path, &filename);
    if (err != 0) {
        return err;
    }
    err = PFENT_ITER_GetEntryOfPath(&iter, &ent, p_vol, p_path_str, 0);
    if (err != 0) {
        return err;
    }
    hint = *iter.ffd.p_hint;
    if ((ent.attr & 0x19) != 0) {
        return 11;
    }
    opened = PFFILE_IsOpened(&ent);
    if (opened != 0) {
        return 0x13;
    }
    start_cluster = ent.start_cluster;
    iter.ffd.p_hint = &hint;
    err = PFENT_RemoveEntry(&ent, &iter);
    if (err != 0) {
        return err;
    }
    return PFFAT_FreeChain(&iter.ffd, start_cluster, -1, ent.file_size);
}

static inline PF2_FILE* PFFILE_GetFreeUFD(PF2_VOLUME* p_vol) {
    s32 i;

    for (i = 0; i < 5; i++) {
        if ((p_vol->ufds[i].stat & 1) == 0) {
            return &p_vol->ufds[i];
        }
    }
    return 0;
}

int PFFILE_p_fopen(PF2_VOLUME* p_vol, PF_STR* p_path_str, s32 mode, PF2_FILE** pp_file) {
    PF2_DIR_ENT ent;
    PF2_ENT_ITER_L iter;
    PF2_SFD* p_sfd;
    PF2_FILE* p_file;
    s32 err;
    u16 access_time;
    PF_STR file_str;
    PF_STR dir_str;
    PF_FFD ffd;
    PF_FAT_HINT hint;
    s8 tmp_local[512];
    s32 namelength;

    *pp_file = NULL;

    err = PFPATH_SplitPath(p_path_str, &dir_str, &file_str);
    if (err != 0) {
        return 1;
    }

    err = PFENT_ITER_GetEntryOfPath(&iter, &ent, p_vol, p_path_str, 1);
    if (err != 0) {
        return err;
    }

    if ((ent.attr & 0x10) == 0) {
        return 1;
    }

    if (VFiPFSTR_GetCodeMode(&file_str) == 2) {
        namelength = (u16)PFSTR_StrNumChar(&file_str, 1);
        if (namelength > 255) {
            return 1;
        }
        PFPATH_transformFromUnicodeToNormal(tmp_local, (const u16*)VFiPFSTR_GetStrPos(&file_str, 1));
    }
    VFiPFSTR_SetLocalStr(&file_str, tmp_local);

    if ((mode & 2) != 0) {
        PFFAT_InitFFD(&ffd, &hint, (PF_VOLUME*)ent.p_vol, &ent.start_cluster);
        err = PFENT_findEntry(&ffd, &ent, 0, (PF2_STR*)&file_str, 0x7F, 0);
        if (err != 0) {
            return 3;
        }

        if ((mode & 8) != 0 && (ent.attr & 1) != 0) {
            return 10;
        }

        if ((ent.attr & 0x10) != 0) {
            return 23;
        }

        PFENT_getcurrentDateTimeForEnt((s16*)&ent.access_date, (s16*)&access_time);
    } else {
        err = PFFILE_createEmptyFile(p_vol, &ent, &file_str);
        if (err == 8) {
            if ((mode & 0x10) != 0) {
                return 8;
            }

            if ((mode & 1) != 0) {
                if (PFFILE_IsOpened(&ent)) {
                    return 8;
                }
            }

            if ((ent.attr & 1) != 0 && ((mode & 1) != 0 || (mode & 4) != 0 || (mode & 8) != 0)) {
                return 10;
            }

            if ((ent.attr & 0x10) != 0) {
                return 23;
            }

            if ((mode & 1) != 0) {
                if (ent.start_cluster >= 2 && ent.start_cluster != (u32)-1 && ent.file_size != 0) {
                    PFFAT_FreeChain(&iter.ffd, ent.start_cluster, -1, ent.file_size);
                }
                ent.start_cluster = 0;
                ent.file_size = 0;
                PFENT_getcurrentDateTimeForEnt((s16*)&ent.modify_date, (s16*)&ent.modify_time);
                ent.access_date = ent.modify_date;
            } else {
                PFENT_getcurrentDateTimeForEnt((s16*)&ent.access_date, (s16*)&access_time);
            }
        } else if (err != 0) {
            return err;
        }
    }

    p_vol = ent.p_vol;
    p_sfd = PFFILE_GetSFD(p_vol, &ent);
    if (p_sfd == NULL) {
        return 21;
    }

    p_file = PFFILE_GetFreeUFD(p_vol);
    if (p_file == NULL) {
        return 22;
    }

    p_file->p_sfd = p_sfd;
    p_file->stat = 1;
    p_file->open_mode = mode;
    p_file->last_error = 0;
    p_file->lock_count = 0;
    PFFAT_InitHint(&p_file->hint);

    p_file->cursor.sector = -1;
    p_file->cursor.position = 0;
    PFFILE_Cursor_Recalc(p_file);

    if ((mode & 0x1) != 0) {
        p_file->p_sfd->stat |= 4u;
    }
    if ((p_file->open_mode & 4) != 0) {
        p_file->cursor.position = p_file->p_sfd->dir_entry.file_size;
        PFFILE_Cursor_Recalc(p_file);
    }

    p_sfd->num_handlers++;
    *pp_file = p_file;
    return 0;
}

int PFFILE_p_fread(PF2_VOLUME* p_vol, u8* p_buf, u32 size, u32 count, PF2_FILE* p_file, u32* p_count_read) {
    u32 size_read;
    int err;

    size_read = 0;
    *p_count_read = 0;
    if ((p_file->open_mode & 8) == 0 && ((p_file->open_mode & 1) != 0 || (p_file->open_mode & 4) != 0)) {
        return 10;
    }
    if ((p_file->p_sfd->lock.mode & 3) != 0 && p_file->lock_count == 0) {
        return 25;
    }
    if (p_file->cursor.position >= p_file->p_sfd->dir_entry.file_size) {
        return 28;
    }
    err = PFFILE_Cursor_Read(p_file, p_buf, size * count, &size_read);
    *p_count_read = size_read / size;
    if (err != 0) {
        return err;
    }
    return 0;
}

int PFFILE_p_fwrite(PF2_VOLUME* p_vol, u8* p_buf, u32 size, u32 count, PF2_FILE* p_file, u32* p_count_written) {
    u32 append_size;
    PF_CACHE_PAGE* p_page;
    u32 is_hit;
    u32 size_written;
    s32 err;

    size_written = 0;
    *p_count_written = 0;
    if ((p_file->open_mode & 8) == 0 && (p_file->open_mode & 2) != 0) {
        return 10;
    }
    if ((p_file->p_sfd->lock.mode & 3) != 0 && ((p_file->p_sfd->lock.mode & 1) != 0 || (p_file->p_sfd->lock.mode & 2) != 0 && !p_file->lock_count)) {
        return 25;
    }

    if ((p_file->open_mode & 4) != 0) {
        p_file->cursor.position = p_file->p_sfd->dir_entry.file_size;
        PFFILE_Cursor_Recalc(p_file);
    }

    if (p_file->cursor.position > p_file->p_sfd->dir_entry.file_size) {
        append_size = p_file->cursor.position - p_file->p_sfd->dir_entry.file_size;
        p_file->cursor.position = p_file->p_sfd->dir_entry.file_size;
        p_file->cursor.file_sector_index = p_file->cursor.position >> p_vol->bpb.log2_bytes_per_sector;
        p_file->cursor.offset_in_sector = p_file->cursor.position & (p_vol->bpb.bytes_per_sector - 1);
        err = PFCACHE_AllocateDataPage((PF_VOLUME*)p_vol, -1, &p_page, &is_hit);
        if (err != 0) {
            return err;
        }
        VFipf_memset(p_page->p_buf, 0, p_vol->bpb.bytes_per_sector);
        while (append_size) {
            if (append_size > p_vol->bpb.bytes_per_sector) {
                err = PFFILE_Cursor_Write(p_file, p_page->p_buf, p_vol->bpb.bytes_per_sector, &size_written);
                if (err != 0) {
                    return err;
                }
            } else {
                err = PFFILE_Cursor_Write(p_file, p_page->p_buf, append_size, &size_written);
                if (err != 0) {
                    return err;
                }
                break;
            }
            append_size -= p_vol->bpb.bytes_per_sector;
        }
        PFCACHE_FreeDataPage((PF_VOLUME*)p_vol, p_page);
    }
    err = PFFILE_Cursor_Write(p_file, p_buf, size * count, &size_written);
    *p_count_written = size_written / size;
    if (err != 0) {
        return err;
    }
    return 0;
}

void PFFILE_FinalizeAllFiles(PF2_VOLUME* p_vol) {
    u16 i;
    PF2_SFD* p_sfd;

    for (i = 0; i < 5; i++) {
        p_sfd = &p_vol->sfds[i];
        p_sfd->stat = 0;
        PFFAT_FinalizeFFD(&p_sfd->ffd);
    }
    p_vol->ufds[0].stat &= ~1;
    p_vol->ufds[1].stat &= ~1;
    p_vol->ufds[2].stat &= ~1;
    p_vol->ufds[3].stat &= ~1;
    p_vol->ufds[4].stat &= ~1;
    p_vol->num_opened_files = 0;
}

int PFFILE_remove(PF_STR* p_path_str) {
    PF2_VOLUME* p_vol;
    int err;

    p_vol = PFPATH_GetVolumeFromPath(p_path_str);
    PF_enterCritical(&p_vol->critical);
    err = PFVOL_CheckForWrite(p_vol);
    if (err != 0) {
        PF_exitCritical(&p_vol->critical);
        lbl_805644C0.last_error = err;
        p_vol->last_error = err;
        return err;
    }
    p_vol->unk1644 = 0;
    err = PFFILE_p_remove(p_vol, p_path_str);
    if (err != 0) {
        PF_exitCritical(&p_vol->critical);
        lbl_805644C0.last_error = err;
        p_vol->last_error = err;
        return err;
    }
    err = PFCACHE_FlushFATCache(p_vol);
    if (err != 0) {
        lbl_805644C0.last_error = err;
        p_vol->last_error = err;
    }
    PF_exitCritical(&p_vol->critical);
    return err;
}

int PFFILE_fopen(PF_STR* p_path_str, s32 mode, PF2_FILE** pp_file) {
    PF2_VOLUME* p_vol;
    int err;

    *pp_file = NULL;
    p_vol = PFPATH_GetVolumeFromPath(p_path_str);
    PF_enterCritical(&p_vol->critical);
    err = PFVOL_CheckForWrite(p_vol);
    if (err != 0 && (err != 11 || mode != 2)) {
        PF_exitCritical(&p_vol->critical);
        lbl_805644C0.last_error = err;
        p_vol->last_error = err;
        return err;
    }
    err = PFFILE_p_fopen(p_vol, p_path_str, mode, pp_file);
    if (err != 0) {
        lbl_805644C0.last_error = err;
        p_vol->last_error = err;
    } else {
        p_vol->num_opened_files++;
    }
    PF_exitCritical(&p_vol->critical);
    return err;
}

int PFFILE_fclose(PF2_FILE* p_file) {
    PF2_VOLUME* p_vol;
    s32 err;
    s32 ret;

    ret = 0;
    p_vol = (p_file == NULL) ? NULL : p_file->p_sfd->dir_entry.p_vol;
    PF_enterCritical(&p_vol->critical);
    err = PFVOL_CheckForWrite(p_vol);
    if (err != 0 && (err != 11 || p_file->open_mode != 2)) {
        PF_exitCritical(&p_vol->critical);
        lbl_805644C0.last_error = err;
        p_vol->last_error = err;
        return err;
    }
    if ((p_file->p_sfd->stat & 1) == 0 || (p_file->p_sfd->stat & 2) == 0) {
        PF_exitCritical(&p_vol->critical);
        lbl_805644C0.last_error = 10;
        p_vol->last_error = 10;
        return 10;
    }
    p_vol->unk1644 = (s32)p_file;

    if (p_file->p_sfd->num_handlers - 1 <= 0 && (p_file->p_sfd->dir_entry.attr & 0x19) == 0 && (err & 0xB) == 0 && ((p_file->p_sfd->stat & 4) || (p_vol->file_config & 1) != 1)) {
        ret = PFENT_updateEntry(&p_file->p_sfd->dir_entry, 1);
    }

    if (p_file->lock_count > 0) {
        if (p_file->p_sfd->lock.mode & 1) {
            p_file->p_sfd->lock.count -= p_file->lock_count;
            p_file->lock_count = 0;
            if (p_file->p_sfd->lock.count == 0) {
                fn_803EBB58((PF_FILE*)p_file);
            }
            p_file->p_sfd->lock.mode &= ~3;
        } else if (p_file->p_sfd->lock.owner != (PF_FILE*)p_file) {
            ret = 25;
        } else {
            p_file->p_sfd->lock.count = 0;
            p_file->lock_count = 0;
            p_file->p_sfd->lock.owner = NULL;
            fn_803EBB58((PF_FILE*)p_file);
            p_file->p_sfd->lock.mode &= ~3;
        }
    }

    if (ret) {
        lbl_805644C0.last_error = ret;
        p_file->p_sfd->ffd_p_vol->last_error = ret;
        p_file->last_error = ret;
    } else {
        if (p_vol->cache_mode & 2) {
            ret = PFCACHE_FlushFATCache(p_vol);
            if (ret) {
                lbl_805644C0.last_error = ret;
                p_file->p_sfd->ffd_p_vol->last_error = ret;
                p_file->last_error = ret;
            } else {
                ret = PFCACHE_FlushDataCacheSpecific(p_vol, p_file);
                if (ret) {
                    lbl_805644C0.last_error = ret;
                    p_file->p_sfd->ffd_p_vol->last_error = ret;
                    p_file->last_error = ret;
                }
            }
        }
        if (ret == 0) {
            if (!--p_file->p_sfd->num_handlers) {
                p_file->p_sfd->stat &= ~1u;
                p_file->p_sfd->ffd.cluster_link.buffer = 0;
            }
            p_file->stat &= ~1u;
            p_vol->num_opened_files--;
        }
    }

    p_vol->unk1644 = 0;
    PF_exitCritical(&p_vol->critical);
    return ret;
}

int fn_803E5A50(void* buf, u32 size, u32 count, PF2_FILE* file, u32* count_read) {
    int err;
    PF2_VOLUME* p_vol;
    u32 size_read;

    *count_read = 0;
    p_vol = (file == NULL) ? NULL : file->p_sfd->dir_entry.p_vol;
    PF_enterCritical(&p_vol->critical);
    err = PFVOL_CheckForRead(p_vol);
    if (err != 0) {
        PF_exitCritical(&p_vol->critical);
        lbl_805644C0.last_error = err;
        p_vol->last_error = err;
        return err;
    }
    if ((file->p_sfd->stat & 1) == 0 || (file->p_sfd->stat & 2) == 0) {
        PF_exitCritical(&p_vol->critical);
        lbl_805644C0.last_error = 0x26;
        p_vol->last_error = 0x26;
        return 0x26;
    }
    p_vol->unk1644 = (s32)file;
    err = PFFILE_p_fread(p_vol, (u8*)buf, size, count, file, &size_read);
    *count_read = size_read;
    p_vol->unk1644 = 0;
    if (err != 0) {
        lbl_805644C0.last_error = err;
        file->p_sfd->ffd_p_vol->last_error = err;
        file->last_error = err;
    }
    PF_exitCritical(&p_vol->critical);
    return err;
}

int fn_803E5B8C(void* buf, u32 size, u32 count, PF2_FILE* file, u32* count_written) {
    int err;
    PF2_VOLUME* p_vol;
    u32 size_written;

    *count_written = 0;
    p_vol = (file == NULL) ? NULL : file->p_sfd->dir_entry.p_vol;
    PF_enterCritical(&p_vol->critical);
    err = PFVOL_CheckForWrite(p_vol);
    if (err != 0) {
        PF_exitCritical(&p_vol->critical);
        lbl_805644C0.last_error = err;
        p_vol->last_error = err;
        return err;
    }
    if ((file->p_sfd->stat & 1) == 0 || (file->p_sfd->stat & 2) == 0) {
        PF_exitCritical(&p_vol->critical);
        lbl_805644C0.last_error = 0x26;
        p_vol->last_error = 0x26;
        return 0x26;
    }
    p_vol->unk1644 = (s32)file;
    err = PFFILE_p_fwrite(p_vol, (u8*)buf, size, count, file, &size_written);
    *count_written = size_written;
    p_vol->unk1644 = 0;
    if (err != 0) {
        lbl_805644C0.last_error = err;
        file->p_sfd->ffd_p_vol->last_error = err;
        file->last_error = err;
    }
    if (size_written != 0) {
        PFENT_getcurrentDateTimeForEnt((s16*)&file->p_sfd->dir_entry.modify_date, (s16*)&file->p_sfd->dir_entry.modify_time);
        file->p_sfd->dir_entry.access_date = file->p_sfd->dir_entry.modify_date;
        file->p_sfd->stat |= 4;
    }
    PF_exitCritical(&p_vol->critical);
    return err;
}

int PFFILE_fseek(PF2_FILE* p_file, s32 lOffset, s32 nOrigin) {
    PF2_VOLUME* p_vol;
    s32 err;
    u32 file_io;
    u32 wk_offset;

    p_vol = (p_file == NULL) ? NULL : p_file->p_sfd->dir_entry.p_vol;
    PF_enterCritical(&p_vol->critical);
    err = PFVOL_CheckForRead(p_vol);
    if (err != 0) {
        PF_exitCritical(&p_vol->critical);
        lbl_805644C0.last_error = err;
        p_vol->last_error = err;
        return err;
    }
    if ((p_file->p_sfd->stat & 1) == 0 || (p_file->p_sfd->stat & 2) == 0) {
        PF_exitCritical(&p_vol->critical);
        lbl_805644C0.last_error = 0x26;
        p_vol->last_error = 0x26;
        return 0x26;
    }
    switch (nOrigin) {
        case 1:
            file_io = p_file->cursor.position;
            break;
        case 0:
            file_io = 0;
            break;
        case 2:
            file_io = p_file->p_sfd->dir_entry.file_size;
            break;
        default:
            PF_exitCritical(&p_vol->critical);
            lbl_805644C0.last_error = 10;
            p_file->p_sfd->ffd_p_vol->last_error = 10;
            p_file->last_error = 10;
            return 10;
    }

    if (lOffset & 0x80000000) {
        wk_offset = ((~lOffset) & 0x7FFFFFFF) + 1;
        if (file_io < wk_offset) {
            PF_exitCritical(&p_vol->critical);
            lbl_805644C0.last_error = 10;
            p_file->p_sfd->ffd_p_vol->last_error = 10;
            p_file->last_error = 10;
            return 10;
        }
        file_io -= wk_offset;
    } else {
        if (((u32)lOffset) > (0xFFFFFFFF - file_io)) {
            PF_exitCritical(&p_vol->critical);
            lbl_805644C0.last_error = 0x25;
            p_file->p_sfd->ffd_p_vol->last_error = 0x25;
            p_file->last_error = 0x25;
            return 0x25;
        }
        file_io += lOffset;
    }
    p_file->cursor.sector = -1;
    p_file->cursor.position = 0;
    PFFILE_Cursor_Recalc(p_file);
    p_file->cursor.position = file_io;
    PFFILE_Cursor_Recalc(p_file);
    PF_exitCritical(&p_vol->critical);
    return err;
}

