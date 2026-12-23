/* ClankSnowboard_BlendMobyAnim__FP4MobyUifbT3f -- 536 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts an animation of the moby's own library on its main animation layer,
 * blending into it when a blend time is given.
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
    int field_18;                           /* 0x18 */
    int current;                            /* 0x1C */
} HashMap;

typedef struct AnimLibrary {
    int field_00;                           /* 0x00 */
    HashMap anims;                          /* 0x04 */
} AnimLibrary;

typedef struct Compositor {
    char pad_00[0x50];
    HashMap labels;                         /* 0x50 */
} Compositor;

typedef struct NameVtbl {
    char pad_00[0x18];
    short nameDelta;                        /* 0x18 */
    short nameIndex;
    const char *(*getName)(void *self);     /* 0x1C */
} NameVtbl;

typedef struct ApeObj {
    char pad_00[0xC];
    NameVtbl *vtbl;                         /* 0x0C */
} ApeObj;

typedef struct AnimInfo {
    char pad_00[0x2C];
    unsigned short flags;                   /* 0x2C */
    char pad_2E[0x12];
} AnimInfo;

typedef struct AnimSet {
    AnimInfo *infos;                        /* 0x00 */
} AnimSet;

typedef struct MobyAnim {
    Compositor *compositor;                 /* 0x00 */
    char pad_04[0xB8];
    char *node;                             /* 0xBC */
    char pad_C0[4];
    unsigned int current;                   /* 0xC4 */
    unsigned int count;                     /* 0xC8 */
    AnimSet *set;                           /* 0xCC */
    float time;                             /* 0xD0 */
} MobyAnim;

typedef struct Moby {
    char pad_00[0x48];
    MobyAnim *anim;                         /* 0x48 */
    ApeObj *object;                         /* 0x4C */
} Moby;

extern unsigned int GenerateHash32__7ApeHashPCc(const char *text);
extern HashMap _19ApeAnimationLibrary$m_library;
extern int FindIndex__t10ApeTBinMap2ZUiZP19ApeAnimationLibraryRCUiRi(HashMap *map, const unsigned int *key, int *index);
extern AnimLibrary *GetAnimationLibrary__19ApeAnimationLibraryUi(unsigned int hash);
extern int FindIndex__t10ApeTBinMap2ZUiZP10ApeAnimDefRCUiRi(HashMap *map, const unsigned int *key, int *index);
extern int FindIndex__t10ApeTBinMap2ZUiZP15ApeAnimTreeNodeRCUiRi(HashMap *map, const unsigned int *key, int *index);
extern char *PlayAnim__17ApeAnimCompositorUiP10ApeAnimDefQ219ApeAnimPlayAnimNode8EndState(Compositor *self, unsigned int channel, void *anim, int endState);
extern char *PlayAnimBlend__17ApeAnimCompositorUiP10ApeAnimDeffQ219ApeAnimPlayAnimNode8EndState(Compositor *self, unsigned int channel, void *anim, float blend, int endState);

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

static __inline__ void *FindNode(HashMap *map, const unsigned int *key)
{
    int index = FindIndex__t10ApeTBinMap2ZUiZP15ApeAnimTreeNodeRCUiRi(map, key, &map->current);
    void *entry;

    if (index == -1) {
        entry = 0;
    } else {
        map->current = index;
        entry = map->items[index].value;
    }
    return entry;
}

static __inline__ void *GetNode(Compositor *self, unsigned int label)
{
    return FindNode(&self->labels, &label);
}

static __inline__ const char *ObjectName(ApeObj *object)
{
    return object->vtbl->getName((char *)object + object->vtbl->nameDelta);
}

/* The play node an animation handle belongs to. */
static __inline__ char *NodeOf(char *handle)
{
    return handle != 0 ? handle - 4 : 0;
}

void ClankSnowboard_BlendMobyAnim__FP4MobyUifbT3f(Moby *self, unsigned int id, float blend, int arg3, int arg4, float arg5)
{
    unsigned int hash;

    if (self->anim == 0 || self->object == 0) {
        return;
    }
    if (id >= self->anim->count) {
        id = 0;
    }
    hash = GenerateHash32__7ApeHashPCc(ObjectName(self->object));
    if (HasLibrary(hash)) {
        AnimLibrary *library = GetAnimationLibrary__19ApeAnimationLibraryUi(hash);

        if (library != 0) {
            void *def = GetAnim(library, id);

            if (def != 0) {
                Compositor *layer = GetNode(self->anim->compositor, 1);
                MobyAnim *anim = self->anim;
                int endState = (anim->set->infos[id].flags >> 1) & 1;

                if (blend > 0.0f) {
                    anim->node = NodeOf(PlayAnimBlend__17ApeAnimCompositorUiP10ApeAnimDeffQ219ApeAnimPlayAnimNode8EndState(layer, 0, def, blend, endState));
                } else {
                    anim->node = NodeOf(PlayAnim__17ApeAnimCompositorUiP10ApeAnimDefQ219ApeAnimPlayAnimNode8EndState(layer, 0, def, endState));
                }
                self->anim->current = id;
                self->anim->time = 0.0f;
            }
        }
    }
}
