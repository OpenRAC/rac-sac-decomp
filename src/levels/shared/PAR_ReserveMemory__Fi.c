/* PAR_ReserveMemory__Fi -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Raises the number of 4 KB particle pages to what the current level needs, as long as the
 * particle memory has not been allocated. The size asked for is not used: a table gives the
 * size of each level. The second function orders the systems for the sort: ascending key,
 * and for equal keys the lower index first.
 */

typedef struct PAR_Memory {
    char pad_0000[0x8];
    int pageCount;                  /* 0x0008 */
    char pad_000C[0x303C];
    unsigned char ready;            /* 0x3048 */
} PAR_Memory;

typedef struct SortEntry {
    unsigned int key;               /* 0x00 */
    int index;                      /* 0x04 */
} SortEntry;

extern int G_levelId;
extern const int D_L01_00254FF0[];
extern PAR_Memory D_L01_003223D0;

void PAR_ReserveMemory__Fi(int size)
{
    int pages = (D_L01_00254FF0[G_levelId] + 0xFFF) / 0x1000;

    if (!D_L01_003223D0.ready) {
        if (D_L01_003223D0.pageCount < pages) {
            D_L01_003223D0.pageCount = pages;
        }
    }
}

int func_L01_05F3C0(const SortEntry *a, const SortEntry *b)
{
    if (a->key < b->key) {
        return -1;
    }
    if (a->key > b->key) {
        return 1;
    }
    return a->index - b->index;
}
