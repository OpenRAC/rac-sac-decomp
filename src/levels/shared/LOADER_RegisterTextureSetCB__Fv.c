/* LOADER_RegisterTextureSetCB__Fv -- 240 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the level data handler for texture sets and destroys the sets
 * left in the map.
 */

/* One virtual method: the adjustment of the object, then the function. */
typedef struct VMethod {
    short delta;
    short index;
    void (*func)();
} VMethod;

typedef struct LOADER_TextureSet {
    int field_00;                   /* 0x00 */
    unsigned int textures[8];       /* 0x04 */
    const VMethod *vtable;          /* 0x24 */
} LOADER_TextureSet;

typedef struct ApeTBinMapEntry {
    unsigned int key;               /* 0x00 */
    LOADER_TextureSet *value;       /* 0x04 */
} ApeTBinMapEntry;

typedef struct ApeTBinMap {
    unsigned short count;           /* 0x00 */
    unsigned short capacity;        /* 0x02 */
    char pad_04[0x0C];              /* 0x04 */
    ApeTBinMapEntry *items;         /* 0x10 */
    int flags;                      /* 0x14 */
    int unk_18;                     /* 0x18 */
    int current;                    /* 0x1C */
} ApeTBinMap;

struct TiXmlElement;

extern ApeTBinMap s_pTextureSetMap;
extern char D_FE_00124F60[];

extern int LOADER_TextureSetCB__FP12TiXmlElement(struct TiXmlElement *element);
extern void RegisterFuncHandler__11ApeLevelDefPcPFP12TiXmlElement_bb(char *path, int (*handler)(struct TiXmlElement *),
                                                                     int flag);
extern void Sort__t10ApeTBinMap2ZUiZP17LOADER_TextureSet(ApeTBinMap *self);

static __inline__ void First(ApeTBinMap *self)
{
    self->current = 0;
    Sort__t10ApeTBinMap2ZUiZP17LOADER_TextureSet(self);
}

static __inline__ int IsDone(ApeTBinMap *self)
{
    return self->current >= self->count;
}

static __inline__ LOADER_TextureSet *Current(ApeTBinMap *self)
{
    if (self->current < self->count) {
        Sort__t10ApeTBinMap2ZUiZP17LOADER_TextureSet(self);
        return self->items[self->current].value;
    }
    return 0;
}

static __inline__ void Clear(ApeTBinMap *self)
{
    self->count = 0;
    self->current = 0;
}

static __inline__ void Delete(LOADER_TextureSet *set)
{
    if (set != 0)
        set->vtable[1].func((char *)set + set->vtable[1].delta, 3);
}

void LOADER_RegisterTextureSetCB__Fv(void)
{
    RegisterFuncHandler__11ApeLevelDefPcPFP12TiXmlElement_bb(D_FE_00124F60, LOADER_TextureSetCB__FP12TiXmlElement, 0);
    for (First(&s_pTextureSetMap); !IsDone(&s_pTextureSetMap);)
        Delete(Current(&s_pTextureSetMap));
    Clear(&s_pTextureSetMap);
}
