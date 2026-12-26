/* Load__12ApeLevelInstUiP15AglRenderTarget -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks the level definition up by its identifier and, when it is known,
 * loads the level instance from it.
 */

typedef struct ApeLevelDef ApeLevelDef;
typedef struct ApeLevelInst ApeLevelInst;
typedef struct AglRenderTarget AglRenderTarget;

typedef struct LevelDefEntry {
    unsigned int key;                       /* 0x00 */
    ApeLevelDef *value;                     /* 0x04 */
} LevelDefEntry;

typedef struct LevelDefMap {
    unsigned short count;                   /* 0x00 */
    unsigned short capacity;                /* 0x02 */
    char pad_04[0xC];
    LevelDefEntry *items;                   /* 0x10 */
    int flags;                              /* 0x14 */
    int field_18;                           /* 0x18 */
    int current;                            /* 0x1C */
} LevelDefMap;

extern LevelDefMap _11ApeLevelDef$s_levelDef;
extern int FindIndex__t10ApeTBinMap2ZUiZP11ApeLevelDefRCUiRi(LevelDefMap *map, const unsigned int *key, int *index);
extern void Load__12ApeLevelInstP11ApeLevelDefP15AglRenderTarget(ApeLevelInst *self, ApeLevelDef *def, AglRenderTarget *target);

/* Makes the entry with this key the current one; false when there is none. */
static __inline__ unsigned char Select(LevelDefMap *map, const unsigned int *key)
{
    int index = FindIndex__t10ApeTBinMap2ZUiZP11ApeLevelDefRCUiRi(map, key, &map->current);

    if (index < 0) {
        return 0;
    }
    map->current = index;
    return 1;
}

static __inline__ ApeLevelDef *Find(LevelDefMap *map, const unsigned int *key)
{
    int index = FindIndex__t10ApeTBinMap2ZUiZP11ApeLevelDefRCUiRi(map, key, &map->current);

    if (index != -1) {
        map->current = index;
        return map->items[index].value;
    }
    return 0;
}

static __inline__ ApeLevelDef *GetLevelDef(unsigned int id)
{
    if (!Select(&_11ApeLevelDef$s_levelDef, &id)) {
        return 0;
    }
    return Find(&_11ApeLevelDef$s_levelDef, &id);
}

void Load__12ApeLevelInstUiP15AglRenderTarget(ApeLevelInst *self, unsigned int id, AglRenderTarget *target)
{
    ApeLevelDef *def = GetLevelDef(id);

    if (def != 0) {
        Load__12ApeLevelInstP11ApeLevelDefP15AglRenderTarget(self, def, target);
    }
}
