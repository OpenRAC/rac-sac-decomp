/* func_L01_048268 -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns a number of an arena level: the first number in the level's table entry plus
 * an offset.
 */

typedef struct LevelEntry {
    char pad_00[0x10];
    int firstId;                            /* 0x10 */
    char pad_14[0xC];
} LevelEntry;

extern unsigned int Arena_GetRemapedLevelID__FUi(unsigned int arena);
extern LevelEntry D_L01_00254200[];

static __inline__ LevelEntry *GetLevel(unsigned int level)
{
    return &D_L01_00254200[level];
}

int func_L01_048268(unsigned int arena, int offset)
{
    return GetLevel(Arena_GetRemapedLevelID__FUi(arena))->firstId + offset;
}
