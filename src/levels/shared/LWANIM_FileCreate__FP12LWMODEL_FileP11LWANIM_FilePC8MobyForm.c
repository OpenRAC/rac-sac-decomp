/* LWANIM_FileCreate__FP12LWMODEL_FileP11LWANIM_FilePC8MobyForm -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the animation library named like the model's instance and keeps it in the
 * animation file; there is none without an instance or a library.
 * Adapted from rac-sac-decomp src/levels/05_giant/SCRNSKINSCREEN_InitItemGeoInst__F12SPHeroSkinId_L05.c.
 */

/* Sorted map from hash to pointer, with the last probed index. */
typedef struct MapEntry {
    unsigned int key;                       /* 0x00 */
    void *value;                            /* 0x04 */
} MapEntry;

typedef struct HashMap {
    char pad_00[0x10];
    MapEntry *items;                        /* 0x10 */
    int flags;                              /* 0x14 */
    int unk_18;                             /* 0x18 */
    int current;                            /* 0x1C */
} HashMap;

typedef struct AnimLibrary {
    int unk_00;                             /* 0x00 */
    HashMap anims;                          /* 0x04 */
} AnimLibrary;

/* Object table of the engine: 0x18 returns the object's name. */
typedef struct NameVtbl {
    char pad_00[0x18];
    short nameDelta;                        /* 0x18 */
    short nameIndex;
    const char *(*getName)(void *self);     /* 0x1C */
} NameVtbl;

typedef struct ApeGeomInstance {
    char pad_00[0xC];
    NameVtbl *vtbl;                         /* 0x0C */
} ApeGeomInstance;

typedef struct LWMODEL_File {
    char pad_00[0x10];
    ApeGeomInstance *instance;              /* 0x10 */
} LWMODEL_File;

typedef struct LWANIM_File {
    char pad_00[4];
    AnimLibrary *library;                   /* 0x04 */
} LWANIM_File;

struct MobyForm;

extern HashMap _19ApeAnimationLibrary$m_library;
extern unsigned int GenerateHash32__7ApeHashPCc(const char *text);
extern int FindIndex__t10ApeTBinMap2ZUiZP19ApeAnimationLibraryRCUiRi(HashMap *map, const unsigned int *key, int *index);
extern AnimLibrary *GetAnimationLibrary__19ApeAnimationLibraryUi(unsigned int hash);

static __inline__ unsigned char SelectLibrary(HashMap *map, const unsigned int *key)
{
    int index = FindIndex__t10ApeTBinMap2ZUiZP19ApeAnimationLibraryRCUiRi(map, key, &map->current);

    if (index < 0) {
        return 0;
    }
    map->current = index;
    return 1;
}

static __inline__ int HasLibrary(unsigned int hash)
{
    return SelectLibrary(&_19ApeAnimationLibrary$m_library, &hash);
}

static __inline__ const char *InstName(ApeGeomInstance *inst)
{
    return inst->vtbl->getName((char *)inst + inst->vtbl->nameDelta);
}

void LWANIM_FileCreate__FP12LWMODEL_FileP11LWANIM_FilePC8MobyForm(
    LWMODEL_File *model, LWANIM_File *file, const struct MobyForm *form)
{
    if (model->instance != 0) {
        unsigned int hash = GenerateHash32__7ApeHashPCc(InstName(model->instance));

        if (HasLibrary(hash)) {
            file->library = GetAnimationLibrary__19ApeAnimationLibraryUi(hash);
        } else {
            file->library = 0;
        }
    } else {
        file->library = 0;
    }
}
