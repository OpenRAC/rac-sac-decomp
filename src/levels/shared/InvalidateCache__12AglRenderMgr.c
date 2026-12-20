/* InvalidateCache__12AglRenderMgr -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Calls the cached entry's invalidate hook, then clears the 12-byte cache
 * record.
 */

struct RenderCacheType {
    char pad_00[0x20];
    short offset;                       /* 0x20 */
    void (*invalidate)(void *self, int arg);  /* 0x24 */
};

struct RenderCacheEntry {
    char pad_00[8];
    struct RenderCacheType *type;       /* 0x08 */
};

struct RenderCache {
    int pad_00;                         /* 0x00 */
    struct RenderCacheEntry *entry;     /* 0x04 */
    int pad_08;                         /* 0x08 */
};

extern struct RenderCache D_FE_002264F0;
extern void *memset(void *dst, int value, unsigned int count);

void InvalidateCache__12AglRenderMgr(void)
{
    struct RenderCacheEntry *entry = D_FE_002264F0.entry;

    if (entry) {
        struct RenderCacheType *type = entry->type;

        type->invalidate((char *)entry + type->offset, 0);
    }
    memset(&D_FE_002264F0, 0, 12);
}
