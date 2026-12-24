/* GetDesiredState__9LedgeGrab -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves on to the exit state once the ledge grab has reached its last substate;
 * otherwise stays in the ledge grab.
 */

typedef struct LedgeGrabVars {
    char pad_00[0x10];
    int substate;                   /* 0x10 */
} LedgeGrabVars;

typedef struct StateMachine {
    char pad_00[0x0C];
    LedgeGrabVars *vars;            /* 0x0C */
} StateMachine;

typedef struct LedgeGrab {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
    char pad_08[0x34];
    struct LedgeGrab *exitState;    /* 0x3C */
} LedgeGrab;

LedgeGrab *GetDesiredState__9LedgeGrab(LedgeGrab *self)
{
    if (self->machine->vars->substate == 7)
        return self->exitState;
    return self;
}
