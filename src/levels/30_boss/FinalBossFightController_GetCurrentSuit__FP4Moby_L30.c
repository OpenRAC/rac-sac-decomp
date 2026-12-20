/* FinalBossFightController_GetCurrentSuit__FP4Moby -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns one of three suit words from the boss suit table, chosen by the
 * controller's mode; any other mode gives zero.
 *
 * Adapted from rac-sac-decomp src/levels/30_boss/FinalBossFightController_GetClankPackBoneIdx__FP4Moby_L30.c.
 */

struct FinalBossState {
    int pad_00;
    int mode_04;                /* 0x04 */
};

struct FinalBossSuitTable {
    int pad_00;
    int pad_04;
    int suit_08;                /* 0x08 */
    int suit_0c;                /* 0x0C */
    int suit_10;                /* 0x10 */
};

struct FinalBossMoby {
    unsigned char pad_00[0x54];
    struct FinalBossSuitTable *table_54;  /* 0x54 */
    struct FinalBossState *state_58;      /* 0x58 */
};

int FinalBossFightController_GetCurrentSuit__FP4Moby(struct FinalBossMoby *self)
{
    struct FinalBossSuitTable *table;

    table = self->table_54;
    switch (self->state_58->mode_04) {
    case 0:
        return table->suit_08;
    case 2:
        return table->suit_0c;
    case 1:
        return table->suit_10;
    default:
        return 0;
    }
}
