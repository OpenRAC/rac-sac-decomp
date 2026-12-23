/* GetDesiredState__10HBA_Reinit -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Leaves the state once the animation is done and the henchbot faces the way
 * it was placed in the level.
 */

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct Moby {
    VEC4 right;              /* 0x00 */
    VEC4 up;                 /* 0x10 */
    VEC4 forward;            /* 0x20 */
    char pad_30[0x28];
    struct BotState *state;  /* 0x58 */
} Moby;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby; /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;
    StateMachine *machine; /* 0x04 */
} State;

typedef struct BotState {
    char pad_000[0x120];
    State *next; /* 0x120 */
} BotState;

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern MATRIX4 *LEVEL_GetBackupMobyMatrix__FPC4Moby(const Moby *moby);

State *GetDesiredState__10HBA_Reinit(State *self)
{
    Moby *moby = self->machine->moby;
    BotState *state = moby->state;

    if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
        MATRIX4 *start = LEVEL_GetBackupMobyMatrix__FPC4Moby(moby);

        if (moby->forward.x * start->row[2].x + moby->forward.z * start->row[2].z >= 0.97f) {
            return state->next;
        }
    }
    return self;
}
