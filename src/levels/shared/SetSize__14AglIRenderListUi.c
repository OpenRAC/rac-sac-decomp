/* SetSize__14AglIRenderListUi -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Allocates room for the given number of entries and empties the list.
 */

typedef struct AglRenderListEntry {
    unsigned int sortKey;                   /* 0x00 */
    struct AglSubMeshRenderParams *params;  /* 0x04 */
} AglRenderListEntry;

typedef struct RenderListCallback {
    void (*func)(void *arg);
    void *arg;
    int target;
} RenderListCallback;

typedef struct AglIRenderList {
    AglRenderListEntry *first;              /* 0x00 */
    AglRenderListEntry *end;                /* 0x04 */
    unsigned char flags;                    /* 0x08, bit 0: disabled */
    int field_0C;                           /* 0x0C */
    RenderListCallback preRender;           /* 0x10 */
    RenderListCallback postRender;          /* 0x1C */
    unsigned int capacity;                  /* 0x28 */
    unsigned int peakCount;                 /* 0x2C */
    unsigned int byteSize;                  /* 0x30 */
} AglIRenderList;

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);

void SetSize__14AglIRenderListUi(AglIRenderList *self, unsigned int count)
{
    self->capacity = count;
    self->byteSize = count * sizeof(AglRenderListEntry);
    self->end = self->first = _Alloc__6ApeMemUi10ApeMemPooli(self->byteSize, 0, 16);
}
