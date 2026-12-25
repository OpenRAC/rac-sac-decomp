/* Sort__16AglRenderListMgr -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sorts every registered render list.
 */

typedef struct AglRenderList AglRenderList;

typedef struct AglRenderListVtbl {
    char pad_00[0x20];
    short sortDelta;                        /* 0x20 */
    short sortIndex;
    void (*sort)(void *self);               /* 0x24 */
} AglRenderListVtbl;

struct AglRenderList {
    char pad_00[0x34];
    AglRenderListVtbl *vtbl;                /* 0x34 */
};

typedef struct RenderListArray {
    unsigned int count;                     /* 0x00 */
    AglRenderList *items[1];                /* 0x04 */
} RenderListArray;

extern RenderListArray _16AglRenderListMgr$s_renderLists;

static __inline__ unsigned int Count(const RenderListArray *self)
{
    return self->count;
}

static __inline__ void SortAll(RenderListArray *lists)
{
    unsigned int i;

    for (i = 0; i < Count(lists); i++) {
        AglRenderList *list = lists->items[i];

        list->vtbl->sort((char *)list + list->vtbl->sortDelta);
    }
}

void Sort__16AglRenderListMgr(void)
{
    SortAll(&_16AglRenderListMgr$s_renderLists);
}
