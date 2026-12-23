/* PlayAnimAdditive__17ApeAnimCompositorUiUiUiUifffQ219ApeAnimPlayAnimNode8EndState -- 480 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Plays an animation on top of a base animation under a label, both looked up by
 * name in an animation library. Returns null if the library is not loaded.
 */

struct ApeAnimCompositor;
struct ApeAnimTreeNode;
struct ApeAnimDef;

typedef struct AnimEntry {
    unsigned int key;               /* 0x0 */
    struct ApeAnimDef *value;       /* 0x4 */
} AnimEntry;

typedef struct AnimMap {
    char pad_00[0x10];
    AnimEntry *items;               /* 0x10 */
    int flags;                      /* 0x14 */
    char pad_18[4];
    int current;                    /* 0x1C */
} AnimMap;

typedef struct ApeAnimationLibrary {
    int field_00;                   /* 0x00 */
    AnimMap anims;                  /* 0x04 */
} ApeAnimationLibrary;

/* The profiling bar shared by all tree nodes. */
typedef struct ProfileBarHolder {
    void *bar;
} ProfileBarHolder;

extern ProfileBarHolder _15ApeAnimTreeNode$s_profileBar;

extern ApeAnimationLibrary *GetAnimationLibrary__19ApeAnimationLibraryUi(unsigned int name);
extern int FindIndex__t10ApeTBinMap2ZUiZP10ApeAnimDefRCUiRi(AnimMap *map, const unsigned int *key, int *index);
extern struct ApeAnimTreeNode *
PlayAnimAdditive__17ApeAnimCompositorUiP10ApeAnimDefT2fffQ219ApeAnimPlayAnimNode8EndState(
    struct ApeAnimCompositor *self, unsigned int label, struct ApeAnimDef *anim, struct ApeAnimDef *base,
    float weight, float fadeIn, float fadeOut, int endState);

static __inline__ void ProfileBegin(void)
{
    if (_15ApeAnimTreeNode$s_profileBar.bar == 0)
        _15ApeAnimTreeNode$s_profileBar.bar = 0;
}

static __inline__ void ProfileEnd(void)
{
    if (_15ApeAnimTreeNode$s_profileBar.bar == 0)
        _15ApeAnimTreeNode$s_profileBar.bar = 0;
}

/* Moves the map to the entry with the key, if there is one. */
static __inline__ unsigned char Select(AnimMap *map, const unsigned int *key)
{
    int index = FindIndex__t10ApeTBinMap2ZUiZP10ApeAnimDefRCUiRi(map, key, &map->current);

    if (index < 0)
        return 0;
    map->current = index;
    return 1;
}

static __inline__ struct ApeAnimDef *Find(AnimMap *map, const unsigned int *key)
{
    int index = FindIndex__t10ApeTBinMap2ZUiZP10ApeAnimDefRCUiRi(map, key, &map->current);

    if (index == -1)
        return 0;
    map->current = index;
    return map->items[index].value;
}

static __inline__ struct ApeAnimDef *GetAnim(ApeAnimationLibrary *library, unsigned int name)
{
    if (!Select(&library->anims, &name))
        return 0;
    return Find(&library->anims, &name);
}

struct ApeAnimTreeNode *PlayAnimAdditive__17ApeAnimCompositorUiUiUiUifffQ219ApeAnimPlayAnimNode8EndState(
    struct ApeAnimCompositor *self, unsigned int label, unsigned int libraryName, unsigned int baseName,
    unsigned int animName, float weight, float fadeIn, float fadeOut, int endState)
{
    ApeAnimationLibrary *library;
    struct ApeAnimDef *base;
    struct ApeAnimDef *anim;

    ProfileBegin();
    library = GetAnimationLibrary__19ApeAnimationLibraryUi(libraryName);
    if (library == 0) {
        ProfileEnd();
        return 0;
    }
    base = GetAnim(library, baseName);
    anim = GetAnim(library, animName);
    ProfileEnd();
    return PlayAnimAdditive__17ApeAnimCompositorUiP10ApeAnimDefT2fffQ219ApeAnimPlayAnimNode8EndState(
        self, label, anim, base, weight, fadeIn, fadeOut, endState);
}
