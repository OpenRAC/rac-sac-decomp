/* LWANIM_BlendActive__FP17ApeAnimCompositorP12LWANIM_TableP14LWANIM_ContextP12LWANIM_Statefff -- 308 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blends the compositor over to the animation of a state, found in the library of the state's file,
 * and gives the new play node the start time and the speed; false when the file or the animation
 * is missing.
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

typedef struct ApeAnimPlayAnimNode {
    int f00;                                /* 0x00 */
    char node[0x30];                        /* 0x04 */
    float speed;                            /* 0x34 */
    float time;                             /* 0x38 */
} ApeAnimPlayAnimNode;

typedef struct LWANIM_File {
    int f00;                                /* 0x00 */
    AnimLibrary *library;                   /* 0x04 */
} LWANIM_File;

typedef struct LWANIM_StateInfo {
    unsigned int anim;                      /* 0x00 */
    float speed;                            /* 0x04 */
} LWANIM_StateInfo;

typedef struct LWANIM_State {
    const LWANIM_File *file;                /* 0x00 */
    const LWANIM_StateInfo *info;           /* 0x04 */
} LWANIM_State;

typedef struct LWANIM_Context {
    int f00;                                /* 0x00 */
    ApeAnimPlayAnimNode *play;              /* 0x04 */
} LWANIM_Context;

typedef struct Compositor Compositor;
extern int FindIndex__t10ApeTBinMap2ZUiZP10ApeAnimDefRCUiRi(HashMap *map, const unsigned int *key, int *index);
extern char *PlayAnimBlend__17ApeAnimCompositorUiP10ApeAnimDeffQ219ApeAnimPlayAnimNode8EndState(Compositor *self, unsigned int channel, void *anim, float blendTime, int endState);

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

/* The play node around a tree node; no tree node has no play node. */
static __inline__ ApeAnimPlayAnimNode *PlayNode(char *node)
{
    return node != 0 ? (ApeAnimPlayAnimNode *)(node - 4) : 0;
}

int LWANIM_BlendActive__FP17ApeAnimCompositorP12LWANIM_TableP14LWANIM_ContextP12LWANIM_Statefff(
    Compositor *compositor, void *table, LWANIM_Context *context, LWANIM_State *state, float time,
    float speed, float blendTime)
{
    float rate = speed * state->info->speed;
    const LWANIM_File *file = state->file;
    void *anim;

    if (file->library == 0)
        return 0;
    anim = GetAnim(file->library, state->info->anim);
    if (anim == 0)
        return 0;
    context->play = PlayNode(PlayAnimBlend__17ApeAnimCompositorUiP10ApeAnimDeffQ219ApeAnimPlayAnimNode8EndState(
        compositor, state->info->anim, anim, blendTime, 1));
    context->play->time = time;
    context->play->speed = rate;
    return 1;
}
