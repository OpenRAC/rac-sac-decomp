/* Kingpin_ShouldFail__FP4Moby -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether losing the guards may fail the mission now: not while the kingpin
 * follows Jack, has caught Clank, or has already stopped on his path.
 */

typedef struct State {
    char pad_00[0xC];
} State;

typedef struct KingpinVars {
    char pad_00[0xEC];
    State *current;                 /* 0xEC */
    char pad_F0[0x1C];
    State walkPath;                 /* 0x10C */
    char pad_118[0x1C];
    State followJack;               /* 0x134 */
    State capturedClank;            /* 0x140 */
} KingpinVars;

typedef struct Moby {
    char pad_00[0x58];
    KingpinVars *vars;              /* 0x58 */
} Moby;

extern int GetWalkSpeed__21KingpinState_WalkPath(State *self);

int Kingpin_ShouldFail__FP4Moby(Moby *self)
{
    KingpinVars *vars = self->vars;

    if (vars->current == &vars->followJack || vars->current == &vars->capturedClank)
        return 0;
    if (vars->current == &vars->walkPath && GetWalkSpeed__21KingpinState_WalkPath(vars->current) == 1)
        return 0;
    return 1;
}
