/* MOBY_GetMobyAnimDuration__FPC4MobyUi -- 320 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the duration of one animation of the library that belongs to the
 * model of the moby, or zero when there is none.
 */

/* Object table of the engine: 0x18 returns the object's name. */
typedef struct NameVtbl {
    char pad_00[0x18];
    short nameDelta;                        /* 0x18 */
    short nameIndex;
    const char *(*getName)(void *self);     /* 0x1C */
} NameVtbl;

typedef struct GeomInst {
    char pad_00[0xC];
    NameVtbl *vtbl;                         /* 0x0C */
} GeomInst;

/* Sorted map from hash to pointer, with the last probed index. */
typedef struct MapEntry {
    unsigned int key;                       /* 0x00 */
    void *value;                            /* 0x04 */
} MapEntry;

typedef struct HashMap {
    char pad_00[0x10];
    MapEntry *items;                        /* 0x10 */
    int flags;                              /* 0x14 */
    int f18;                                /* 0x18 */
    int current;                            /* 0x1C */
} HashMap;

typedef struct AnimLibrary {
    int unk_00;
    HashMap anims;                          /* 0x04 */
} AnimLibrary;

typedef struct ApeAnimDef {
    char pad_00[8];
    float duration;                         /* 0x08 */
} ApeAnimDef;

typedef struct Moby {
    char pad_00[0x48];
    void *anim;                             /* 0x48 */
    GeomInst *inst;                         /* 0x4C */
} Moby;

extern HashMap _19ApeAnimationLibrary$m_library;

extern unsigned int GenerateHash32__7ApeHashPCc(const char *text);
extern int FindIndex__t10ApeTBinMap2ZUiZP19ApeAnimationLibraryRCUiRi(HashMap *map, const unsigned int *key, int *index);
extern AnimLibrary *GetAnimationLibrary__19ApeAnimationLibraryUi(unsigned int hash);
extern int FindIndex__t10ApeTBinMap2ZUiZP10ApeAnimDefRCUiRi(HashMap *map, const unsigned int *key, int *index);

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

static __inline__ const char *InstName(GeomInst *inst)
{
    return inst->vtbl->getName((char *)inst + inst->vtbl->nameDelta);
}

static __inline__ unsigned char SelectAnim(HashMap *map, const unsigned int *key)
{
    int index = FindIndex__t10ApeTBinMap2ZUiZP10ApeAnimDefRCUiRi(map, key, &map->current);

    if (index < 0) {
        return 0;
    }
    map->current = index;
    return 1;
}

static __inline__ void *FindAnim(HashMap *map, const unsigned int *key)
{
    int index = FindIndex__t10ApeTBinMap2ZUiZP10ApeAnimDefRCUiRi(map, key, &map->current);
    void *entry;

    if (index == -1) {
        entry = 0;
    } else {
        map->current = index;
        entry = map->items[index].value;
    }
    return entry;
}

static __inline__ void *GetAnim(AnimLibrary *library, unsigned int id)
{
    if (!SelectAnim(&library->anims, &id)) {
        return 0;
    }
    return FindAnim(&library->anims, &id);
}

float MOBY_GetMobyAnimDuration__FPC4MobyUi(const Moby *self, unsigned int id)
{
    if (self->anim != 0 && self->inst != 0) {
        unsigned int hash = GenerateHash32__7ApeHashPCc(InstName(self->inst));

        if (HasLibrary(hash)) {
            AnimLibrary *library = GetAnimationLibrary__19ApeAnimationLibraryUi(hash);

            if (library != 0) {
                ApeAnimDef *anim = GetAnim(library, id);

                if (anim != 0) {
                    return anim->duration;
                }
            }
        }
    }
    return 0.0f;
}
