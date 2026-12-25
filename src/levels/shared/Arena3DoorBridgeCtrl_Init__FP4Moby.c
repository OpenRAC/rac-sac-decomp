/* Arena3DoorBridgeCtrl_Init__FP4Moby -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Remembers where the linked gate and bridge start and clears the state of both.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby Moby;

typedef struct DoorBridgeParams {
    Moby *gate;                     /* 0x00 */
    Moby *bridge;                   /* 0x04 */
} DoorBridgeParams;

typedef struct DoorBridgeState {
    VEC3 start[2];                  /* 0x00 */
    char pad_18[0x18];
    unsigned char gateState;        /* 0x30 */
    unsigned char bridgeState;      /* 0x31 */
} DoorBridgeState;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x18];
    DoorBridgeParams *params;       /* 0x54 */
    DoorBridgeState *state;         /* 0x58 */
};

static __inline__ void CopyVec(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

int Arena3DoorBridgeCtrl_Init__FP4Moby(Moby *self)
{
    DoorBridgeParams *params = self->params;
    DoorBridgeState *state = self->state;

    CopyVec(&state->start[0], &params->gate->pos);
    CopyVec(&state->start[1], &params->bridge->pos);
    state->gateState = 0;
    state->bridgeState = 0;
    return 1;
}
