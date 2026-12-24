/* Lvl04GondalaCombatCtrl_GetWaveEnemyCount__FP4MobyUi -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts the enemies of a wave. As in the retail code, each of the three kinds is
 * counted by a loop that only adds one per enemy.
 */

typedef struct CombatCtrlParams {
    char pad_00[0x19];
    unsigned char delays[4];        /* 0x19 */
    unsigned char henchbots[4];     /* 0x1D */
    unsigned char eliteHenchbots[4];    /* 0x21 */
    unsigned char expats[4];        /* 0x25 */
} CombatCtrlParams;

typedef struct Moby {
    char pad_00[0x54];
    CombatCtrlParams *params;       /* 0x54 */
} Moby;

int Lvl04GondalaCombatCtrl_GetWaveEnemyCount__FP4MobyUi(Moby *self, unsigned int wave)
{
    CombatCtrlParams *params = self->params;
    int count = 0;
    unsigned int i;

    for (i = 0; i < params->henchbots[wave]; i++)
        count++;
    for (i = 0; i < params->eliteHenchbots[wave]; i++)
        count++;
    for (i = 0; i < params->expats[wave]; i++)
        count++;
    return count;
}
