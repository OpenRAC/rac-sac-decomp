/* Begin__22ReaperBeast_SuperVomit -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the vomit state words in the boss's state block, fetches the target
 * position into the block and then begins the fire-projectile substate.
 */

extern void ENEMYTARGET_GetTargetPos__FUiP4VEC3(unsigned int target, void *pos);
extern void Begin__19ArenaFireProjectile(char *self);

void Begin__22ReaperBeast_SuperVomit(char *self)
{
    char *block;

    block = *(char **)(*(char **)(self + 0x4) + 0xC);
    *(unsigned char *)(block + 0x38) = 0;
    *(int *)(block + 0x30) = 0;
    *(int *)(block + 0x34) = 0;
    ENEMYTARGET_GetTargetPos__FUiP4VEC3(0, block + 0x20);
    Begin__19ArenaFireProjectile(self);
}
