/* MOBY_AdditiveMobyAnim__FP4MobyUi -- 364 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Plays one animation of the model library on top of the current one, at half
 * weight, and remembers which additive animation is running.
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

typedef struct MobyAnim {
    void *compositor;                       /* 0x00 */
    char pad_04[0xC0];
    unsigned int additiveId;                /* 0xC4 */
    char pad_C8[8];
    float additiveTime;                     /* 0xD0 */
} MobyAnim;

typedef struct Moby {
    char pad_00[0x48];
    MobyAnim *anim;                         /* 0x48 */
    GeomInst *inst;                         /* 0x4C */
} Moby;

extern HashMap _19ApeAnimationLibrary$m_library;

extern unsigned int GenerateHash32__7ApeHashPCc(const char *text);
extern int FindIndex__t10ApeTBinMap2ZUiZP19ApeAnimationLibraryRCUiRi(HashMap *map, const unsigned int *key, int *index);
extern AnimLibrary *GetAnimationLibrary__19ApeAnimationLibraryUi(unsigned int hash);
extern int FindIndex__t10ApeTBinMap2ZUiZP10ApeAnimDefRCUiRi(HashMap *map, const unsigned int *key, int *index);
struct ApeAnimTreeNode;
extern struct ApeAnimTreeNode *PlayAnimAdditive__17ApeAnimCompositorUiP10ApeAnimDeffffQ219ApeAnimPlayAnimNode8EndState(void *self, unsigned int channel, ApeAnimDef *anim, float weight, float blend, float time, int endState);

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

void MOBY_AdditiveMobyAnim__FP4MobyUi(Moby *self, unsigned int id)
{
    unsigned int hash = GenerateHash32__7ApeHashPCc(InstName(self->inst));

    if (HasLibrary(hash)) {
        AnimLibrary *library = GetAnimationLibrary__19ApeAnimationLibraryUi(hash);

        if (library != 0) {
            ApeAnimDef *anim = GetAnim(library, id);

            if (anim != 0) {
                PlayAnimAdditive__17ApeAnimCompositorUiP10ApeAnimDeffffQ219ApeAnimPlayAnimNode8EndState(self->anim->compositor, 0, anim, 0.5f, 0.0f, 0.0f, 0);
                self->anim->additiveId = id;
                self->anim->additiveTime = 0.0f;
            }
        }
    }
}
