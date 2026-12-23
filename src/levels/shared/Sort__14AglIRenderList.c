/* Sort__14AglIRenderList -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Records the highest number of entries seen so far and sorts the entries.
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

typedef int (*Compare)(const void *a, const void *b);

extern void qsort(void *base, unsigned int count, unsigned int width, Compare comparator);
extern int D_FE_00079A40(const void *a, const void *b);

static __inline__ unsigned int Max(unsigned int a, unsigned int b)
{
    return a < b ? b : a;
}

void Sort__14AglIRenderList(AglIRenderList *self)
{
    unsigned int count = self->end - self->first;

    self->peakCount = Max(count, self->peakCount);
    if (count != 0) qsort(self->first, count, sizeof(AglRenderListEntry), D_FE_00079A40);
}
