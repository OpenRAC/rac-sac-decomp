/* func_L10_119FB0 -- 236 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts an animation track: takes the rate from its frame count, then looks the
 * animation up in the set and derives the scaled length from it.
 */

typedef struct ApeAnimDef {
    unsigned int word00;            /* 0x00 */
    unsigned int word04;            /* 0x04 */
    float f08;                      /* 0x08 */
} ApeAnimDef;

typedef struct ApeTBinMapEntry {
    unsigned int key;               /* 0x00 */
    ApeAnimDef *value;              /* 0x04 */
} ApeTBinMapEntry;

typedef struct ApeTBinMap {
    unsigned short count;           /* 0x00 */
    unsigned short capacity;        /* 0x02 */
    char pad_04[0xC];
    ApeTBinMapEntry *items;         /* 0x10 */
    int flags;                      /* 0x14 */
    char pad_18[4];
    int lastIndex;                  /* 0x1C */
} ApeTBinMap;

typedef struct AnimSet {
    char pad_00[4];
    ApeTBinMap anims;               /* 0x04 */
} AnimSet;

typedef struct AnimOwner {
    char pad_00[4];
    AnimSet *set;                   /* 0x04 */
} AnimOwner;

typedef struct TrackDef {
    unsigned int anim;              /* 0x00 */
    float duration;                 /* 0x04 */
} TrackDef;

typedef struct Track {
    AnimOwner *owner;               /* 0x00 */
    const TrackDef *def;            /* 0x04 */
    char pad_08[0xC];
    float rate;                     /* 0x14 */
    float length;                   /* 0x18 */
} Track;

extern int FindIndex__t10ApeTBinMap2ZUiZP10ApeAnimDefRCUiRi(ApeTBinMap *map, const unsigned int *key, int *index);

static __inline__ unsigned char Contains(ApeTBinMap *map, const unsigned int *key)
{
    int index = FindIndex__t10ApeTBinMap2ZUiZP10ApeAnimDefRCUiRi(map, key, &map->lastIndex);

    if (index < 0) {
        return 0;
    }
    map->lastIndex = index;
    return 1;
}

static __inline__ ApeAnimDef *Find(ApeTBinMap *map, const unsigned int *key)
{
    int index = FindIndex__t10ApeTBinMap2ZUiZP10ApeAnimDefRCUiRi(map, key, &map->lastIndex);
    ApeAnimDef *anim;

    if (index == -1) {
        anim = 0;
    } else {
        map->lastIndex = index;
        anim = map->items[index].value;
    }
    return anim;
}

static __inline__ ApeAnimDef *GetAnim(AnimSet *set, unsigned int id)
{
    if (!Contains(&set->anims, &id)) {
        return 0;
    }
    return Find(&set->anims, &id);
}

void func_L10_119FB0(Track *self)
{
    const TrackDef *def = self->def;
    AnimOwner *owner = self->owner;
    float duration = def->duration;

    self->length = 0.0f;
    self->rate = 1.0f / duration;
    if (owner->set != 0) {
        ApeAnimDef *anim = GetAnim(owner->set, def->anim);

        if (anim != 0) {
            self->length = anim->f08 * self->rate;
        }
    }
}
