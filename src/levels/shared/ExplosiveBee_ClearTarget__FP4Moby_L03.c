/* ExplosiveBee_ClearTarget__FP4Moby -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the bee's target state and tells the swarm manager to detarget it.
 *
 * Adapted from OpenRAC/rac-sac-decomp src/levels/shared/ExplosiveBee_SetTarget__FP4MobyT017BeeMineTargetType_L03.c.
 */

extern void SwarmManager_Detarget__FP4MobyUi(void *moby, unsigned int index);

typedef struct BeeVars {
    char          pad_00[0x18];
    int           clear;        /* 0x18 */
    char          pad_1C[4];    /* 0x1C */
    char          pad_20[0x18];
    unsigned int  manager_index;/* 0x38 */
    void         *manager;      /* 0x3C */
    char          pad_40[0x14];
    int           type;         /* 0x54 */
} BeeVars;

typedef struct Moby {
    char          pad_00[0x58];
    BeeVars      *vars;         /* 0x58 */
} Moby;

void ExplosiveBee_ClearTarget__FP4Moby(Moby *self)
{
    BeeVars *vars = self->vars;

    vars->clear = -1;
    vars->type = 0;
    SwarmManager_Detarget__FP4MobyUi(vars->manager, vars->manager_index);
}
