/* LOADER_inTieIgnoreList__FUsUsPUs -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks a tie up in the ignore list, starting where the previous search ended,
 * and remembers the position of the entry it finds.
 */

typedef struct LOADER_IgnoreData {
    unsigned short group;                     /* 0x00 */
    unsigned short index;                     /* 0x02 */
} LOADER_IgnoreData;

typedef struct IgnoreArray {
    LOADER_IgnoreData *items;                 /* 0x00 */
    unsigned short count;                     /* 0x04 */
    unsigned short capacity;                  /* 0x06 */
} IgnoreArray;

extern IgnoreArray *s_pIgnoreTieData;

static __inline__ unsigned int Count(const IgnoreArray *self)
{
    return self->count;
}

static __inline__ LOADER_IgnoreData *At(IgnoreArray *self, unsigned int i)
{
    return &self->items[i];
}

int LOADER_inTieIgnoreList__FUsUsPUs(unsigned short group, unsigned short index, unsigned short *next)
{
    int found = 0;
    unsigned int i;
    short start;

    if (s_pIgnoreTieData == 0)
        return 0;

    if (*next >= Count(s_pIgnoreTieData))
        start = 0;
    else
        start = *next;
    for (i = start; i < Count(s_pIgnoreTieData); i++) {
        if (At(s_pIgnoreTieData, i)->group == group && At(s_pIgnoreTieData, i)->index == index) {
            *next = i;
            found = 1;
            break;
        }
    }
    return found;
}
