/* WindWall_Term__FP4Moby -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops the positional sound of the object.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/04_metalis/LEVEL_04_185A38.c.
 */

typedef struct {
    char pad00[0xA0];
    int entry;
} ActorInfo;

typedef struct {
    char pad00[0x58];
    ActorInfo *info;
} Actor;

extern void SOUND_StopPositionalSound__FUib(int entry, int enabled);

void WindWall_Term__FP4Moby(void *context)
{
    Actor *actor = context;
    SOUND_StopPositionalSound__FUib(actor->info->entry, 1);
}
