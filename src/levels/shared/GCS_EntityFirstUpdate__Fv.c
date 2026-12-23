/* GCS_EntityFirstUpdate__Fv -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Calls the first-update function of every entity kind that has one.
 */

typedef struct GCS_EntityKind {
    char pad_00[8];
    void (*firstUpdate)(void); /* 0x08 */
    char pad_0C[8];
} GCS_EntityKind;

extern GCS_EntityKind D_L24_0025AB38[9];

void GCS_EntityFirstUpdate__Fv(void)
{
    int i;

    for (i = 0; i < 9; i++) {
        if (D_L24_0025AB38[i].firstUpdate != 0) {
            D_L24_0025AB38[i].firstUpdate();
        }
    }
}
