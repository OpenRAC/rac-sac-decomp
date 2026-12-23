/* func_L01_039880 -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds a table entry by id. Without one, returns the first entry of the
 * current level, or the end of the table.
 */

typedef struct LevelEntry {
    int id;      /* 0x0 */
    int unk_04;
    int unk_08;
    int levelId; /* 0xC */
} LevelEntry;

extern int G_levelId;
extern LevelEntry D_L01_00293FF0[19];

LevelEntry *func_L01_039880(int id)
{
    LevelEntry *entry = D_L01_00293FF0;
    LevelEntry *end = entry + 19;
    LevelEntry *fallback = 0;

    for (; entry != end; entry++) {
        if (entry->id == id) {
            return entry;
        }
        if (fallback == 0 && entry->levelId == G_levelId) {
            fallback = entry;
        }
    }
    return fallback ? fallback : entry;
}
