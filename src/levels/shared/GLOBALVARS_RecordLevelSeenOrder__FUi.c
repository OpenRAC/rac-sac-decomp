/* GLOBALVARS_RecordLevelSeenOrder__FUi -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Appends a one-byte level id to the seen-order list unless the list is
 * full (100 entries) or the id is already present. Returns 1 when added.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0275A0.c.
 */

typedef struct {
    char pad_00[0xE40];
    unsigned char ids[0x80];    /* 0xE40 */
    unsigned char count;        /* 0xEC0 */
} SeenList;

extern SeenList *pGV;

int GLOBALVARS_RecordLevelSeenOrder__FUi(unsigned int id)
{
    unsigned int i;
    unsigned int n;
    unsigned int k;
    SeenList *L;

    if (pGV->count >= 0x64) {
        return 0;
    }
    for (i = 0; i < pGV->count; i++) {
        if (pGV->ids[i] == id) {
            return 0;
        }
    }
    L = pGV;
    n = L->count;
    k = n++;
    L->count = n;
    L->ids[k] = id;
    return 1;
}
