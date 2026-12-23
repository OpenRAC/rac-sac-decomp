/* Reset__16AglRenderListMgr -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets every registered render list through its virtual table.
 */
typedef void (*AglRenderListHook)(void *self);

typedef struct AglRenderListHookInfo {
    char pad_00[0x08];
    short offset;                  /* 0x08 */
    char pad_0A[2];
    AglRenderListHook reset;       /* 0x0C */
} AglRenderListHookInfo;

typedef struct AglRenderListEntry {
    char pad_00[0x34];
    AglRenderListHookInfo *info;   /* 0x34 */
} AglRenderListEntry;

/* count at offset 0, then the entry pointers. */
typedef struct AglRenderListTable {
    unsigned int count;            /* 0x00 */
    AglRenderListEntry *entries[1];/* 0x04 */
} AglRenderListTable;

extern AglRenderListTable _16AglRenderListMgr$s_renderLists;

static __inline__ void ResetAll(AglRenderListTable *self)
{
    unsigned int i;

    for (i = 0; i < self->count; i++) {
        AglRenderListEntry *entry = self->entries[i];

        entry->info->reset((char *)entry + entry->info->offset);
    }
}

void Reset__16AglRenderListMgr(void)
{
    ResetAll(&_16AglRenderListMgr$s_renderLists);
}
