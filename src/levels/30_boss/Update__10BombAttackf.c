/* Update__10BombAttackf -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the movement of the boss while the attack runs.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/04_metalis/LEVEL_04_185A38.c.
 */

typedef struct {
    char pad00[0x10];
    int entry;
} ActorInfo;

typedef struct {
    char pad00[0x4];
    ActorInfo *info;
} Actor;

extern void Nefarious_UpdateMovement__FP4Mobyb(int entry, int enabled);

void Update__10BombAttackf(void *context)
{
    Actor *actor = context;
    Nefarious_UpdateMovement__FP4Mobyb(actor->info->entry, 1);
}
