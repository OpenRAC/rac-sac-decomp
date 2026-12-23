/* __8ApeWorldUi -- 284 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructs a world: empties its object array, sets the option bits and takes
 * a resource slot. The first world that uses visibility creates the shared PVS.
 */

typedef struct ApeAllocator ApeAllocator;
typedef struct ApePVS ApePVS;

typedef struct ApeArray {
    void **items;                           /* 0x00 */
    unsigned short count;                   /* 0x04 */
    unsigned short capacity;                /* 0x06 */
    unsigned int flags;                     /* 0x08 */
    unsigned short elementSize;             /* 0x0C */
    ApeAllocator *allocator;                /* 0x10 */
} ApeArray;

typedef struct ApeCookedBuffers {
    char pad_00[0x30];
} ApeCookedBuffers;

typedef struct ApeWorld {
    char name[0x40];                        /* 0x00 */
    ApeArray objects;                       /* 0x40 */
    unsigned char slot;                     /* 0x54 */
    int unk_58;                             /* 0x58 */
    unsigned char isLoading : 1;             /* 0x5C */
    unsigned char usesPVS : 1;
    unsigned char unk_5C_2 : 1;
    unsigned char unk_5C_3 : 5;
    unsigned int renderMask : 8;            /* 0x5D */
    unsigned int unk_5E : 16;
    ApeCookedBuffers cookedBuffers;         /* 0x60 */
} ApeWorld;

typedef struct ApeWorldGlobals {
    char pad_00[0x20];
    unsigned char worldCount;               /* 0x20 */
    ApePVS *pvs;                            /* 0x24 */
} ApeWorldGlobals;

extern ApeWorldGlobals _8ApeWorld$s_Globals;
extern void Create__12ApeArrayBaseUiP12ApeAllocatorb(ApeArray *self, unsigned int capacity, ApeAllocator *allocator, int clear);
extern ApeCookedBuffers *__16ApeCookedBuffers(ApeCookedBuffers *self);
extern int AllocResourceID__8ApeWorld(ApeWorld *self);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern ApePVS *__6ApePVS(ApePVS *self);

static __inline__ void InitArray(ApeArray *array)
{
    array->items = 0;
    array->elementSize = 4;
    array->count = 0;
    array->capacity = 0;
    array->flags = 0;
    array->allocator = 0;
}

ApeWorld *__8ApeWorldUi(ApeWorld *self, unsigned int options)
{
    InitArray(&self->objects);
    Create__12ApeArrayBaseUiP12ApeAllocatorb(&self->objects, 0x4000, 0, 0);
    self->isLoading = 0;
    self->renderMask = 0xFF;
    __16ApeCookedBuffers(&self->cookedBuffers);
    self->slot = AllocResourceID__8ApeWorld(self);
    self->usesPVS = options & 1;
    self->unk_5C_2 = !((options >> 1) & 1);
    if (self->usesPVS) {
        if (_8ApeWorld$s_Globals.pvs == 0) {
            _8ApeWorld$s_Globals.pvs = __6ApePVS(_Alloc__6ApeMemUi10ApeMemPooli(0xC20, 0, 16));
        }
    }
    _8ApeWorld$s_Globals.worldCount++;
    self->unk_58 = 0;
    return self;
}
