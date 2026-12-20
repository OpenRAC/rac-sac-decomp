/* GLOBALVARS_RemoveGadgetFromOrder__FUi -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Removes a value from the 40-entry id list by shifting the tail down,
 * shrinking the count and clearing the freed slot.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0277E8.c.
 */

typedef struct {
    char pad00[0x48];           /* 0x00 */
    unsigned int ids[40];       /* 0x48 */
    unsigned int count;         /* 0xE8 */
} GVIdTable;

extern GVIdTable *pGV;
extern void *memcpy(void *dst, const void *src, unsigned int n);

static __inline__ void Dec(unsigned int *p)
{
    *p = *p - 1;
}

int GLOBALVARS_RemoveGadgetFromOrder__FUi(unsigned int value)
{
    unsigned int i;
    unsigned int next;

    i = 0;
    do {
        next = i + 1;
        if (pGV->ids[i] == value && pGV->count != next) {
            memcpy(&pGV->ids[i], &pGV->ids[i + 1], pGV->count - i - 1);
            Dec(&pGV->count);
            pGV->ids[pGV->count] = 0xFFFFFFFF;
            return 1;
        }
        i = next;
    } while (i < 40);
    return 0;
}
