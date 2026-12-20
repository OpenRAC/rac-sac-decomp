/* GetDesiredState__10PirateIdle -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks the desired state of the pirate's idle state: while the target's
 * position lies inside the trigger collection the default desired state of
 * the machine is taken, otherwise the idle state itself is kept.
 *
 * Adapted from rac5-sm-decomp src/levels/09_inside_clank/LEVEL_09_182880.c.
 */

extern void *GetDesiredStateDefault__12StateMachine(void *machine);
extern void *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern int TriggerCollection_CheckPointInside__FPC4MobyPC4VEC3(const void *collection, const void *point);

void *GetDesiredState__10PirateIdle(void *self)
{
    char *moby = *(char **)(*(char **)((char *)self + 0x4) + 0x10);
    char *rec = *(char **)(moby + 0x58);
    void *pos;

    pos = ENEMYTARGET_GetTargetPos__FUi(*(unsigned int *)(rec + 0x34));
    if (TriggerCollection_CheckPointInside__FPC4MobyPC4VEC3(*(void **)(rec + 0x28), pos) != 0)
        return GetDesiredStateDefault__12StateMachine(*(void **)((char *)self + 0x4));
    return self;
}
