/* ANIM_SecondarySnapTo__FP4MobyP14ANIM_SecondaryUiff -- 568 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts an animation of the library of an object on its secondary layer, blended
 * in when a blend time is given, and sets the time of that layer.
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

typedef struct AnimInfo {
    char pad_00[0x2C];
    unsigned short unk_2C : 1;              /* 0x2C */
    unsigned short endState : 1;
    unsigned short unk_2C_2 : 14;
    char pad_2E[0x12];
} AnimInfo;

typedef struct AnimSet {
    AnimInfo *anims;                        /* 0x00 */
} AnimSet;

typedef struct AnimNode {
    char pad_00[0x38];
    float time;                             /* 0x38 */
} AnimNode;

typedef struct AnimSub {
    Compositor *compositor;                 /* 0x00 */
    char pad_04[0xBC];
    AnimNode *secondary;                    /* 0xC0 */
    char pad_C4[8];
    AnimSet *set;                           /* 0xCC */
} AnimSub;

typedef struct ApeObjVtbl {
    char pad_00[0x18];
    short nameDelta;                        /* 0x18 */
    short nameIndex;
    const char *(*getName)(void *self);     /* 0x1C */
} ApeObjVtbl;

typedef struct ApeObj {
    char pad_00[0xC];
    ApeObjVtbl *vtbl;                       /* 0x0C */
} ApeObj;

typedef struct Moby {
    char pad_00[0x48];
    AnimSub *sub;                           /* 0x48 */
    ApeObj *object;                         /* 0x4C */
} Moby;

typedef struct ANIM_Secondary {
    char pad_00[8];
    signed char field_08;                   /* 0x08 */
    unsigned char field_09;                 /* 0x09 */
    float field_0C;                         /* 0x0C */
} ANIM_Secondary;

extern HashMap _19ApeAnimationLibrary$m_library;
extern unsigned int GenerateHash32__7ApeHashPCc(const char *text);
extern int FindIndex__t10ApeTBinMap2ZUiZP15ApeAnimTreeNodeRCUiRi(HashMap *map, const unsigned int *key, int *index);
extern int FindIndex__t10ApeTBinMap2ZUiZP19ApeAnimationLibraryRCUiRi(HashMap *map, const unsigned int *key, int *index);
extern int FindIndex__t10ApeTBinMap2ZUiZP10ApeAnimDefRCUiRi(HashMap *map, const unsigned int *key, int *index);
extern AnimLibrary *GetAnimationLibrary__19ApeAnimationLibraryUi(unsigned int hash);
extern char *PlayAnim__17ApeAnimCompositorUiP10ApeAnimDefQ219ApeAnimPlayAnimNode8EndState(Compositor *self, unsigned int channel, void *anim, int endState);
extern char *PlayAnimBlend__17ApeAnimCompositorUiP10ApeAnimDeffQ219ApeAnimPlayAnimNode8EndState(Compositor *self, unsigned int channel, void *anim, float blend, int endState);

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

static __inline__ Compositor *GetLayer(Compositor *self, unsigned int id)
{
    return FindNode(&self->labels, &id);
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

/* The returned pointer is the second base of the node. */
static __inline__ AnimNode *ToNode(char *base)
{
    return (AnimNode *)(base != 0 ? base - 4 : 0);
}

static __inline__ const char *GetName(ApeObj *obj)
{
    return obj->vtbl->getName((char *)obj + obj->vtbl->nameDelta);
}

void ANIM_SecondarySnapTo__FP4MobyP14ANIM_SecondaryUiff(Moby *self, ANIM_Secondary *secondary, unsigned int id, float time, float blend)
{
    Compositor *layer;

    secondary->field_08 = -1;
    secondary->field_09 = 0;
    secondary->field_0C = 1.0f;
    layer = GetLayer(self->sub->compositor, 2);
    if (layer != 0 && self->sub != 0 && self->object != 0) {
        unsigned int hash = GenerateHash32__7ApeHashPCc(GetName(self->object));

        if (HasLibrary(hash)) {
            AnimLibrary *library = GetAnimationLibrary__19ApeAnimationLibraryUi(hash);

            if (library != 0) {
                void *anim = GetAnim(library, id);

                if (anim != 0) {
                    AnimSub *sub = self->sub;
                    int endState = sub->set->anims[id].endState;

                    if (blend > 0.0f) {
                        sub->secondary = ToNode(PlayAnimBlend__17ApeAnimCompositorUiP10ApeAnimDeffQ219ApeAnimPlayAnimNode8EndState(layer, 0, anim, blend, endState));
                    } else {
                        sub->secondary = ToNode(PlayAnim__17ApeAnimCompositorUiP10ApeAnimDefQ219ApeAnimPlayAnimNode8EndState(layer, 0, anim, endState));
                    }
                }
            }
        }
        if (self->sub->secondary != 0) {
            self->sub->secondary->time = time;
        }
    }
}
