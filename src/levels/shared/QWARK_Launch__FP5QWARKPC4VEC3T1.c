/* QWARK_Launch__FP5QWARKPC4VEC3T1 -- 388 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Throws Qwark into the air with the given velocity. He faces the given
 * direction, or the way he flies without one, and enters his launch state.
 * The facing is made a unit vector separately in each case, and a given direction leaves
 * its y as it was, as in the original code.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct State {
    int field_00;                           /* 0x00 */
    int field_04;                           /* 0x04 */
    const void *vtbl;                       /* 0x08 */
} State;

typedef struct StateMachine { char pad_00[0x14]; } StateMachine;

typedef struct QWARK {
    char pad_000[0x20];
    VEC3 forward;                           /* 0x020 */
    char pad_02C[0x80];
    VEC3 velocity;                          /* 0x0AC */
    char pad_0B8[0x50];
    VEC3 facing;                            /* 0x108 */
    char pad_114[0x9A4];
    StateMachine states;                    /* 0xAB8 */
    char pad_ACC[0xD4];
    State launch;                           /* 0xBA0 */
} QWARK;

extern float sqrtf(float x);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void CopyFlat(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->z = in->z;
}

/* Makes v a unit vector; one that is too short becomes the fallback. */
static __inline__ void NormalizeOr(VEC3 *v, const VEC3 *fallback)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;

    if (lengthSq < 9.53674316e-07f) {
        v->x = fallback->x;
        v->y = fallback->y;
        v->z = fallback->z;
    } else {
        float length = sqrtf(lengthSq);
        float scale =
            1.0f / length;

        v->x = scale * v->x;
        v->y = scale * v->y;
        v->z = scale * v->z;
    }
}

void QWARK_Launch__FP5QWARKPC4VEC3T1(QWARK *self, const VEC3 *velocity, const VEC3 *direction)
{
    Copy(&self->velocity, velocity);
    if (direction != 0) {
        CopyFlat(&self->facing, direction);
        NormalizeOr(&self->facing, &self->forward);
    } else {
        CopyFlat(&self->facing, &self->velocity);
        self->facing.y = 0.0f;
        NormalizeOr(&self->facing, &self->forward);
    }
    SetActiveState__12StateMachineP5State(&self->states, &self->launch);
}
