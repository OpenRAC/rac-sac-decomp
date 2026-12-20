/* ExplosiveBee_SetTargetEntity__FP4MobyPC25SwarmManager_TargetEntity17BeeMineTargetType -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies a target entity record (two float pairs and an int) into the bee vars
 * block of the moby, then stores the target type.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/shared/LEVEL_01_170120.c.
 */

typedef struct TargetEntity {
    float f[2];     /* 0x00 */
    float g[2];     /* 0x08 */
    int   n;        /* 0x10 */
} TargetEntity;

typedef struct BeeVars {
    char         pad_00[0x18];
    TargetEntity target;    /* 0x18 */
    char         pad_2C[0x28];
    int          type;      /* 0x54 */
} BeeVars;

typedef struct Moby {
    char         pad_00[0x58];
    BeeVars     *vars;      /* 0x58 */
} Moby;

void ExplosiveBee_SetTargetEntity__FP4MobyPC25SwarmManager_TargetEntity17BeeMineTargetType(
    Moby *self,
    TargetEntity *src,
    int type)
{
    BeeVars *vars = self->vars;

    vars->target = *src;
    vars->type = type;
}
