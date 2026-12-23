/* PlayAnimBlend__17ApeAnimCompositorUiUiUifQ219ApeAnimPlayAnimNode8EndState -- 304 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up an animation by library and id and blends to it on a channel.
 * Returns the new node, or null when the library is not loaded.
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

typedef struct Compositor Compositor;

extern AnimLibrary *GetAnimationLibrary__19ApeAnimationLibraryUi(unsigned int hash);
extern int FindIndex__t10ApeTBinMap2ZUiZP10ApeAnimDefRCUiRi(HashMap *map, const unsigned int *key, int *index);
extern char *PlayAnimBlend__17ApeAnimCompositorUiP10ApeAnimDeffQ219ApeAnimPlayAnimNode8EndState(Compositor *self, unsigned int channel, void *anim, float blendTime, int endState);

/* Profiler bar of the tree nodes; the profiler is compiled out, so it stays empty. */
extern void *_15ApeAnimTreeNode$s_profileBar;

static __inline__ void *CreateProfileBar(void)
{
    return 0;
}

static __inline__ void TouchProfileBar(void)
{
    if (_15ApeAnimTreeNode$s_profileBar == 0) {
        _15ApeAnimTreeNode$s_profileBar = CreateProfileBar();
    }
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

char *PlayAnimBlend__17ApeAnimCompositorUiUiUifQ219ApeAnimPlayAnimNode8EndState(Compositor *self, unsigned int channel, unsigned int libraryId, unsigned int animId, float blendTime, int endState)
{
    AnimLibrary *library;
    void *anim;

    TouchProfileBar();
    library = GetAnimationLibrary__19ApeAnimationLibraryUi(libraryId);
    if (library == 0) {
        TouchProfileBar();
        return 0;
    }
    anim = GetAnim(library, animId);
    TouchProfileBar();
    return PlayAnimBlend__17ApeAnimCompositorUiP10ApeAnimDeffQ219ApeAnimPlayAnimNode8EndState(self, channel, anim, blendTime, endState);
}
