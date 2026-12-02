#include <types.h>
#include <FAT/pf2.h>
#include <revolution/VF/pf_critical.h>

// HYPOTHESIS: the second build's PF_SFD; the directory entry is the same as PF_DIR_ENT.
typedef struct PF2_SFD_L {
    u32 stat;
    u8 ffd[0x38];
    PF_DIR_ENT dir_entry;
    PF_LOCK lock;
    u8 unk28C[0x10];
} PF2_SFD_L;

// HYPOTHESIS: layout of the second PrFile2 volume; the first fields are shared with
// the VF copy (PF_VOLUME) shifted by 0x3C, the rest is only known where used.
struct PF2_VOLUME {
    u8 _0[0x40];
    PF2_SFD_L sfds[5];
    u8 _d4c[0xE3C - 0xD4C];
    PF_SDD sdds[3];
    PF_DIR udds[3];
    s32 num_opened_files;
    s32 num_opened_directories;
    union {
        u8 _1624[0x1F80 - 0x1624];
        struct {
            u8 _pad1624[0x20];
            s32 unk1644;
        };
    };
    s32 last_error;
    u8 _1F84[0xC];
    PF_CRITICAL critical;
    u8 _1FA0[0x28];
};

// HYPOTHESIS: the PrFile2 volume set; only last_error is known.
extern struct PF2_VOLUME_SET {
    u8 _0[0x40];
    s32 last_error;
    u8 _44[0x1C];
    u32 flags;
} lbl_805644C0;

u32 VFiPFSTR_GetCodeMode(PF_STR* p_str);
int PFPATH_SplitPathPattern(PF_STR* path, PF_STR* dir_path, PF_STR* filename);
void PFPATH_SetSearchPattern(s8* short_pattern, u16* long_pattern, PF_STR* p_pattern);

// HYPOTHESIS: the directory-find state of the second PrFile2 build (PF_DTA in fat_vf.h, extended with
// the names the search returns).
typedef struct PF2_DTA_FULL {
    u32 unk0;
    u32 unk4;
    PF2_VOLUME* p_vol;     // 0x8
    u32 start_cluster;     // 0xC
    u32 index;             // 0x10
    u32 status;            // 0x14
    u8 num_entry_LFNs;     // 0x18
    u8 ordinal;            // 0x19
    u8 check_sum;          // 0x1A
    s8 attr;               // 0x1B
    s8 pattern[0x208];     // 0x1C
    u16 modify_time;       // 0x224
    u16 modify_date;       // 0x226
    u32 file_size;         // 0x228
    u8 entry_attr;         // 0x22C
    s8 short_name[13];     // 0x22D
    s8 long_name[0x20A];   // 0x23A
    u16 unk444[0x104];     // 0x444
    u16 w_short_name[13];  // 0x64C
    u16 w_long_name[261];  // 0x666
} PF2_DTA_FULL;

void VFiPFSTR_SetLocalStr(PF_STR* p_str, s8* p_local);
s32 PFPATH_transformInUnicode(u16* dst, const s8* src);
s32 PFPATH_transformFromUnicodeToNormal(s8* dst, const u16* src);
s8* VFipf_strcpy(s8* dst, const s8* src);
u16* VFipf_w_strcpy(u16* dst, const u16* src);

s32 PFDIR_p_fsnext(PF2_DTA* dta) {
    PF2_DTA_FULL* d = (PF2_DTA_FULL*)dta;
    PF_FAT_HINT hint;
    PF_STR pattern;
    PF_FFD ffd;
    PF_DIR_ENT ent;
    u32 lpos;
    u32 ppos;
    s32 err;
    int i;

    lpos = 0;
    ppos = 0;
    i = 0;
    if ((d->status & 1) == 1) {
        err = PFSTR_InitStr(&pattern, (const char*)d->pattern, 1);
    } else {
        err = PFSTR_InitStr(&pattern, (const char*)d->unk444, 2);
    }
    if (err != 0) return err;
    VFiPFSTR_SetLocalStr(&pattern, d->pattern);

    while (ppos < 999999) {
        if (d->index >= 999999) return 10;
        ent.start_cluster = d->start_cluster;
        PFFAT_InitFFD(&ffd, &hint, (PF_VOLUME*)d->p_vol, &ent.start_cluster);
        err = PFENT_findEntryPos(&ffd, (PF2_DIR_ENT*)&ent, d->index, (PF2_STR*)&pattern, d->attr, 0, &lpos, &ppos);
        if (err != 0) return err;
        d->index = ppos + 1;
        if (ppos == 999999) return 3;
        break;
    }

    VFipf_strcpy(d->short_name, ent.short_name);
    if ((d->status & 2) == 2) {
        PFPATH_transformInUnicode(d->w_short_name, d->short_name);
    }
    if (ent.long_name[0] != 0) {
        if ((lbl_805644C0.flags & 2) == 2) {
            lbl_805644C0.flags = (lbl_805644C0.flags & ~3) | 1;
            PFPATH_transformFromUnicodeToNormal(d->long_name, ent.long_name);
            lbl_805644C0.flags = (lbl_805644C0.flags & ~3) | 2;
        } else {
            PFPATH_transformFromUnicodeToNormal(d->long_name, ent.long_name);
        }
        if ((d->status & 2) == 2) {
            VFipf_w_strcpy(d->w_long_name, ent.long_name);
        }
    } else {
        d->long_name[0] = 0;
        if ((d->status & 2) == 2) {
            d->w_long_name[0] = 0;
        }
    }

    if (d->p_vol->num_opened_files != 0) {
        for (i = 0; i < 5; i++) {
            if ((d->p_vol->sfds[i].stat & 1) && (d->p_vol->sfds[i].stat & 2) &&
                (PF2_VOLUME*)ent.p_vol == (PF2_VOLUME*)d->p_vol->sfds[i].dir_entry.p_vol &&
                ent.entry_sector == d->p_vol->sfds[i].dir_entry.entry_sector &&
                ent.entry_offset == d->p_vol->sfds[i].dir_entry.entry_offset) {
                d->file_size = d->p_vol->sfds[i].dir_entry.file_size;
                d->modify_time = d->p_vol->sfds[i].dir_entry.modify_time;
                d->modify_date = d->p_vol->sfds[i].dir_entry.modify_date;
                d->entry_attr = d->p_vol->sfds[i].dir_entry.attr;
                d->num_entry_LFNs = d->p_vol->sfds[i].dir_entry.num_entry_LFNs;
                d->ordinal = d->p_vol->sfds[i].dir_entry.ordinal;
                d->check_sum = d->p_vol->sfds[i].dir_entry.check_sum;
                break;
            }
        }
    }
    if (d->p_vol->num_opened_files == 0 || i == 5) {
        d->file_size = ent.file_size;
        d->modify_time = ent.modify_time;
        d->modify_date = ent.modify_date;
        d->entry_attr = ent.attr;
        d->num_entry_LFNs = ent.num_entry_LFNs;
        d->ordinal = ent.ordinal;
        d->check_sum = ent.check_sum;
    }
    return 0;
}

void* PFDIR_GetSDD(void* arg0, void* arg1);

static inline PF_DIR* PFDIR_GetFreeDir(PF2_VOLUME* p_vol) {
    int i;

    for (i = 0; i < 3; i++) {
        if (!(p_vol->udds[i].stat & 1)) {
            return &p_vol->udds[i];
        }
    }
    return NULL;
}

s32 PFDIR_p_opendir(PF2_VOLUME* p_vol, PF_STR* p_path, PF2_DIR** pp_dir) {
    PF_DIR_ENT ent;
    PF_ENT_ITER iter;
    PF_SDD* p_sdd;
    PF_DIR* p_dir;
    s32 err;

    if ((PFSTR_StrNCmp(p_path, (const s8*)"\\", 1, 0, 1) == 0 ||
         PFSTR_StrNCmp(p_path, (const s8*)"/", 1, 0, 1) == 0) &&
        PFSTR_StrNCmp(p_path, (const s8*)"", 1, 1, 1) == 0) {
        err = PFENT_GetRootDir(p_vol, (PF2_DIR_ENT*)&ent);
        if (err != 0) return err;
    } else if ((u16)PFSTR_StrNumChar(p_path, 1) == 2 && PFSTR_StrNCmp(p_path, (const s8*)":", 1, 1, 1) == 0) {
        PFVOL_GetCurrentDir(p_vol, (PF2_DIR_ENT*)&ent);
    } else if ((u16)PFSTR_StrNumChar(p_path, 1) == 3 && PFSTR_StrNCmp(p_path, (const s8*)":", 1, 1, 1) == 0 &&
               (PFSTR_StrNCmp(p_path, (const s8*)"\\", 1, 2, 1) == 0 ||
                PFSTR_StrNCmp(p_path, (const s8*)"/", 1, 2, 1) == 0)) {
        err = PFENT_GetRootDir(p_vol, (PF2_DIR_ENT*)&ent);
        if (err != 0) return err;
    } else {
        if (PFSTR_StrNCmp(p_path, (const s8*)":", 1, 1, 1) == 0 &&
            (PFSTR_StrNCmp(p_path, (const s8*)"\\", 1, 2, 1) == 0 ||
             PFSTR_StrNCmp(p_path, (const s8*)"/", 1, 2, 1) == 0)) {
            PFSTR_MoveStrPos(p_path, 2);
        }
        err = PFENT_ITER_GetEntryOfPath((PF2_ENT_ITER*)&iter, (PF2_DIR_ENT*)&ent, p_vol, (PF2_STR*)p_path, 0);
        if (err != 0) return err;
        if (!(ent.attr & 0x10)) return 1;
    }

    p_sdd = (PF_SDD*)PFDIR_GetSDD(p_vol, &ent);
    if (p_sdd == NULL) return 0x15;

    p_dir = PFDIR_GetFreeDir(p_vol);
    if (p_dir == NULL) return 0x16;

    p_dir->p_sdd = p_sdd;
    p_dir->stat = 1;
    PFFAT_InitHint(&p_dir->hint);
    p_dir->cursor.physical_entry_index = 0;
    p_dir->cursor.logical_entry_index = 0;
    p_dir->cursor.logical_seek_index = 0;
    p_sdd->num_handlers++;
    *pp_dir = (PF2_DIR*)p_dir;
    return 0;
}

s32 PFDIR_p_fsfirst(PF2_VOLUME* p_vol, PF_STR* p_pattern, u8 attr, PF2_DTA* dta) {
    PF_DIR_ENT ent;
    PF_ENT_ITER iter;
    PF_STR dir_path;
    PF_STR filename;
    PF2_DTA_FULL* d = (PF2_DTA_FULL*)dta;
    s32 err;

    err = PFPATH_SplitPathPattern(p_pattern, &dir_path, &filename);
    if (err != 0) return err;

    err = PFENT_ITER_GetEntryOfPattern((PF2_ENT_ITER*)&iter, (PF2_DIR_ENT*)&ent, p_vol, (PF2_STR*)&dir_path);
    if (err != 0) return err;

    if (!(ent.attr & 0x10)) return 0x14;

    d->start_cluster = ent.start_cluster;
    d->index = 0;
    d->p_vol = (PF2_VOLUME*)ent.p_vol;
    d->attr = attr;
    d->status = 0;

    if (VFiPFSTR_GetCodeMode(&filename) == 1) {
        PFPATH_SetSearchPattern(d->pattern, 0, &filename);
        d->status |= 1;
    } else {
        PFPATH_SetSearchPattern(d->pattern, (u16*)d->unk444, &filename);
        d->status |= 2;
    }

    return PFDIR_p_fsnext(dta);
}

// HYPOTHESIS: the stat record, from the fields copied by p_fstat (same as the VF copy).
typedef struct PF2_DIR_STAT {
    u32 file_size;
    u16 access_date;
    u16 modify_time;
    u16 modify_date;
    u16 create_time;
    u16 create_date;
    u16 create_time_ms;
    u8 attr;
} PF2_DIR_STAT;

int PFENT_ITER_GetEntryOfPath(PF2_ENT_ITER* iter, PF2_DIR_ENT* entry, PF2_VOLUME* vol, PF2_STR* str, u32 no_look_last_token);

s32 PFDIR_p_fstat(PF2_VOLUME* p_vol, PF_STR* p_path, void* p_stat) {
    PF_DIR_ENT ent;
    PF_ENT_ITER iter;
    PF2_DIR_STAT* stat = (PF2_DIR_STAT*)p_stat;
    PF_DIR_ENT* p_open_ent;
    s32 err;
    int i;

    i = 0;
    err = PFENT_ITER_GetEntryOfPath((PF2_ENT_ITER*)&iter, (PF2_DIR_ENT*)&ent, p_vol, (PF2_STR*)p_path, 0);
    if (err != 0) return err;

    if (p_vol->num_opened_files != 0) {
        for (i = 0; i < 5; i++) {
            if ((p_vol->sfds[i].stat & 1) && (p_vol->sfds[i].stat & 2) &&
                (PF2_VOLUME*)ent.p_vol == (PF2_VOLUME*)p_vol->sfds[i].dir_entry.p_vol &&
                ent.entry_sector == p_vol->sfds[i].dir_entry.entry_sector &&
                ent.entry_offset == p_vol->sfds[i].dir_entry.entry_offset) {
                p_open_ent = &p_vol->sfds[i].dir_entry;
                stat->file_size = p_open_ent->file_size;
                stat->attr = p_open_ent->attr;
                stat->modify_time = p_open_ent->modify_time;
                stat->modify_date = p_open_ent->modify_date;
                stat->access_date = p_open_ent->access_date;
                stat->create_time = p_open_ent->create_time;
                stat->create_date = p_open_ent->create_date;
                stat->create_time_ms = p_open_ent->create_time_ms;
                break;
            }
        }
    }
    if (p_vol->num_opened_files == 0 || i == 5) {
        if (ent.attr & 0x10) {
            stat->file_size = 0;
        } else {
            stat->file_size = ent.file_size;
        }
        stat->attr = ent.attr;
        stat->modify_time = ent.modify_time;
        stat->modify_date = ent.modify_date;
        stat->access_date = ent.access_date;
        stat->create_time = ent.create_time;
        stat->create_date = ent.create_date;
        stat->create_time_ms = ent.create_time_ms;
    }
    return 0;
}

void PFDIR_FinalizeAllDirs(PF2_VOLUME* p_vol) {
    u32 i;
    u32 zero;
    PF_SDD* p_sdd;

    zero = 0;
    i = 0;
    do {
        p_sdd = &p_vol->sdds[(u16)i];
        p_sdd->stat = zero;
        PFFAT_FinalizeFFD(&p_sdd->ffd);
        i++;
    } while (i < 3);

    p_vol->udds[0].stat &= ~1;
    p_vol->udds[1].stat &= ~1;
    p_vol->udds[2].stat &= ~1;
    p_vol->num_opened_directories = 0;
}

int PFDIR_fsnext(PF2_DTA* dta) {
    PF2_VOLUME* p_vol;
    s32 err;

    p_vol = dta->p_vol;
    PF_enterCritical(&p_vol->critical);
    err = PFVOL_CheckForRead(p_vol);
    if (err != 0) {
        PF_exitCritical(&p_vol->critical);
        lbl_805644C0.last_error = err;
        p_vol->last_error = err;
        return err;
    }
    err = PFDIR_p_fsnext(dta);
    if (err != 0) {
        lbl_805644C0.last_error = err;
        p_vol->last_error = err;
    }
    PF_exitCritical(&p_vol->critical);
    return err;
}

int PFDIR_fsfirst(PF_STR* p_pattern, u8 attr, PF2_DTA* dta) {
    PF2_VOLUME* p_vol;
    s32 err;

    p_vol = PFPATH_GetVolumeFromPath(p_pattern);
    PF_enterCritical(&p_vol->critical);
    err = PFVOL_CheckForRead(p_vol);
    if (err != 0) {
        PF_exitCritical(&p_vol->critical);
        lbl_805644C0.last_error = err;
        p_vol->last_error = err;
        return err;
    }
    err = PFDIR_p_fsfirst(p_vol, p_pattern, attr, dta);
    if (err != 0) {
        dta->p_vol = 0;
        lbl_805644C0.last_error = err;
        p_vol->last_error = err;
    }
    PF_exitCritical(&p_vol->critical);
    return err;
}

int PFDIR_fstat(PF_STR* p_path, void* p_stat) {
    PF2_VOLUME* p_vol;
    s32 err;

    p_vol = PFPATH_GetVolumeFromPath(p_path);
    PF_enterCritical(&p_vol->critical);
    err = PFVOL_CheckForRead(p_vol);
    if (err != 0) {
        PF_exitCritical(&p_vol->critical);
        lbl_805644C0.last_error = err;
        p_vol->last_error = err;
        return err;
    }
    err = PFDIR_p_fstat(p_vol, p_path, p_stat);
    if (err != 0) {
        lbl_805644C0.last_error = err;
        p_vol->last_error = err;
    }
    PF_exitCritical(&p_vol->critical);
    return err;
}

int PFDIR_opendir(PF_STR* p_path, PF2_DIR** pp_dir) {
    PF2_VOLUME* p_vol;
    s32 err;

    p_vol = PFPATH_GetVolumeFromPath(p_path);
    PF_enterCritical(&p_vol->critical);
    err = PFVOL_CheckForRead(p_vol);
    if (err != 0) {
        PF_exitCritical(&p_vol->critical);
        lbl_805644C0.last_error = err;
        p_vol->last_error = err;
        return err;
    }
    err = PFDIR_p_opendir(p_vol, p_path, pp_dir);
    if (err != 0) {
        lbl_805644C0.last_error = err;
        p_vol->last_error = err;
    } else {
        p_vol->num_opened_directories++;
    }
    PF_exitCritical(&p_vol->critical);
    return err;
}

void PFCLUSTER_UpdateLastAccessCluster(PF_FILE* p_file, u32 sector) {
    PF_BPB* bpb;
    u32 index;

    if (p_file->cursor.position == 0) {
        p_file->p_sfd->ffd.last_access_cluster.cluster = 0;
        p_file->p_sfd->ffd.last_access_cluster.chain_index = 0;
        return;
    }
    if (p_file == 0) {
        bpb = 0;
    } else {
        bpb = (PF_BPB*)p_file->p_sfd->dir_entry.p_vol;
    }
    if ((p_file->cursor.position & (bpb->bytes_per_sector - 1)) == 0) {
        index = p_file->cursor.file_sector_index;
        if ((index & (bpb->sectors_per_cluster - 1)) == 0) {
            if (index == 0) {
                return;
            }
            index--;
            p_file->p_sfd->ffd.last_access_cluster.chain_index = index >> bpb->log2_sectors_per_cluster;
            p_file->p_sfd->ffd.last_access_cluster.cluster = ((sector - 1 - bpb->first_data_sector) >> bpb->log2_sectors_per_cluster) + 2;
            return;
        }
    }
    p_file->p_sfd->ffd.last_access_cluster.chain_index = p_file->cursor.file_sector_index >> bpb->log2_sectors_per_cluster;
    p_file->p_sfd->ffd.last_access_cluster.cluster = ((sector - bpb->first_data_sector) >> bpb->log2_sectors_per_cluster) + 2;
}

// HYPOTHESIS: a PrFile2 directory handle; same layout as PF_DIR.
struct PF2_DIR {
    u32 stat;
    PF_SDD* p_sdd;
};

int PFDIR_closedir(PF2_DIR* dir) {
    PF2_VOLUME* p_vol;
    s32 err;
    PF_SDD* p_sdd;

    if (dir == 0) {
        p_vol = 0;
    } else {
        p_vol = (PF2_VOLUME*)dir->p_sdd->dir_entry.p_vol;
    }
    PF_enterCritical(&p_vol->critical);
    err = PFVOL_CheckForRead(p_vol);
    if (err != 0) {
        PF_exitCritical(&p_vol->critical);
        lbl_805644C0.last_error = err;
        p_vol->last_error = err;
        return err;
    }
    p_sdd = dir->p_sdd;
    if ((p_sdd->stat & 1) == 0 || (p_sdd->stat & 2) == 0) {
        PF_exitCritical(&p_vol->critical);
        lbl_805644C0.last_error = 10;
        p_vol->last_error = 10;
        return 10;
    }
    p_sdd->num_handlers--;
    if (p_sdd->num_handlers == 0) {
        dir->p_sdd->stat &= ~1;
    }
    dir->stat &= ~1;
    p_vol->num_opened_directories--;
    PF_exitCritical(&p_vol->critical);
    return 0;
}

int PFDIR_mkdir(PF_STR* p_path) {
    PF2_VOLUME* p_vol;
    s32 err;

    p_vol = PFPATH_GetVolumeFromPath(p_path);
    PF_enterCritical(&p_vol->critical);
    err = PFVOL_CheckForWrite(p_vol);
    if (err != 0) {
        PF_exitCritical(&p_vol->critical);
        lbl_805644C0.last_error = err;
        p_vol->last_error = err;
        return err;
    }
    p_vol->unk1644 = 0;
    err = PFDIR_p_mkdir(p_vol, p_path, 0, 0);
    if (err != 0) {
        lbl_805644C0.last_error = err;
        p_vol->last_error = err;
    } else {
        err = PFCACHE_FlushFATCache(p_vol);
        if (err != 0) {
            lbl_805644C0.last_error = err;
            p_vol->last_error = err;
        } else {
            err = PFCACHE_FlushDataCacheSpecific(p_vol, 0);
            if (err != 0) {
                lbl_805644C0.last_error = err;
                p_vol->last_error = err;
            }
        }
    }
    p_vol->unk1644 = 0;
    PF_exitCritical(&p_vol->critical);
    return err;
}

// TODO: clean up, give variables real names
/* jj_803DADEC */
extern s32 fn_803E2414(void *, void *, s32, void *);

typedef struct Fn803DADECCopy {
    u32 words[0x90];
} Fn803DADECCopy;

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
void *PFDIR_GetSDD(void *arg0, void *arg1) {
    u8 *walk = (u8 *)arg0;
    u8 *candidate = (u8 *)arg0 + 0xE3C;
    u8 *freeEntry = 0;
    int i;

    for (i = 0; i < 3; i++) {
        if (!(*(u32 *)(walk + 0xE3C) & 1) ||
            (((*(u32 *)(walk + 0xE3C) & 1) &&
              ((*(u32 *)(walk + 0xE3C) == 0) & 2)))) {
            if (freeEntry == 0)
                freeEntry = candidate;
        } else if (*(u32 *)((u8 *)arg1 + 0x22C) == *(u32 *)(walk + 0x10A8) &&
                   *(u32 *)((u8 *)arg1 + 0x238) == *(u32 *)(walk + 0x10B4) &&
                   *(u16 *)((u8 *)arg1 + 0x23C) == *(u16 *)(walk + 0x10B8)) {
            return (u8 *)arg0 + i * 0x280 + 0xE3C;
        }
        walk += 0x280;
        candidate += 0x280;
    }

    if (freeEntry == 0)
        return 0;

    *(u32 *)freeEntry = 3;
    *(u16 *)(freeEntry + 4) = 0;
    *(Fn803DADECCopy *)(freeEntry + 0x40) = *(Fn803DADECCopy *)arg1;
    fn_803E2414(freeEntry + 8, 0, *(s32 *)((u8 *)arg1 + 0x22C), freeEntry + 0x274);
    return freeEntry;
}

/* jj_803DABBC */
typedef struct Disk { char pad[0x20]; u8 shift; char pad21[0x17]; u32 size; char pad3c[0x1f70]; u16 flags; } Disk;
typedef struct Inner { u32 flags; char pad04[0x30]; void *ptr; char pad38[0x22c]; u32 offset; Disk *disk; } Inner;
typedef struct A { u32 a, b, c; } A;
typedef struct B { u32 a, b, c, d; } B;
typedef struct Obj { u32 flags, pad; Inner *inner; A x; u32 pad18; B y; } Obj;

extern void fn_803E46AC(Obj *, u32);
extern int fn_803E4668(Obj *);
extern int fn_803E1458(void *, u32, u32, int *);
extern int fn_803E1494(void *, u32, u32, int *, u32 *);

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
int fn_803DABBC(Obj *obj, u32 len, u32 *out) {
    int spC;
    u32 count;
    int result;
    Disk *disk;
    B y;
    A x;
    *out = 0;
    if (!(obj->inner->flags & 1) || !(obj->inner->flags & 2)) return 0x26;
    disk = obj == 0 ? 0 : obj->inner->disk;
    y = obj->y;
    x = obj->x;
    obj->inner->ptr = &obj->x;
    spC = -1;
    if (disk->flags & 4) {
        if (disk->size + 0x10000 != 0xffff && disk->size == 0) return 6;
    }
    fn_803E46AC(obj, obj->inner->offset + len);
    if (obj->y.a + 0x10000 == 0xffff) { *out = 0; return 0x25; }
    result = fn_803E1458((char *)obj->inner + 4, obj->y.c, len, &spC);
    if (result) {
        obj->y = y;
        obj->x = x;
        return result;
    }
    count = 0;
    result = fn_803E1494((char *)obj->inner + 4, obj->y.c, len, &spC, &count);
    obj->y = y;
    obj->x = x;
    if (result) return result;
    if ((u32)(spC + 0x10000) == 0xffffU) {
        fn_803E4668(obj);
        return 0x1C;
    }
    count <<= disk->shift;
    *out = len < count ? len : count;
    return 0;
}

