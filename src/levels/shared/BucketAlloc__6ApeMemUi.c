/* BucketAlloc__6ApeMemUi -- 424 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Allocates from the first of nine size buckets that fits the request; the
 * free list behind a bucket is created on its first use, and larger requests
 * go to the general allocator. The length returned by the formatting call that
 * names the list is not used.
 */

typedef struct ApeLList {
    void *head;                     /* 0x00 */
    void *tail;                     /* 0x04 */
    int count;                      /* 0x08 */
} ApeLList;

typedef struct ApeFreeListVtable {
    char pad_00[0x18];
    short allocAdjust;              /* 0x18 */
    short allocIndex;               /* 0x1A */
    void *(*alloc)(void *self);     /* 0x1C */
} ApeFreeListVtable;

typedef struct ApeFreeList {
    ApeLList lists[3];              /* 0x00 */
    void *field24;                  /* 0x24 */
    char pad_28[0xC];
    const char *name;               /* 0x34 */
    const ApeFreeListVtable *vtable; /* 0x38 */
} ApeFreeList;

typedef struct MemBucket {
    unsigned int size;              /* 0x00 */
    unsigned int count;             /* 0x04 */
    ApeFreeList *list;              /* 0x08 */
    int wasted;                     /* 0x0C */
    char name[0x40];                /* 0x10 */
} MemBucket;

/* The bytes lost to rounding up, over all buckets. */
typedef struct MemWaste {
    int bytes;                      /* 0x00 */
} MemWaste;

typedef struct AglGlobals {
    char pad_00[0x94];
    short bucketCount[9];           /* 0x94 */
} AglGlobals;

struct ApeAllocator;

extern AglGlobals gaglGlobals;
extern MemBucket D_FE_00109DA8[9];
extern MemWaste D_FE_0010A078;
extern const ApeFreeListVtable _vt$11ApeFreeList;
extern const char D_FE_0012E6E0[];
extern const char D_FE_0012FEB8[];
extern const char D_FE_0012FEC0[];

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void Reset__8ApeLList(ApeLList *self);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(ApeFreeList *self, unsigned int elementSize, unsigned int count, struct ApeAllocator *allocator, int clear);
extern int Sprintf__9ApeStringPcPCce(char *out, const char *format, ...);

static __inline__ void *Alloc(ApeFreeList *self)
{
    return self->vtable->alloc((char *)self + self->vtable->allocAdjust);
}

void *BucketAlloc__6ApeMemUi(unsigned int size)
{
    MemBucket *bucket = D_FE_00109DA8;
    unsigned int i;

    for (i = 0; i < 9; bucket++, i++) {
        if (bucket->size >= size) {
            int waste;

            if (bucket->list == 0) {
                unsigned int count;
                unsigned int elementSize;
                ApeFreeList *list;

                if (gaglGlobals.bucketCount[i] != 0) {
                    count = gaglGlobals.bucketCount[i] > 0 ? gaglGlobals.bucketCount[i] : 0;
                } else {
                    count = bucket->count;
                }
                list = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(*list), 0, 16);
                elementSize = bucket->size;
                list->vtable = &_vt$11ApeFreeList;
                Reset__8ApeLList(&list->lists[0]);
                Reset__8ApeLList(&list->lists[1]);
                Reset__8ApeLList(&list->lists[2]);
                list->name = D_FE_0012E6E0;
                list->field24 = 0;
                Create__11ApeFreeListUiUiP12ApeAllocatorb(list, elementSize, count, 0, 1);
                bucket->list = list;
                Sprintf__9ApeStringPcPCce(bucket->name, D_FE_0012FEB8, D_FE_0012FEC0, bucket->size);
                bucket->list->name = bucket->name;
            }
            waste = bucket->size - size;
            bucket->wasted += waste;
            D_FE_0010A078.bytes += waste;
            return Alloc(bucket->list);
        }
    }
    return _Alloc__6ApeMemUi10ApeMemPooli(size, 0, 16);
}
