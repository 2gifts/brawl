#include <types.h>

// Keep local calls out of line, as the original calls them (fn_803EAE34 calls PFVOL_GetVolumeFromDrvChar).
#pragma auto_inline off

// HYPOTHESIS: a per-context slot of the volume set: owner flag, context id, current volume.
typedef struct PF2_CUR_VOL {
    u32 stat;
    s32 context_id;
    void *p_vol;
} PF2_CUR_VOL;

// HYPOTHESIS: head of the PrFile2 volume set (lbl_805644C0): the per-context current volume
// slots and the critical section guarding them.
typedef struct PF2_VOL_SET_HEAD {
    PF2_CUR_VOL cur[4];
    s32 num_attached_drives;
    s32 num_mounted_volumes;
    u32 config;
    void *param;
    s32 last_error;
    s32 last_driver_error;
    void *codeset[6];
    u32 setting;
    u32 critical[4];
    u8 unk74[0xA0 - 0x74];
    u8 volumes[26][0x1FC8];
} PF2_VOL_SET_HEAD;

extern PF2_VOL_SET_HEAD lbl_805644C0;

extern char *PFVOL_GetVolumeFromDrvChar(s8);

/* jj_803E94E8 */
extern int PFDRV_mount(void);
extern int PFDRV_format(char *, s32);
extern int PFCACHE_InitCaches(char *);
extern int PFENT_GetRootDir(char *, char *);
extern int PFENT_MakeRootDir(char *);
extern int PFFAT_InitFATRegion(char *);
extern void fn_803EBBDC(s32 *);
#define lbl_805644C0 ((char*)&lbl_805644C0)

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
static inline int find_id(int id)
{
    unsigned int i;
    char *entry = lbl_805644C0 + 8;
    for (i = 1; i < 4; i++) {
        if ((*(unsigned int *)(entry + 0x80) &= 1) &&
            id == *(int *)(entry + 0x84)) return 1;
        entry += 8;
    }
    return 0;
}

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
int fn_803E94E8(char *arg0)
{
    s32 sp8;
    u32 cnt;
    char *q;
    s32 r, v;
    u16 h;
    s32 var_r3;

    *(s32 *)(arg0 + 0x1F80) = 0;
    *(s32 *)(arg0 + 0x1F84) = 0;
    r = PFDRV_mount();
    if (r != 0)
        return r;

    h = *(u16 *)arg0;
    if (((s32)h == 0) || (h & 0x1FF))
        return 0xF;

    v = (h >> 9) & 0x7F;
    if (v > (s32)*(u16 *)(arg0 + 0x1628) ||
        (v * 2) > (s32)*(u16 *)(arg0 + 0x162A))
        return 0x1E;

    r = PFCACHE_InitCaches(arg0);
    if (r != 0)
        return r;

    h = *(u16 *)(arg0 + 0x1F8C) | 8;
    *(u16 *)(arg0 + 0x1F8C) = h;
    if (!(h & 8)) {
        var_r3 = 9;
    } else {
        fn_803EBBDC(&sp8);
        *(s32 *)(arg0 + 0x1654) |= 1;
        if (find_id(sp8)) {
            *(s32 *)(arg0 + 0x189C) |= 1;
            *(s32 *)(arg0 + 0x18A0) = sp8;
        }

        q = arg0 + 0x165C;
        cnt = 0;
        do {
            r = PFENT_GetRootDir(arg0, q);
            if (r != 0) {
                var_r3 = r;
                goto done;
            }
            cnt++;
            q += 0x248;
        } while (cnt < 4);
        var_r3 = 0;
    }

done:
    if (var_r3 == 0 && (*(u16 *)(arg0 + 0x1F8C) & 0x40)) {
        var_r3 = PFDRV_format(arg0, *(s32 *)(arg0 + 0x1FC4));
        if (var_r3 == 0 && !(*(u16 *)(arg0 + 0x1F8C) & 0x80)) {
            var_r3 = PFFAT_InitFATRegion(arg0);
            if (var_r3 == 0)
                var_r3 = PFENT_MakeRootDir(arg0);
        }
    }

    if (var_r3 != 0)
        *(u16 *)(arg0 + 0x1F8C) &= ~8;
    return var_r3;
}
#undef lbl_805644C0


// TODO: clean up, give variables real names
/* jj_803E96F4 */
extern void PFFILE_FinalizeAllFiles(void *);
extern void PFDIR_FinalizeAllDirs(void *);
extern int PFCACHE_FlushAllCaches(void *);
extern void fn_803DA9AC(void *);
extern int PFDRV_unmount(void *, int);
extern void PFDRV_ClearMountRequested(void *);
extern void PFDRV_ClearUnmountRequested(void *);
#define lbl_805644C0 ((char*)&lbl_805644C0)

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
static inline int finish(char *self, int flags)
{
    int status = PFDRV_unmount(self, flags);
    if (status != 0)
        return status;
    if (*(u16 *)(self + 0x1F8C) & 8) {
        *(int *)(self + 0x1654) = 0;
        *(int *)(self + 0x189C) = 0;
        *(int *)(self + 0x1AE4) = 0;
        *(int *)(self + 0x1D2C) = 0;
    }
    *(u16 *)(self + 0x1F8C) &= ~8;
    return 0;
}
// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
int fn_803E96F4(char *self, int flags)
{
    int result = 0;
    int status;
    if (!(*(u16 *)(self + 0x1F8C) & 8))
        return 9;
    PFFILE_FinalizeAllFiles(self);
    PFDIR_FinalizeAllDirs(self);
    status = PFCACHE_FlushAllCaches(self);
    if (status != 0)
        result = status;
    if (status == 0 || (flags & 1)) {
        fn_803DA9AC(self);
        status = finish(self, flags);
        if (status != 0 && result == 0)
            result = status;
    }
    if (result == 0 || (flags & 1)) {
        PFDRV_ClearMountRequested(self);
        PFDRV_ClearUnmountRequested(self);
        --*(int *)(lbl_805644C0 + 0x34);
    }
    return result;
}
#undef lbl_805644C0

/* PFVOL_InitModule */
extern void fn_803EAEAC(void);
extern void fn_803EB068(void);
extern void fn_803EB2D0(void);
extern void fn_803EB304(void);
extern void fn_803EB380(void);
extern void PFCODE_CP932_isUnicodeMBchar(void);
extern void *VFipf_memset(void *, int, u32);
extern void fn_803EBA40(void *);
extern void fn_803EBB4C(void);

s32 PFVOL_InitModule(u32 config, void *param)
{
    void *p_vol;
    s32 i;
    if (config & 0x10000) {
        lbl_805644C0.config |= 0x10000;
    } else {
        lbl_805644C0.config &= ~0x10000;
    }
    lbl_805644C0.cur[0].p_vol = lbl_805644C0.volumes[0];
    lbl_805644C0.cur[1].p_vol = lbl_805644C0.volumes[0];
    lbl_805644C0.cur[2].p_vol = lbl_805644C0.volumes[0];
    lbl_805644C0.cur[3].p_vol = lbl_805644C0.volumes[0];
    lbl_805644C0.cur[0].stat |= 1;
    lbl_805644C0.num_attached_drives = 0;
    lbl_805644C0.num_mounted_volumes = 0;
    if (config & 0x10000) {
        lbl_805644C0.config |= 0x10000;
    } else {
        lbl_805644C0.config &= ~0x10000;
    }
    lbl_805644C0.param = param;
    lbl_805644C0.last_error = 0;
    lbl_805644C0.last_driver_error = 0;
    lbl_805644C0.setting = 1;
    lbl_805644C0.codeset[0] = (void *)fn_803EAEAC;
    lbl_805644C0.codeset[1] = (void *)fn_803EB068;
    lbl_805644C0.codeset[2] = (void *)fn_803EB2D0;
    lbl_805644C0.codeset[3] = (void *)fn_803EB304;
    lbl_805644C0.codeset[4] = (void *)fn_803EB380;
    lbl_805644C0.codeset[5] = (void *)PFCODE_CP932_isUnicodeMBchar;
    p_vol = lbl_805644C0.volumes[0];
    i = 0;
    do {
        VFipf_memset(p_vol, 0, 0x1FC8);
        i++;
        p_vol = (u8 *)p_vol + 0x1FC8;
    } while (i < 26);
    fn_803EBA40(lbl_805644C0.critical);
    fn_803EBB4C();
    return 0;
}

/* PFVOL_CheckForRead / PFVOL_CheckForWrite */
extern int PFDRV_IsInserted(void *);
extern int PFDRV_IsUnmountRequested(void *);
extern int PFDRV_IsMountRequested(void *);

// HYPOTHESIS: unmounts the volume when the driver asked for it.
static inline void pfvol_unmount_if_requested(char *p_vol)
{
    if (PFDRV_IsUnmountRequested(p_vol)) {
        if (!(*(u16 *)(p_vol + 0x1F8C) & 8)) {
            PFFILE_FinalizeAllFiles(p_vol);
            PFDIR_FinalizeAllDirs(p_vol);
            finish(p_vol, 1);
            PFDRV_ClearUnmountRequested(p_vol);
            lbl_805644C0.num_mounted_volumes--;
        }
    }
}

// HYPOTHESIS: mounts the volume the driver asked to mount.
static inline s32 pfvol_do_requested_mount(char *p_vol)
{
    s32 err;
    if (!(*(u16 *)(p_vol + 0x1F8C) & 8)) {
        err = fn_803E94E8(p_vol);
        if (err != 0)
            return err;
        *(u16 *)(p_vol + 0x1FAC) &= ~7;
        PFDRV_ClearUnmountRequested(p_vol);
        lbl_805644C0.num_mounted_volumes++;
    }
    PFDRV_ClearMountRequested(p_vol);
    return 0;
}

static inline s32 pfvol_check_media(char *p_vol)
{
    s32 err;
    if (PFDRV_IsInserted(p_vol)) {
        pfvol_unmount_if_requested(p_vol);
        if (PFDRV_IsMountRequested(p_vol)) {
            err = pfvol_do_requested_mount(p_vol);
            if (err != 0)
                return err;
        }
    } else {
        pfvol_unmount_if_requested(p_vol);
        if (PFDRV_IsMountRequested(p_vol))
            PFDRV_ClearMountRequested(p_vol);
    }
    return 0;
}

static inline s32 pfvol_check_for_read(char *p_vol)
{
    s32 err = pfvol_check_media(p_vol);
    if (err != 0)
        return err;
    return (*(u16 *)(p_vol + 0x1F8C) & 8) ? 0 : 9;
}

s32 PFVOL_CheckForRead(char *p_vol)
{
    return pfvol_check_for_read(p_vol);
}

s32 PFVOL_CheckForWrite(char *p_vol)
{
    u16 flags;
    s32 err = pfvol_check_media(p_vol);
    if (err != 0)
        return err;
    flags = *(u16 *)(p_vol + 0x1F8C);
    if (!(flags & 8))
        return 9;
    return (flags & 2) ? 11 : 0;
}

/* PFVOL_GetCurrentVolume / PFVOL_GetCurrentDir */
#undef lbl_805644C0
extern void PF_enterCritical(void *);
extern void PF_exitCritical(void *);

// HYPOTHESIS: a directory entry copied by value, 0x240 bytes.
typedef struct PF2_DIR_ENT_RAW {
    u32 raw[0x90];
} PF2_DIR_ENT_RAW;

// HYPOTHESIS: a per-context current directory slot of a volume.
typedef struct PF2_CUR_DIR {
    u32 stat;
    s32 context_id;
    PF2_DIR_ENT_RAW directory;
} PF2_CUR_DIR;

typedef struct PF2_VOL_CD {
    u8 unk0[0x1654];
    PF2_CUR_DIR current_dir[4];
    u8 unk1F74[0x1F8C - 0x1F74];
    u16 flags;
} PF2_VOL_CD;

s32 PFVOL_GetCurrentDir(PF2_VOL_CD *p_vol, PF2_DIR_ENT_RAW *p_current_dir)
{
    s32 context_id;
    u32 i;
    if (!(p_vol->flags & 8))
        return 9;
    PF_enterCritical(lbl_805644C0.critical);
    fn_803EBBDC(&context_id);
    for (i = 1; i < 4; i++) {
        if ((p_vol->current_dir[i].stat & 1) && context_id == p_vol->current_dir[i].context_id) {
            *p_current_dir = p_vol->current_dir[i].directory;
            break;
        }
    }
    if (i == 4) {
        if (find_id(context_id)) {
            for (i = 1; i < 4; i++) {
                if (!(p_vol->current_dir[i].stat & 1)) {
                    p_vol->current_dir[i].stat |= 1;
                    p_vol->current_dir[i].context_id = context_id;
                    *p_current_dir = p_vol->current_dir[i].directory;
                    break;
                }
            }
        } else {
            *p_current_dir = p_vol->current_dir[0].directory;
        }
    }
    PF_exitCritical(lbl_805644C0.critical);
    return 0;
}

void *PFVOL_GetCurrentVolume(void)
{
    void *p_vol;
    s32 context_id;
    u32 i;
    PF_enterCritical(lbl_805644C0.critical);
    p_vol = 0;
    fn_803EBBDC(&context_id);
    for (i = 1; i < 4; i++) {
        if ((lbl_805644C0.cur[i].stat & 1) && context_id == lbl_805644C0.cur[i].context_id) {
            p_vol = lbl_805644C0.cur[i].p_vol;
            break;
        }
    }
    if (i == 4) {
        if (find_id(context_id)) {
            for (i = 1; i < 4; i++) {
                if (!(lbl_805644C0.cur[i].stat & 1)) {
                    lbl_805644C0.cur[i].stat |= 1;
                    lbl_805644C0.cur[i].context_id = context_id;
                    p_vol = lbl_805644C0.cur[i].p_vol;
                    break;
                }
            }
        } else {
            p_vol = lbl_805644C0.cur[0].p_vol;
        }
    }
    PF_exitCritical(lbl_805644C0.critical);
    return p_vol;
}

/* PFVOL_GetVolumeFromDrvChar: PFVOL_GetVolumeFromDrvChar */
extern s32 VFipf_toupper(s32);

char *PFVOL_GetVolumeFromDrvChar(s8 drv_char)
{
    s16 index = VFipf_toupper(drv_char) - 'A';
    PF_enterCritical(lbl_805644C0.critical);
    if (index < 0 || index >= 26) {
        PF_exitCritical(lbl_805644C0.critical);
        return 0;
    }
    PF_exitCritical(lbl_805644C0.critical);
    return (char *)lbl_805644C0.volumes[index];
}

int fn_803EA188(void) {
    return ((int *)&lbl_805644C0)[0x10];
}



/* fn_803EA198: PFVOL_getdev */
extern s32 PFFAT_CountFreeClusters(char *, u32 *);

// HYPOTHESIS: device information returned by PFVOL_getdev.
typedef struct PF2_DEV_INF {
    u32 cls;
    u32 ecl;
    u32 bps;
    u32 spc;
} PF2_DEV_INF;

// Inlined copy of PFVOL_GetVolumeFromDrvChar, which this file otherwise keeps out of line.
static inline char *pfvol_get_volume_inl(s8 drv_char)
{
    s16 index = VFipf_toupper(drv_char) - 'A';
    PF_enterCritical(lbl_805644C0.critical);
    if (index < 0 || index >= 26) {
        PF_exitCritical(lbl_805644C0.critical);
        return 0;
    }
    PF_exitCritical(lbl_805644C0.critical);
    return (char *)lbl_805644C0.volumes[index];
}

s32 fn_803EA198(s8 drv_char, PF2_DEV_INF *dev_inf)
{
    char *p_vol;
    s32 err;

    p_vol = pfvol_get_volume_inl(drv_char);
    PF_enterCritical(p_vol + 0x1F90);
    err = pfvol_check_for_read(p_vol);
    if (err != 0) {
        PF_exitCritical(p_vol + 0x1F90);
        lbl_805644C0.last_error = err;
        *(s32 *)(p_vol + 0x1F80) = err;
        return err;
    }
    dev_inf->bps = *(u16 *)(p_vol + 0);
    dev_inf->spc = *(u8 *)(p_vol + 6);
    dev_inf->cls = *(u32 *)(p_vol + 0x34);
    err = PFFAT_CountFreeClusters(p_vol, &dev_inf->ecl);
    if (err != 0) {
        PF_exitCritical(p_vol + 0x1F90);
        lbl_805644C0.last_error = err;
        *(s32 *)(p_vol + 0x1F80) = err;
        return err;
    }
    PF_exitCritical(p_vol + 0x1F90);
    return 0;
}

/* fn_803EA488: PFVOL_attach */
extern s32 fn_803ED8BC(void *, void *);
extern s32 PFDRV_init(char *);
extern void PFCACHE_SetCache(char *, void *, void *, u16, u16);
extern void PFCACHE_SetFATBufferSize(char *, u32);
extern void PFCACHE_SetDataBufferSize(char *, u32);

// HYPOTHESIS: cache setting of a drive table.
typedef struct PF2_CACHE_SETTING {
    void *pages;
    void *buffers;
    u16 num_fat_pages;
    u16 num_data_pages;
    u32 num_fat_buf_size;
    u32 num_data_buf_size;
} PF2_CACHE_SETTING;

// HYPOTHESIS: drive table passed to PFVOL_attach.
typedef struct PF2_DRV_TBL {
    void *p_part;
    PF2_CACHE_SETTING *cache;
    s8 drive;
    u8 stat;
} PF2_DRV_TBL;

static inline s32 pfvol_p_attach(char *p_vol, PF2_DRV_TBL *p_drv, s16 vol_idx)
{
    s32 err;
    VFipf_memset(p_vol, 0, 0x1FC8);
    *(void **)(p_vol + 0x1FBC) = p_drv->p_part;
    *(s8 *)(p_vol + 0x1F8E) = vol_idx + 'A';
    fn_803EBA40(p_vol + 0x1F90);
    *(u32 *)(p_vol + 0x1F74) = 1;
    *(char **)(p_vol + 0x1F7C) = p_vol + 0x1F78;
    err = PFDRV_init(p_vol);
    if (err != 0)
        return err;
    PFCACHE_SetCache(p_vol, p_drv->cache->pages, p_drv->cache->buffers, p_drv->cache->num_fat_pages, p_drv->cache->num_data_pages);
    PFCACHE_SetFATBufferSize(p_vol, p_drv->cache->num_fat_buf_size);
    PFCACHE_SetDataBufferSize(p_vol, p_drv->cache->num_data_buf_size);
    return 0;
}

s32 fn_803EA488(PF2_DRV_TBL *p_drv, void *arg1, void *arg2)
{
    s32 vol_idx;
    char *p_vol;
    s32 err;

    if (p_drv->cache->num_fat_buf_size == 0)
        p_drv->cache->num_fat_buf_size = 1;
    if (p_drv->cache->num_data_buf_size == 0)
        p_drv->cache->num_data_buf_size = 1;
    p_drv->stat = 0;
    p_drv->drive = 0;
    PF_enterCritical(lbl_805644C0.critical);
    if (arg1 != 0 && fn_803ED8BC(arg1, arg2) != 0) {
        PF_exitCritical(lbl_805644C0.critical);
        lbl_805644C0.last_error = 0x11;
        return 0x11;
    }
    for (vol_idx = 0; vol_idx < 26; vol_idx++) {
        p_vol = (char *)lbl_805644C0.volumes[vol_idx];
        if (!(*(u16 *)(p_vol + 0x1F8C) & 1))
            break;
    }
    if (vol_idx < 0 || vol_idx >= 26 || lbl_805644C0.num_attached_drives < 0 || lbl_805644C0.num_attached_drives >= 26) {
        PF_exitCritical(lbl_805644C0.critical);
        lbl_805644C0.last_error = 4;
        return 4;
    }
    *(s32 *)(p_vol + 0x38) = -1;
    *(s32 *)(p_vol + 0x3C) = -1;
    err = pfvol_p_attach(p_vol, p_drv, vol_idx);
    if (err != 0) {
        PF_exitCritical(lbl_805644C0.critical);
        lbl_805644C0.last_error = err;
        return err;
    }
    *(u16 *)(p_vol + 0x1F8C) |= 1;
    p_drv->stat |= 1;
    *(s8 *)(p_vol + 0x1F8E) = vol_idx + 'A';
    p_drv->drive = vol_idx + 'A';
    lbl_805644C0.num_attached_drives++;
    if (PFDRV_IsInserted(p_vol)) {
        p_drv->stat |= 0x10;
        err = pfvol_do_requested_mount(p_vol);
        if (err != 0) {
            lbl_805644C0.last_error = err;
            *(s32 *)(p_vol + 0x1F80) = err;
            PF_exitCritical(lbl_805644C0.critical);
            return 0;
        }
        p_drv->stat |= 2;
    }
    PF_exitCritical(lbl_805644C0.critical);
    return 0;
}

/* fn_803EA788: PFVOL_mount */
s32 fn_803EA788(s8 drv_char)
{
    char *p_vol;
    s32 err;

    p_vol = pfvol_get_volume_inl(drv_char);
    PF_enterCritical(lbl_805644C0.critical);
    err = pfvol_check_media(p_vol);
    if (err != 0) {
        PF_exitCritical(lbl_805644C0.critical);
        lbl_805644C0.last_error = err;
        *(s32 *)(p_vol + 0x1F80) = err;
        return err;
    }
    if (!PFDRV_IsInserted(p_vol)) {
        PF_exitCritical(lbl_805644C0.critical);
        lbl_805644C0.last_error = 10;
        *(s32 *)(p_vol + 0x1F80) = 10;
        return 10;
    }
    if (*(u16 *)(p_vol + 0x1F8C) & 8) {
        PF_exitCritical(lbl_805644C0.critical);
        return 0;
    }
    err = pfvol_do_requested_mount(p_vol);
    if (err != 0) {
        PF_exitCritical(lbl_805644C0.critical);
        lbl_805644C0.last_error = err;
        *(s32 *)(p_vol + 0x1F80) = err;
        return err;
    }
    PF_exitCritical(lbl_805644C0.critical);
    return 0;
}

/* fn_803EAAE4: PFVOL_unmount */
s32 fn_803EAAE4(s8 drv_char, u32 mode)
{
    char *p_vol;
    s32 result;
    s32 err;

    result = 0;
    p_vol = pfvol_get_volume_inl(drv_char);
    if (!(*(u16 *)(p_vol + 0x1F8C) & 1)) {
        lbl_805644C0.last_error = 10;
        return 10;
    }
    PF_enterCritical(p_vol + 0x1F90);
    err = pfvol_check_media(p_vol);
    if (err != 0) {
        PF_exitCritical(p_vol + 0x1F90);
        lbl_805644C0.last_error = err;
        *(s32 *)(p_vol + 0x1F80) = err;
        return err;
    }
    if (!(*(u16 *)(p_vol + 0x1F8C) & 8)) {
        PF_exitCritical(p_vol + 0x1F90);
        return 0;
    }
    if (*(s32 *)(p_vol + 0x161C) != 0 || *(s32 *)(p_vol + 0x1620) != 0) {
        result = 1;
        lbl_805644C0.last_error = 0x13;
        *(s32 *)(p_vol + 0x1F80) = 0x13;
        if (!(mode & 1)) {
            PF_exitCritical(p_vol + 0x1F90);
            return 0x13;
        }
    }
    err = fn_803E96F4(p_vol, mode);
    if (err != 0 && result == 0) {
        result = 1;
        lbl_805644C0.last_error = err;
        *(s32 *)(p_vol + 0x1F80) = err;
        if (!(mode & 1))
            result = err;
    }
    PF_exitCritical(p_vol + 0x1F90);
    return result;
}


// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
s32 fn_803EAE34(s8 arg0, s32 *arg1) {
    char *p;
    u16 v;

    p = PFVOL_GetVolumeFromDrvChar(arg0);
    v = *(u16 *)(p + 0x1F8C);
    if (!(v & 8)) {
        ((int *)&lbl_805644C0)[0x10] = 9;
        *(s32 *)(p + 0x1F80) = 9;
        return 9;
    }
    if (v & 2) {
        *arg1 = 1;
    } else {
        *arg1 = 0;
    }
    return 0;
}
