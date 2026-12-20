/* GetDesiredState__15ArenaPathFollow -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks the desired state of the arena path follower. When the follower's
 * machine links back to it and its sub-object's test accepts the current
 * position, the follower itself is kept; otherwise the default desired
 * state of the machine is used.
 *
 * Adapted from rac-sac-decomp src/levels/shared/ENEMYSHARED_PostAnimCallback__FP4Moby.c.
 */

extern void *GetDesiredStateDefault__12StateMachine(void *machine);

typedef int (*ArenaPathTestFn)(void *self);

void *GetDesiredState__15ArenaPathFollow(void *self)
{
    char *sub;

    if (*(void **)(*(char **)((char *)self + 0x4) + 0x4) == self) {
        sub = *(char **)((char *)self + 0x8);
        if (((ArenaPathTestFn)*(void **)(sub + 0x14))((char *)self + *(short *)(sub + 0x10)) != 0)
            return self;
    }
    return GetDesiredStateDefault__12StateMachine(*(void **)((char *)self + 0x4));
}
