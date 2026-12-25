/* GetDesiredState__21OperaAlienSmallLaunch -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the alien in its launch until it is down at the ground; then it joins the wave
 * and leaves the state. The state that the machine proposes is asked for but not used.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct State {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
} State;

extern void OperaAlienSmall_SpawnInWave__FP4Moby(Moby *self);
extern State *GetDesiredStateDefault__12StateMachine(StateMachine *self);

State *GetDesiredState__21OperaAlienSmallLaunch(State *self)
{
    if (self->machine->moby->matrix.row[3].y <= 0.0f) {
        OperaAlienSmall_SpawnInWave__FP4Moby(self->machine->moby);
        GetDesiredStateDefault__12StateMachine(self->machine);
        return 0;
    }
    return self;
}
