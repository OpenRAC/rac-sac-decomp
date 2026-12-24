/* Initialize__16AglRenderListMgr -- 1004 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the nine render lists with the manager, allocates the entry
 * array of each from the configured capacity and installs the main stencil
 * shadow object.
 * The retail code also stores 1 and 2 in a local pair of shorts and never reads
 * them; the stores are kept.
 */

typedef struct AglRenderList {
    void *cursor;               /* 0x00 */
    void *entries;              /* 0x04 */
    char pad_08[0x28 - 0x08];
    int capacity;               /* 0x28 */
    char pad_2C[0x30 - 0x2C];
    unsigned int byteSize;      /* 0x30 */
} AglRenderList;

typedef struct AglRenderLists {
    int count;                  /* 0x00 */
    AglRenderList *lists[9];    /* 0x04 */
} AglRenderLists;

typedef struct AglGlobals {
    char pad_00[0xA6];
    short maxOpaque;            /* 0xA6 */
    short maxPanorama;          /* 0xA8 */
    short maxPreshadow;         /* 0xAA */
    short maxTranslucent1;      /* 0xAC */
    short maxTranslucent2;      /* 0xAE */
    short maxEffects1;          /* 0xB0 */
    short maxPostShadow;        /* 0xB2 */
    short maxUi;                /* 0xB4 */
    short maxPostPrim;          /* 0xB6 */
} AglGlobals;

typedef struct ShortPair {
    short unk_00;               /* 0x00 */
    short unk_02;               /* 0x02 */
} ShortPair;

extern AglRenderLists _16AglRenderListMgr$s_renderLists;
extern AglGlobals gaglGlobals;
extern AglRenderList s_opaque;
extern AglRenderList s_panorama;
extern AglRenderList s_preshadow;
extern AglRenderList s_translucent1;
extern AglRenderList s_translucent2;
extern AglRenderList s_effects1;
extern AglRenderList s_postShadow;
extern AglRenderList s_ui;
extern AglRenderList s_postPrim;
extern char _23AglStencilShadowMgrBase$s_mainStencilShadowObj[];
extern void *s_stencilShadows;
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);

static __inline__ void AglRenderList_Create(AglRenderList *self, int capacity)
{
    int size;

    if (capacity != 0) {
        size = 0;
        if (capacity > 0) {
            size = capacity;
        }
    } else {
        size = 0x800;
    }
    self->capacity = size;
    self->byteSize = size * 8;
    self->cursor = _Alloc__6ApeMemUi10ApeMemPooli(self->byteSize, 0, 0x10);
    self->entries = self->cursor;
}

static __inline__ void AddList(AglRenderLists *self, AglRenderList *list, int capacity)
{
    self->lists[self->count++] = list;
    AglRenderList_Create(list, capacity);
}

void Initialize__16AglRenderListMgr(void)
{
    ShortPair pair;

    AddList(&_16AglRenderListMgr$s_renderLists, &s_opaque, gaglGlobals.maxOpaque);
    AddList(&_16AglRenderListMgr$s_renderLists, &s_panorama, gaglGlobals.maxPanorama);
    AddList(&_16AglRenderListMgr$s_renderLists, &s_preshadow, gaglGlobals.maxPreshadow);
    AddList(&_16AglRenderListMgr$s_renderLists, &s_translucent1, gaglGlobals.maxTranslucent1);
    AddList(&_16AglRenderListMgr$s_renderLists, &s_translucent2, gaglGlobals.maxTranslucent2);
    AddList(&_16AglRenderListMgr$s_renderLists, &s_effects1, gaglGlobals.maxEffects1);
    AddList(&_16AglRenderListMgr$s_renderLists, &s_postShadow, gaglGlobals.maxPostShadow);
    AddList(&_16AglRenderListMgr$s_renderLists, &s_ui, gaglGlobals.maxUi);
    AddList(&_16AglRenderListMgr$s_renderLists, &s_postPrim, gaglGlobals.maxPostPrim);
    s_stencilShadows = _23AglStencilShadowMgrBase$s_mainStencilShadowObj;
    pair.unk_02 = 1;
    pair.unk_00 = 2;
}
