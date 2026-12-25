/* CanActivate__16BoltThief_Attack -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the mode of the thief is 3. The distance to the target is
 * also requested, but its result is not used.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct BoltThiefState {
    char pad_00[0x54];
    int mode;                   /* 0x54 */
} BoltThiefState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x1C];
    BoltThiefState *state;      /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0xC];
    void *data;                 /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct BoltThief_Attack {
    int unk_00;
    StateMachine *machine;      /* 0x04 */
} BoltThief_Attack;

extern float ENEMYTARGET_GetTargetDistSq__FUiPC4VEC3(unsigned int target, const VEC3 *pos);

int CanActivate__16BoltThief_Attack(BoltThief_Attack *self)
{
    Moby *moby = self->machine->moby;

    ENEMYTARGET_GetTargetDistSq__FUiPC4VEC3(0, &moby->pos);
    return moby->state->mode == 3;
}
