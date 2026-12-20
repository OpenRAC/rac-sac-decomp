/* PowerupHealth_ParentDestroyed__FP4Moby -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * When the parent is destroyed, the powerup is sent to its bounce state
 * unless a player is already in range to collect it.
 */

extern int PowerupHealth_CheckAllPlayers__FP4Moby(void *moby);
extern void PowerupHealth_InitBounce__FP4Moby(void *moby);

typedef struct PowerupHealthVars {
    char pad_00[0x30];
    int  pad_30;                /* 0x30 */
} PowerupHealthVars;

typedef struct Moby {
    char               pad_00[0x54];
    PowerupHealthVars *vars;    /* 0x54 */
} Moby;

void PowerupHealth_ParentDestroyed__FP4Moby(Moby *self)
{
    if (!PowerupHealth_CheckAllPlayers__FP4Moby(self)) {
        PowerupHealth_InitBounce__FP4Moby(self);
        self->vars->pad_30 = 0;
    }
}
