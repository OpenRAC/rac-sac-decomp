/* Update__16GCSHIP_StunState -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears a byte and sets a word to -1 in the ship record; returns 0 once the
 * ship animation is done, else -1.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_1378D0.c.
 */

typedef struct {
    char pad00[0x160];
    unsigned char flag;     /* 0x160 */
    char pad161[3];
    int index;              /* 0x164 */
} Rec;

typedef struct GCSHIP_StunState GCSHIP_StunState;

extern Rec g_gcship;
extern int GCSHIP_AnimIsDone__Fv(void);

int Update__16GCSHIP_StunState(GCSHIP_StunState *self)
{
    int r = -1;

    g_gcship.index = -1;
    g_gcship.flag = 0;
    if (GCSHIP_AnimIsDone__Fv() != 0)
        r = 0;
    return r;
}
