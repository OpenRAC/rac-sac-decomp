/* func_L01_0402C8 -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the global flag slot for an arena entry offset by index, bumps
 * its byte counter and stores it back, returning the new count.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/04_metalis/LEVEL_04_14EF08.c
 * (counter read-modify-store shape).
 */

typedef struct LevelEntry {
    char pad_00[0x10];
    unsigned int base;              /* 0x10 */
    char pad_14[0xC];
} LevelEntry;

extern LevelEntry D_L01_00254200[];
extern unsigned int Arena_GetRemapedLevelID__FUi(unsigned int arena);
extern unsigned int GLOBAL_GetFlag__FUiUc(unsigned int id, unsigned char mask);
extern void GLOBAL_SetFlag__FUiUcUc(unsigned int id, unsigned char value, unsigned char mask);

int func_L01_0402C8(unsigned int arena, int index)
{
    LevelEntry *entry;
    unsigned int id;
    int count;

    entry = D_L01_00254200 + Arena_GetRemapedLevelID__FUi(arena);
    id = entry->base + index;
    count = GLOBAL_GetFlag__FUiUc(id, 0xFF) + 1;
    GLOBAL_SetFlag__FUiUcUc(id, count & 0xFF, 0xFF);
    return count;
}
