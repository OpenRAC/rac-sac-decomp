/* ClankSnowboard_SameAnimDef__FP4MobyP19ApeAnimPlayAnimNodeUi -- 352 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a play node already plays the given animation of the snowboard's
 * library. An animation that is not loaded counts as the same.
 */

typedef struct MapEntry {
    unsigned int key;                       /* 0x00 */
    void *value;                            /* 0x04 */
} MapEntry;

/* Sorted map from hash to pointer, with the last probed index. */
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

typedef struct Moby {
    char pad_00[0x48];
    void *animSet;                          /* 0x48 */
    GeomInst *object;                       /* 0x4C */
} Moby;

typedef struct PlayAnimNode {
    char pad_00[0x40];
    void *def;                              /* 0x40 */
} PlayAnimNode;

extern HashMap _19ApeAnimationLibrary$m_library;
extern unsigned int GenerateHash32__7ApeHashPCc(const char *text);
extern int FindIndex__t10ApeTBinMap2ZUiZP19ApeAnimationLibraryRCUiRi(HashMap *map, const unsigned int *key, int *index);
extern int FindIndex__t10ApeTBinMap2ZUiZP10ApeAnimDefRCUiRi(HashMap *map, const unsigned int *key, int *index);
extern AnimLibrary *GetAnimationLibrary__19ApeAnimationLibraryUi(unsigned int hash);

static __inline__ const char *InstName(GeomInst *inst)
{
    return inst->vtbl->getName((char *)inst + inst->vtbl->nameDelta);
}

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

int ClankSnowboard_SameAnimDef__FP4MobyP19ApeAnimPlayAnimNodeUi(Moby *moby, PlayAnimNode *node, unsigned int id)
{
    unsigned int hash;

    if (moby->animSet == 0 || moby->object == 0 || node == 0) {
        return 0;
    }
    hash = GenerateHash32__7ApeHashPCc(InstName(moby->object));
    if (HasLibrary(hash)) {
        AnimLibrary *library = GetAnimationLibrary__19ApeAnimationLibraryUi(hash);

        if (library != 0) {
            void *anim = GetAnim(library, id);

            if (anim != 0 && anim != node->def) {
                return 0;
            }
        }
    }
    return 1;
}
