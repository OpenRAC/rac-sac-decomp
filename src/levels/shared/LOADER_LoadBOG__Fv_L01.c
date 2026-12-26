/* LOADER_LoadBOG__Fv -- 928 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Loads the level's object file once: sets up the shrubs, ties, moby types and
 * mobys in it, then allocates the state blocks of all mobys in one piece.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/SHARED/WAD/loader/LEVEL_01_12A7D8.c.
 */

typedef struct Moby {
    char pad_00[0x40];
    void *type;                     /* 0x40 */
    char pad_44[0x14];
    int state;                      /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
    char pad_68[0x18];
} Moby;

typedef struct MobyType MobyType;

typedef struct MobyClass {
    char pad_00[0x1C];
    unsigned int stateSize;         /* 0x1C */
    char pad_20[0x10];
    void (*initType)(MobyType *type);   /* 0x30 */
    char pad_34[0x30];
    int (*getExtraSize)(void);      /* 0x64 */
} MobyClass;

struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                    /* 0x0C */
    MobyClass *mobyClass;           /* 0x10 */
    char pad_14[0x28];
    int mobyCount;                  /* 0x3C */
    char pad_40[0x10];
};

typedef struct ModelEntry {
    char pad_00[0x18];
} ModelEntry;

typedef struct UberBOG {
    char pad_00[0x14];
    ModelEntry *shrubs;             /* 0x14 */
    unsigned int shrubCount;        /* 0x18 */
    char pad_1C[8];
    ModelEntry *ties;               /* 0x24 */
    unsigned int tieCount;          /* 0x28 */
    char pad_2C[8];
    MobyType *types;                /* 0x34 */
    unsigned int typeCount;         /* 0x38 */
    char pad_3C[8];
    Moby *mobys;                    /* 0x44 */
    unsigned int mobyCount;         /* 0x48 */
} UberBOG;

typedef struct UberBOGRef {
    UberBOG *bog;
} UberBOGRef;

typedef struct ModelCounter {
    short value;
} ModelCounter;

typedef struct WadAsset {
    char pad_00[0x78];
    int loaded;                     /* 0x78 */
    char pad_7C[0x44];
    char name[1];                   /* 0xC0 */
} WadAsset;

extern UberBOGRef G_UberBOG;
extern char *g_pLevelWadData;
extern ModelCounter s_ShrubIgnoreCount;
extern ModelCounter s_ShrubStartIndex;
extern ModelCounter s_TieIgnoreCount;
extern ModelCounter s_TieStartIndex;

extern WadAsset *LOADER_FindAssetsByType__F14WAD_ASSET_TYPE(int type);
extern int BOG_LoadFile__FPcUiT0(char *name, unsigned int size, char *buffer);
extern void func_L01_1B8770(ModelEntry *shrub, char *wad);
extern void func_L01_1B8368(ModelEntry *tie, char *wad);
extern void func_L01_1B7960(MobyType *type, char *name);
extern void func_L01_1B8240(Moby *moby);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void LOADER_cleanupIgnoreData__Fv(void);

/* Bytes one moby of a type needs for its state, with the class's extra part. */
static __inline__ int GetStateSize(const MobyType *type)
{
    int size = (type->mobyClass->stateSize + 3) & ~3;

    if (type->mobyClass->getExtraSize != 0)
        size += (type->mobyClass->getExtraSize() + 3) & ~3;
    return size;
}

static __inline__ int AllocStates(int size)
{
    if (size != 0)
        return (int)_Alloc__6ApeMemUi10ApeMemPooli(size, 0, 16);
    return 0;
}

/* Hands out the pieces of the state block to the mobys, type by type. */
static __inline__ void AssignStates(int states)
{
    MobyType *type;
    MobyType *typeEnd;

    type = G_UberBOG.bog->types;
    typeEnd = type + G_UberBOG.bog->typeCount;
    for (; type != typeEnd; type++) {
        int size = GetStateSize(type);

        if (size > 0) {
            Moby *member = type->mobys;
            Moby *memberEnd = member + type->mobyCount;

            for (; member != memberEnd; member++) {
                member->state = states;
                states += size;
            }
        } else {
            Moby *member = type->mobys;
            Moby *memberEnd = member + type->mobyCount;

            for (; member != memberEnd; member++)
                member->state = 0;
        }
        states = (states + 15) & ~15;
    }
}

int LOADER_LoadBOG__Fv(void)
{
    WadAsset *asset;
    char *name;
    ModelEntry *entry;
    MobyType *type;
    MobyType *typeEnd;
    MobyType *sizedType;
    MobyType *sizedEnd;
    Moby *moby;
    unsigned int i;
    int total;

    asset = LOADER_FindAssetsByType__F14WAD_ASSET_TYPE(3);
    if (asset == 0)
        return 0;
    if (asset->loaded == 1)
        return 1;
    name = asset->name;
    if (!BOG_LoadFile__FPcUiT0(name, 0, 0))
        return 0;

    s_ShrubIgnoreCount.value = 0;
    s_ShrubStartIndex.value = 0;
    entry = G_UberBOG.bog->shrubs;
    for (i = 0; i < G_UberBOG.bog->shrubCount; i++, entry++)
        func_L01_1B8770(entry, g_pLevelWadData + 0x48);

    s_TieIgnoreCount.value = 0;
    s_TieStartIndex.value = 0;
    entry = G_UberBOG.bog->ties;
    for (i = 0; i < G_UberBOG.bog->tieCount; i++, entry++)
        func_L01_1B8368(entry, g_pLevelWadData + 0x48);

    type = G_UberBOG.bog->types;
    for (i = 0; i < G_UberBOG.bog->typeCount; i++, type++)
        func_L01_1B7960(type, name);

    type = G_UberBOG.bog->types;
    typeEnd = type + G_UberBOG.bog->typeCount;
    for (; type != typeEnd; type++) {
        if (type->mobyClass->initType != 0)
            type->mobyClass->initType(type);
    }

    moby = G_UberBOG.bog->mobys;
    for (i = 0; i < G_UberBOG.bog->mobyCount; i++, moby++) {
        func_L01_1B8240(moby);
        if (moby->type == 0)
            moby->flags &= ~1;
    }

    total = 0;
    sizedType = G_UberBOG.bog->types;
    sizedEnd = sizedType + G_UberBOG.bog->typeCount;
    for (; sizedType != sizedEnd; sizedType++)
        total = (sizedType->mobyCount * GetStateSize(sizedType) + total + 15) & ~15;

    AssignStates(AllocStates(total));

    asset->loaded = 1;
    LOADER_cleanupIgnoreData__Fv();
    return 1;
}
