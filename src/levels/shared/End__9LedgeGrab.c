/* End__9LedgeGrab -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shows the player's weapon again at the end of a ledge grab.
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

extern void PLAYER_ShowPlayerWeapon__FP6PLAYERb(int entry, int enabled);

void End__9LedgeGrab(void *context)
{
    Actor *actor = context;
    PLAYER_ShowPlayerWeapon__FP6PLAYERb(actor->info->entry, 1);
}
