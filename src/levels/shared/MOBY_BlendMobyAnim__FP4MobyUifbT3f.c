/* MOBY_BlendMobyAnim__FP4MobyUifbT3f -- 524 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts an animation of the moby's library at the given time, blending from
 * the current pose unless the animation forbids it. As in the retail code, the object is
 * tested for null a second time after the current node is cleared.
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
    int f18;                                /* 0x18 */
    int current;                            /* 0x1C */
} HashMap;

typedef struct AnimLibrary {
    int f00;                                /* 0x00 */
    HashMap anims;                          /* 0x04 */
} AnimLibrary;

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

typedef struct Compositor Compositor;

typedef struct AnimNode {
    char pad_00[0x38];
    float time;                             /* 0x38 */
} AnimNode;

typedef struct AnimInfo {
    char pad_00[0x2C];
    unsigned short flags;                   /* 0x2C */
    char pad_2E[0x12];
} AnimInfo;

typedef struct AnimSet {
    AnimInfo *anims;                        /* 0x00 */
} AnimSet;

typedef struct MobyAnim {
    Compositor *compositor;                 /* 0x00 */
    char pad_04[0xC];
    float speed;                            /* 0x10 */
    char pad_14[0xA8];
    AnimNode *node;                         /* 0xBC */
    int field_C0;
    unsigned int current;                   /* 0xC4 */
    int field_C8;
    AnimSet *set;                           /* 0xCC */
    float field_D0;                         /* 0xD0 */
} MobyAnim;

typedef struct Moby {
    char pad_00[0x48];
    MobyAnim *anim;                         /* 0x48 */
    ApeObj *object;                         /* 0x4C */
} Moby;

extern HashMap _19ApeAnimationLibrary$m_library;
extern unsigned int GenerateHash32__7ApeHashPCc(const char *text);
extern int FindIndex__t10ApeTBinMap2ZUiZP19ApeAnimationLibraryRCUiRi(HashMap *map, const unsigned int *key, int *index);
extern int FindIndex__t10ApeTBinMap2ZUiZP10ApeAnimDefRCUiRi(HashMap *map, const unsigned int *key, int *index);
extern AnimLibrary *GetAnimationLibrary__19ApeAnimationLibraryUi(unsigned int hash);
extern char *PlayAnim__17ApeAnimCompositorUiP10ApeAnimDefQ219ApeAnimPlayAnimNode8EndState(Compositor *self, unsigned int channel, void *anim, int endState);
extern char *PlayAnimBlend__17ApeAnimCompositorUiP10ApeAnimDeffQ219ApeAnimPlayAnimNode8EndState(Compositor *self, unsigned int channel, void *anim, float blend, int endState);
extern void MOBY_StopLoopingEventSounds__FP4Moby(Moby *moby);

static __inline__ unsigned char SelectLibrary(HashMap *map, const unsigned int *key)
{
    int index = FindIndex__t10ApeTBinMap2ZUiZP19ApeAnimationLibraryRCUiRi(map, key, &map->current);

    if (index < 0) {
        return 0;
    }
    map->current = index;
    return 1;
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

static __inline__ int HasLibrary(unsigned int hash)
{
    return SelectLibrary(&_19ApeAnimationLibrary$m_library, &hash);
}

static __inline__ void *GetAnim(AnimLibrary *library, unsigned int id)
{
    if (!SelectAnim(&library->anims, &id)) {
        return 0;
    }
    return FindAnim(&library->anims, &id);
}

static __inline__ const char *ObjectName(ApeObj *object)
{
    return object->vtbl->getName((char *)object + object->vtbl->nameDelta);
}

/* The compositor returns the base part of the node, four bytes into it. */
static __inline__ AnimNode *ToNode(char *base)
{
    return base != 0 ? (AnimNode *)(base - 4) : 0;
}

void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *self, unsigned int id, float blend, unsigned char restart, unsigned char loop, float time)
{
    ApeObj *object;
    unsigned int hash;

    if (self->anim == 0 || self->object == 0 || self->anim->compositor == 0) {
        return;
    }
    self->anim->node = 0;
    object = self->object;
    if (object == 0) {
        return;
    }
    hash = GenerateHash32__7ApeHashPCc(ObjectName(object));
    if (HasLibrary(hash)) {
        AnimLibrary *library = GetAnimationLibrary__19ApeAnimationLibraryUi(hash);

        if (library != 0) {
            void *def = GetAnim(library, id);

            if (def != 0) {
                MobyAnim *anim = self->anim;
                unsigned int flags = anim->set->anims[id].flags;
                int endState = (flags >> 1) & 1;

                if (blend > 0.0f && !(flags & 1)) {
                    anim->node = ToNode(PlayAnimBlend__17ApeAnimCompositorUiP10ApeAnimDeffQ219ApeAnimPlayAnimNode8EndState(anim->compositor, 0, def, blend, endState));
                } else {
                    anim->node = ToNode(PlayAnim__17ApeAnimCompositorUiP10ApeAnimDefQ219ApeAnimPlayAnimNode8EndState(anim->compositor, 0, def, endState));
                }
                self->anim->current = id;
                self->anim->field_D0 = 0.0f;
                self->anim->node->time = time;
            }
        }
    }
    MOBY_StopLoopingEventSounds__FP4Moby(self);
    self->anim->speed = 1.0f;
}
