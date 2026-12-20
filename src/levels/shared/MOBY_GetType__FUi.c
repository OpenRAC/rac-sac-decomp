/* MOBY_GetType__FUi -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Searches the level's moby type table for the type with the given id and
 * returns it, or 0 when no type has that id.
 */

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;                /* 0x30 */
    char pad_34[0x1C];
} MobyType;

typedef struct UberBOG {
    char pad_00[0x34];
    MobyType *mobyTypes;            /* 0x34 */
    unsigned int numMobyTypes;      /* 0x38 */
} UberBOG;

extern UberBOG *G_UberBOG;

MobyType *MOBY_GetType__FUi(unsigned int id)
{
    unsigned int i;

    for (i = 0; i < G_UberBOG->numMobyTypes; i++) {
        if (G_UberBOG->mobyTypes[i].id == id) {
            return &G_UberBOG->mobyTypes[i];
        }
    }
    return 0;
}
