#include <types.h>

// TODO: clean up, give variables real names
/* jj_803E8DC0 */
typedef struct {
    u16 limit;
    u8 pad0[6];
    u32 count;
    u8 pad1[0x20 - 0x0c];
    u8 log2_bytes_per_sector;    // HYPOTHESIS: 0x20
    u8 pad2[0x1640 - 0x21];
    u32 data_buff_size;          // HYPOTHESIS: 0x1640
    u8 pad3[0x1f8c - 0x1644];
    u16 flags;
} Obj;

// HYPOTHESIS: cache page view (same layout as the VF PF_CACHE_PAGE)
typedef struct {
    u8 pad0[8];
    u8 *p_buf;
    u8 pad1[0x14 - 0x0c];
    u32 size;
    u32 sector;
} Page;

typedef struct {
    u8 pad0[8];
    u32 base;
} Sp;

extern s32 PFDRV_IsInserted(void *a);
extern s32 PFCACHE_ReadFATPage(void *a, u32 b, void **c);
extern void VFipf_memcpy(void *a, void *b, s32 c);
extern s32 PFCACHE_WriteFATPage(void *a, void *b);
extern s32 PFCACHE_ReadDataPage(void *a, u32 b, Page **c, u32 d);
extern s32 PFCACHE_ReadDataNumSector(void *a, u8 *b, u32 c, u32 d, u32 *e);
extern Page *PFCACHE_SearchDataCache(void *a, u32 b);
extern s32 PFCACHE_ReadDataPageAndFlushIfNeeded(void *a, u32 b, Page **c, u32 d);
extern s32 PFCACHE_WriteDataPage(void *a, Page *b, u32 c);
extern s32 PFCACHE_WriteDataNumSectorAndFreeIfNeeded(void *a, const u8 *b, u32 c, u32 d, u32 *e);

s32 PFSEC_ReadFAT(Obj *self, void *buf, u32 idx, u32 offset, s32 len) {
    void *sp8;
    s32 r;

    if (!(self->flags & 1) || PFDRV_IsInserted(self) == 0) {
        return 9;
    }
    if (idx >= self->count || offset >= self->limit || (s32)(offset + len) > (s32)self->limit) {
        return 10;
    }
    r = PFCACHE_ReadFATPage(self, idx, &sp8);
    if (r != 0) {
        return r;
    }
    VFipf_memcpy(buf, (void*)(((Sp *)sp8)->base + offset), len);
    return 0;
}

s32 PFSEC_ReadData(Obj *p_vol, u8 *p_buf, u32 sector, u32 offset, u32 size, u32 *p_success_size, u32 set_sig) {
    Page *p_page;
    u32 num_success;
    u32 num_sector;
    u32 adjust_sector;
    u32 rest_sector;
    s32 err;
    u32 cache_remaining_sectors;

    *p_success_size = 0;
    if (!(p_vol->flags & 1) || PFDRV_IsInserted(p_vol) == 0) {
        return 9;
    }
    if ((sector >= p_vol->count || offset >= p_vol->limit || offset + size > p_vol->limit) && offset != 0) {
        return 10;
    }
    if (offset != 0 || size < p_vol->limit) {
        err = PFCACHE_ReadDataPage(p_vol, sector, &p_page, set_sig);
        if (err) {
            return err;
        }
        VFipf_memcpy(p_buf, &p_page->p_buf[offset], size);
        *p_success_size = size;
    } else if (offset == 0 && (size & (p_vol->limit - 1)) == 0) {
        err = PFCACHE_ReadDataNumSector(p_vol, p_buf, sector, size >> p_vol->log2_bytes_per_sector, &num_success);
        if (err) {
            return err;
        }
        *p_success_size += num_success << p_vol->log2_bytes_per_sector;
        if (num_success != (size >> p_vol->log2_bytes_per_sector)) {
            return 17;
        }
    } else {
        if (offset == 0) {
            p_page = PFCACHE_SearchDataCache(p_vol, sector);
            if (p_page) {
                cache_remaining_sectors = p_page->sector + p_page->size - sector;
                num_sector = size >> p_vol->log2_bytes_per_sector;
                if (cache_remaining_sectors <= num_sector) {
                    VFipf_memcpy(p_buf, p_page->p_buf, cache_remaining_sectors << p_vol->log2_bytes_per_sector);
                    *p_success_size += cache_remaining_sectors << p_vol->log2_bytes_per_sector;
                    sector += cache_remaining_sectors;
                    size -= cache_remaining_sectors << p_vol->log2_bytes_per_sector;
                } else {
                    if (cache_remaining_sectors > num_sector) {
                        VFipf_memcpy(p_buf, p_page->p_buf, size);
                        *p_success_size += size;
                        size = 0;
                    }
                }
            }
            if (size != 0) {
                num_sector = size >> p_vol->log2_bytes_per_sector;
                rest_sector = (sector + num_sector) % p_vol->data_buff_size;
                if (num_sector > rest_sector) {
                    adjust_sector = num_sector - rest_sector;
                    err = PFCACHE_ReadDataNumSector(p_vol, p_buf + *p_success_size, sector, adjust_sector, &num_success);
                    if (err) {
                        return err;
                    }
                    *p_success_size += num_success << p_vol->log2_bytes_per_sector;
                    if (num_success != adjust_sector) {
                        return 17;
                    }
                    sector += adjust_sector;
                    num_sector -= adjust_sector;
                }
                if (num_sector != 0) {
                    err = PFCACHE_ReadDataPage(p_vol, sector, &p_page, set_sig);
                    if (err) {
                        return err;
                    }
                    VFipf_memcpy(p_buf + *p_success_size, p_page->p_buf, num_sector << p_vol->log2_bytes_per_sector);
                    *p_success_size += num_sector << p_vol->log2_bytes_per_sector;
                }
            }
            goto end;
        }
        return 10;
    }
end:
    return 0;
}

s32 PFSEC_WriteFAT(Obj *self, void *buf, u32 idx, u32 offset, s32 len) {
    void *sp8;
    s32 r;

    if (!(self->flags & 1) || PFDRV_IsInserted(self) == 0 || (self->flags & 2)) {
        return 9;
    }
    if (idx >= self->count || offset >= self->limit || (s32)(offset + len) > (s32)self->limit) {
        return 10;
    }
    r = PFCACHE_ReadFATPage(self, idx, &sp8);
    if (r != 0) {
        return r;
    }
    VFipf_memcpy((void*)(((Sp *)sp8)->base + offset), buf, len);
    r = PFCACHE_WriteFATPage(self, sp8);
    if (r != 0) {
        return r;
    }
    return 0;
}

s32 PFSEC_WriteData(Obj *p_vol, const u8 *p_buf, u32 sector, u32 offset, u32 size, u32 *p_success_size, u32 set_sig) {
    s32 err;
    Page *p_page;
    u32 num_success;

    *p_success_size = 0;
    if (!(p_vol->flags & 1) || PFDRV_IsInserted(p_vol) == 0 || (p_vol->flags & 2)) {
        return 9;
    }
    if ((sector >= p_vol->count || offset >= p_vol->limit || offset + size > p_vol->limit) && offset != 0) {
        return 10;
    }
    if (offset != 0 || size < p_vol->limit) {
        err = PFCACHE_ReadDataPageAndFlushIfNeeded(p_vol, sector, &p_page, set_sig);
        if (err) {
            return err;
        }
        VFipf_memcpy(&p_page->p_buf[offset], (void *)p_buf, size);
        err = PFCACHE_WriteDataPage(p_vol, p_page, set_sig);
        if (err) {
            return err;
        }
        *p_success_size = size;
    } else if (offset == 0 && (size & (p_vol->limit - 1)) == 0) {
        err = PFCACHE_WriteDataNumSectorAndFreeIfNeeded(p_vol, p_buf, sector, size >> p_vol->log2_bytes_per_sector, &num_success);
        if (err) {
            return err;
        }
        *p_success_size = num_success << p_vol->log2_bytes_per_sector;
        if (num_success != (size >> p_vol->log2_bytes_per_sector)) {
            return 17;
        }
    } else {
        if (offset == 0) {
            u32 num_sector = size >> p_vol->log2_bytes_per_sector;
            u32 rest_sector = (sector + num_sector) % p_vol->data_buff_size;

            if (num_sector > rest_sector) {
                u32 adjust_sector = num_sector - rest_sector;
                err = PFCACHE_WriteDataNumSectorAndFreeIfNeeded(p_vol, p_buf, sector, adjust_sector, &num_success);
                if (err) {
                    return err;
                }
                *p_success_size = num_success << p_vol->log2_bytes_per_sector;
                if (num_success != adjust_sector) {
                    return 17;
                }
                sector += adjust_sector;
                num_sector -= adjust_sector;
            }
            if (num_sector != 0) {
                err = PFCACHE_ReadDataPageAndFlushIfNeeded(p_vol, sector, &p_page, set_sig);
                if (err) {
                    return err;
                }
                VFipf_memcpy(p_page->p_buf, (void *)(p_buf + *p_success_size), num_sector << p_vol->log2_bytes_per_sector);
                err = PFCACHE_WriteDataPage(p_vol, p_page, set_sig);
                if (err) {
                    return err;
                }
                *p_success_size += num_sector << p_vol->log2_bytes_per_sector;
            }
            goto end;
        }
        return 10;
    }
end:
    return 0;
}
