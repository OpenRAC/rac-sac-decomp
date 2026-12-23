/* Elevator_CheckActivate__FP4Moby -- 244 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the player on the elevator sets it going: by its button if it
 * has one, else by standing near enough to its centre.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct ElevatorParams {
    char pad_00[0x18];
    float activateDistance;                 /* 0x18 */
} ElevatorParams;

typedef struct ElevatorState {
    char pad_00[8];
    struct Moby *button;                    /* 0x08 */
} ElevatorState;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                               /* 0x30 */
    char pad_40[5];
    unsigned char mode;                     /* 0x45 */
    char pad_46[0xE];
    ElevatorParams *params;                 /* 0x54 */
    ElevatorState *state;                   /* 0x58 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC4 pos;                               /* 0x30 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern int Elevator_IsPlayerOn__FP4Moby(Moby *moby);

static __inline__ int IsNearlyZero(float value)
{
    return __builtin_fabsf(value) <= 0.00001f;
}

static __inline__ float DistanceSquared(const VEC4 *a, const VEC4 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

int Elevator_CheckActivate__FP4Moby(Moby *moby)
{
    ElevatorParams *params = moby->params;
    ElevatorState *state = moby->state;

    if (!Elevator_IsPlayerOn__FP4Moby(moby))
        return 0;
    if (state->button != 0)
        return state->button->mode == 1;
    if ((unsigned char)IsNearlyZero(params->activateDistance))
        return 1;
    return DistanceSquared(&g_pActivePlayer->pos, &moby->pos) <= params->activateDistance;
}
