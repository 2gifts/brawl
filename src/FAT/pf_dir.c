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
    PF_BPB bpb;
    u32 num_free_clusters;
    u32 last_free_cluster;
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
const s8* VFiPFSTR_GetStrPos(PF_STR* p_str, u32 target);
int PFPATH_SplitPath(PF_STR* path, PF_STR* dir_path, PF_STR* filename);
int fn_803E7E14(s8* short_name, PF_STR* p_filename);
s32 PFENT_AdjustSFN(PF2_DIR_ENT* p_ent, s8* p_short_name);
s32 PFPATH_AdjustExtShortName(s8* pName, u32 position);
void PFENT_StoreEntryNumericFieldsToBuf(u8* buf, const PF2_DIR_ENT* p_ent);
void PFENT_storeLFNEntryFieldsToBuf(u8* buf, PF2_DIR_ENT* p_ent, u8 ord, u8 sum, u32 is_last);
s32 PFENT_updateEntry(PF2_DIR_ENT* p_ent, u32 is_archive);
s32 PFPATH_transformInUnicode(u16* dst, const s8* src);
s32 PFPATH_transformFromUnicodeToNormal(s8* dst, const u16* src);
s8* VFipf_strcpy(s8* dst, const s8* src);
u16* VFipf_w_strcpy(u16* dst, const u16* src);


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








// HYPOTHESIS: a PrFile2 directory handle; same layout as PF_DIR.
struct PF2_DIR {
    u32 stat;
    PF_SDD* p_sdd;
};


// BYTES: union copy forces 8-byte floating-point moves matching the original FA library object.
typedef union PF2_FFD_COPY {
    PF_FFD ffd;
    double raw[7];
} PF2_FFD_COPY;

typedef struct PF2_ENT_ITER_COPY {
    u32 index;
    struct PF_VOLUME* p_vol;
    PF2_FFD_COPY ffd_u;
    u32 file_sector_index;
    u32 sector;
    u16 offset;
    u16 offset_mask;
    u8 buf[32];
    u8 log2_entries_per_sector;
} PF2_ENT_ITER_COPY;

static inline void PFDIR_StoreDotName(u8* p_buf) {
    int k;
    p_buf[0] = '.';
    for (k = 1; k < 11; k++) {
        p_buf[k] = ' ';
    }
}

static inline void PFDIR_StoreDotDotName(u8* p_buf) {
    int k;
    p_buf[0] = '.';
    p_buf[1] = '.';
    for (k = 2; k < 11; k++) {
        p_buf[k] = ' ';
    }
}



// TODO: clean up, give variables real names
/* jj_803DADEC */
typedef struct Fn803DADECCopy {
    u32 words[0x90];
} Fn803DADECCopy;


/* jj_803DABBC */
typedef struct Disk { char pad[0x20]; u8 shift; char pad21[0x17]; u32 size; char pad3c[0x1f70]; u16 flags; } Disk;
typedef struct Inner { u32 flags; char pad04[0x30]; void *ptr; char pad38[0x22c]; u32 offset; Disk *disk; } Inner;
typedef struct A { u32 a, b, c; } A;
typedef struct B { u32 a, b, c, d; } B;
typedef struct Obj { u32 flags, pad; Inner *inner; A x; u32 pad18; B y; } Obj;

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

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
int fn_803DABBC(Obj *obj, u32 len, u32 *out) {
    u32 spC;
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
    spC = (u32)-1;
    if (disk->flags & 4) {
        if (disk->size + 0x10000 != 0xffff && disk->size == 0) return 6;
    }
    PFFILE_Cursor_MoveToClusterEnd((PF2_FILE *)obj, obj->inner->offset + len);
    if (obj->y.a + 0x10000 == 0xffff) { *out = 0; return 0x25; }
    result = PFFAT_GetSectorAllocated((PF_FFD *)((char *)obj->inner + 4), obj->y.c, len, &spC);
    if (result) {
        obj->y = y;
        obj->x = x;
        return result;
    }
    count = 0;
    result = PFFAT_getContinuousSector((PF_FFD *)((char *)obj->inner + 4), obj->y.c, len, &spC, &count);
    obj->y = y;
    obj->x = x;
    if (result) return result;
    if ((u32)(spC + 0x10000) == 0xffffU) {
        PFFILE_Cursor_MoveToEnd((PF2_FILE *)obj);
        return 0x1C;
    }
    count <<= disk->shift;
    *out = len < count ? len : count;
    return 0;
}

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
    PFFAT_InitFFD((PF_FFD *)(freeEntry + 8), 0, *(PF_VOLUME **)((u8 *)arg1 + 0x22C), (u32 *)(freeEntry + 0x274));
    return freeEntry;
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

s32 PFDIR_p_mkdir(PF2_VOLUME* p_vol, PF_STR* p_path, u32 unk2, PF2_DTA* dta) {
    PF2_DTA_FULL* d = (PF2_DTA_FULL*)dta;
    PF_DIR_ENT parent_ent;
    PF_DIR_ENT new_ent;
    s8 local_str[512];
    PF2_ENT_ITER_COPY iter;
    PF2_FFD_COPY ffd_u;
    u8 buf[32];
    PF_STR dir_path;
    PF_STR filename;
    PF_FAT_HINT hint;
    u32 next_chain[2];
    u32 is_found;
    u32 is_hit;
    PF_CACHE_PAGE* p_page;
    u32 sector;
    u32 success_size;
    u32 pos;
    u32 sec_idx;
    u8 num_entry_LFNs;
    u32 namelength;
    u16 prev_offset;
    u32 cluster;
    u8 sum;
    u32 i;
    u32* p_next;
    u32 old_sector;
    s32 err;

    (void)unk2;
    num_entry_LFNs = 0;
    sector = 0;

    err = PFPATH_SplitPath(p_path, &dir_path, &filename);
    if (err != 0) {
        return err;
    }

    err = PFENT_ITER_GetEntryOfPath((PF2_ENT_ITER*)&iter, (PF2_DIR_ENT*)&parent_ent, p_vol, (PF2_STR*)&dir_path, 1);
    if (err != 0) {
        return err;
    }
    if (!(parent_ent.attr & 0x10)) {
        return 20;
    }

    namelength = PFSTR_StrNumChar(&filename, 1);
    if ((u16)namelength + parent_ent.path_len > 0x103) {
        return 2;
    }
    if ((u16)namelength > 0xFF) {
        return 1;
    }

    if (VFiPFSTR_GetCodeMode(&filename) == 2) {
        PFPATH_transformFromUnicodeToNormal(local_str, (const u16*)VFiPFSTR_GetStrPos(&filename, 1));
    }
    VFiPFSTR_SetLocalStr(&filename, local_str);

    if (d != NULL) {
        d->unk0 = 0;
        d->unk4 = 0;
        d->start_cluster = parent_ent.start_cluster;
        d->p_vol = (PF2_VOLUME*)parent_ent.p_vol;
        d->attr = 0x10;
        if (VFiPFSTR_GetCodeMode(&filename) == 1) {
            PFPATH_SetSearchPattern(d->pattern, 0, &filename);
            d->status |= 1;
        } else {
            PFPATH_SetSearchPattern(d->pattern, d->unk444, &filename);
            d->status |= 2;
        }
    }

    PFFAT_InitFFD(&ffd_u.ffd, &hint, (PF_VOLUME*)p_vol, &parent_ent.start_cluster);
    iter.ffd_u.raw[0] = ffd_u.raw[0];
    iter.ffd_u.raw[1] = ffd_u.raw[1];
    iter.ffd_u.raw[2] = ffd_u.raw[2];
    iter.ffd_u.raw[3] = ffd_u.raw[3];
    iter.ffd_u.raw[4] = ffd_u.raw[4];
    iter.ffd_u.raw[5] = ffd_u.raw[5];
    iter.ffd_u.raw[6] = ffd_u.raw[6];
    PFFAT_ResetFFD(&iter.ffd_u.ffd, &parent_ent.start_cluster);
    err = PFENT_ITER_IteratorInitialize((PF2_ENT_ITER*)&iter, 0);
    if (err != 0) {
        return err;
    }
    err = PFENT_ITER_FindEntry((PF2_ENT_ITER*)&iter, (PF2_DIR_ENT*)&new_ent, &filename, 0x10, 0, &is_found);
    if (err != 0) {
        return err;
    }
    if (is_found != 0) {
        return 8;
    }

    err = fn_803E7E14(new_ent.short_name, &filename);
    if (err != 0) {
        if (new_ent.short_name[0] == 0) {
            return 1;
        }
    }
    if (err != 0) {
        err = PFENT_AdjustSFN((PF2_DIR_ENT*)&parent_ent, new_ent.short_name);
        if (err != 0) {
            return err;
        }
        if (VFiPFSTR_GetCodeMode(&filename) == 1) {
            namelength = (u16)PFPATH_transformInUnicode(new_ent.long_name, VFiPFSTR_GetStrPos(&filename, 1));
        } else {
            VFipf_w_strcpy(new_ent.long_name, (const u16*)VFiPFSTR_GetStrPos(&filename, 1));
        }
    } else {
        new_ent.long_name[0] = 0;
    }

    new_ent.start_cluster = 0;
    new_ent.file_size = 0;
    new_ent.p_vol = (PF_VOLUME*)p_vol;
    new_ent.small_letter_flag = 0;
    new_ent.attr = 0x10;
    new_ent.create_time_ms = PFENT_getcurrentDateTimeForEnt((s16*)&new_ent.create_date, (s16*)&new_ent.create_time);
    new_ent.access_date = new_ent.create_date;
    new_ent.modify_time = new_ent.create_time;
    new_ent.modify_date = new_ent.create_date;

    prev_offset = new_ent.entry_offset;
    if (new_ent.long_name[0] != 0 && (new_ent.small_letter_flag & 0x18) == 0) {
        num_entry_LFNs = (u8)((u16)namelength / 13U + ((u16)namelength % 13U != 0));
        err = PFENT_allocateEntryPos((PF2_DIR_ENT*)&new_ent, num_entry_LFNs + 1, &ffd_u.ffd, next_chain, (PF2_STR*)&filename, &pos);
        if (err != 0) {
            return err;
        }
        if ((lbl_805644C0.flags & 2) == 2) {
            PFPATH_AdjustExtShortName(new_ent.short_name, pos);
        }
    } else {
        err = PFENT_allocateEntryPos((PF2_DIR_ENT*)&new_ent, 1, &ffd_u.ffd, next_chain, (PF2_STR*)&filename, &pos);
        if (err != 0) {
            return err;
        }
    }

    PFFAT_ResetFFD(&ffd_u.ffd, &new_ent.start_cluster);
    err = PFFAT_GetSectorSpecified(&ffd_u.ffd, 0, 1, &sector);
    if (err != 0) {
        return err;
    }
    if (sector == 0xFFFFFFFF) {
        return 6;
    }

    cluster = ffd_u.ffd.p_hint->cluster;
    if (p_vol->bpb.fat_type == FAT_32 &&
        *iter.ffd_u.ffd.p_start_cluster == p_vol->bpb.root_dir_cluster &&
        prev_offset == 0 &&
        cluster == p_vol->bpb.root_dir_cluster) {
        iter.ffd_u.raw[0] = ffd_u.raw[0];
        iter.ffd_u.raw[1] = ffd_u.raw[1];
        iter.ffd_u.raw[2] = ffd_u.raw[2];
        iter.ffd_u.raw[3] = ffd_u.raw[3];
        iter.ffd_u.raw[4] = ffd_u.raw[4];
        iter.ffd_u.raw[5] = ffd_u.raw[5];
        iter.ffd_u.raw[6] = ffd_u.raw[6];
        err = PFENT_ITER_IteratorInitialize((PF2_ENT_ITER*)&iter, num_entry_LFNs);
        if (err != 0) {
            return err;
        }
        if (iter.buf[0] == 0) {
            PFFAT_ResetFFD(&ffd_u.ffd, &new_ent.start_cluster);
            *ffd_u.ffd.p_start_cluster = 0;
            ffd_u.ffd.p_hint->cluster = 0;
            cluster = p_vol->bpb.root_dir_cluster + 1;
            err = PFFAT_GetSectorSpecified(&ffd_u.ffd, 0, 1, &sector);
            if (err != 0) {
                return err;
            }
        }
    }

    err = PFCACHE_AllocateDataPage((PF_VOLUME*)p_vol, 0xFFFFFFFF, &p_page, &is_hit);
    if (err != 0) {
        return err;
    }
    VFipf_memset(p_page->p_buf, 0, p_vol->bpb.bytes_per_sector);

    for (sec_idx = p_vol->bpb.sectors_per_cluster; sec_idx != 0; sec_idx--) {
        if (sec_idx == 1) {
            PFDIR_StoreDotName(p_page->p_buf);
            PFENT_StoreEntryNumericFieldsToBuf(p_page->p_buf, (PF2_DIR_ENT*)&new_ent);

            PFDIR_StoreDotDotName(p_page->p_buf + 32);
            if (parent_ent.entry_sector == 0xFFFFFFFF) {
                new_ent.start_cluster = 0;
            } else {
                new_ent.start_cluster = parent_ent.start_cluster;
            }
            PFENT_StoreEntryNumericFieldsToBuf(p_page->p_buf + 32, (PF2_DIR_ENT*)&new_ent);
        }
        err = PFSEC_WriteData((PF_VOLUME*)p_vol, p_page->p_buf, sec_idx + sector - 1, 0, p_vol->bpb.bytes_per_sector, &success_size, 0);
        if (err != 0) {
            break;
        }
        if (success_size != p_vol->bpb.bytes_per_sector) {
            err = 17;
            break;
        }
    }
    PFCACHE_FreeDataPage((PF_VOLUME*)p_vol, p_page);
    if (err != 0) {
        return err;
    }

    new_ent.num_entry_LFNs = num_entry_LFNs;
    old_sector = new_ent.entry_sector;
    sum = PFENT_CalcCheckSum((PF2_DIR_ENT*)&new_ent);
    if ((parent_ent.small_letter_flag & 0x18) == 0) {
        p_next = next_chain;
        for (i = num_entry_LFNs; i >= 1; i--) {
            PFENT_storeLFNEntryFieldsToBuf(buf, (PF2_DIR_ENT*)&new_ent, i, sum, i == num_entry_LFNs);
            err = PFSEC_WriteData((PF_VOLUME*)p_vol, buf, old_sector, new_ent.entry_offset, 32, &success_size, 0);
            if (err != 0) {
                return err;
            }
            if (success_size != 32) {
                return 17;
            }
            new_ent.entry_offset += 32;
            if (new_ent.entry_offset >= p_vol->bpb.bytes_per_sector) {
                new_ent.entry_offset = 0;
                old_sector = *p_next++;
            }
        }
        new_ent.entry_sector = old_sector;
    }
    new_ent.start_cluster = cluster;
    err = PFENT_updateEntry((PF2_DIR_ENT*)&new_ent, 0);
    if (err != 0) {
        return err;
    }

    if (d != NULL) {
        d->index = pos + 1;
        VFipf_strcpy(d->short_name, new_ent.short_name);
        if ((d->status & 2) == 2) {
            PFPATH_transformInUnicode(d->w_short_name, d->short_name);
        }
        if (new_ent.long_name[0] != 0) {
            if ((lbl_805644C0.flags & 2) == 2) {
                lbl_805644C0.flags = (lbl_805644C0.flags & ~3) | 1;
                PFPATH_transformFromUnicodeToNormal(d->long_name, new_ent.long_name);
                lbl_805644C0.flags = (lbl_805644C0.flags & ~3) | 2;
            } else {
                PFPATH_transformFromUnicodeToNormal(d->long_name, new_ent.long_name);
            }
            if ((d->status & 2) == 2) {
                VFipf_w_strcpy(d->w_long_name, new_ent.long_name);
            }
            d->check_sum = sum;
            d->ordinal = 1;
        } else {
            d->long_name[0] = 0;
            if ((d->status & 2) == 2) {
                d->w_long_name[0] = 0;
            }
            d->ordinal = 0;
            d->check_sum = 0;
        }
        d->file_size = new_ent.file_size;
        d->modify_time = new_ent.modify_time;
        d->modify_date = new_ent.modify_date;
        d->entry_attr = new_ent.attr;
        d->num_entry_LFNs = new_ent.num_entry_LFNs;
    }

    return 0;
}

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
