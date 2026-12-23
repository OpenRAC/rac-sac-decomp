/* CanActivate__13MissileLaunch -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the player's target is inside the launcher's range band: farther
 * than the range less its margin and nearer than the range plus its margin.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;                     /* 0x00 */
    StateMachine *machine;          /* 0x04 */
} State;

typedef struct PLAYER {
    char pad_00[0x2A4];
    unsigned int target;            /* 0x2A4 */
} PLAYER;

typedef struct LaunchRange {
    float min;                      /* 0x00 */
    float max;                      /* 0x04 */
    float margin;                   /* 0x08 */
} LaunchRange;

extern PLAYER *g_pActivePlayer;
extern LaunchRange D_L11_002C5C40;
extern float ENEMYTARGET_GetTargetDistSq__FUiPC4VEC3(unsigned int target, const VEC3 *pos);

int CanActivate__13MissileLaunch(State *self)
{
    float distSq = ENEMYTARGET_GetTargetDistSq__FUiPC4VEC3(g_pActivePlayer->target,
                                                          &self->machine->moby->pos);
    float min = D_L11_002C5C40.min - D_L11_002C5C40.margin;

    if (distSq > min * min) {
        float max = D_L11_002C5C40.max + D_L11_002C5C40.margin;

        if (distSq < max * max)
            return 1;
    }
    return 0;
}
