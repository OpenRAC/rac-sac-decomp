/* CardGadgetBotEvent_SetCameraTarget__FP4Moby -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Aims the camera at the linked moby, slightly offset along the event moby's forward
 * vector, and makes it face along the event moby's up vector.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby Moby;

typedef struct EventState {
    Moby *target;               /* 0x00 */
} EventState;

struct Moby {
    char pad_00[0x10];
    VEC3 forward;               /* 0x10 */
    char pad_1C[0x4];
    VEC3 up;                    /* 0x20 */
    char pad_2C[0x4];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x1C];
    EventState *state;          /* 0x58 */
};

extern void CAMDRIVER_SetTargetPos__FPC4VEC3bfP15ApeGeomInstance(const VEC3 *pos, int snap, float blend, void *instance);
extern void CAMDRIVER_SetTargetFacing__FPC4VEC3(const VEC3 *facing);

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

void CardGadgetBotEvent_SetCameraTarget__FP4Moby(Moby *self)
{
    VEC3 pos;

    Copy(&pos, &self->state->target->pos);
    AddScaled(&pos, &pos, &self->forward, 0.0625f);
    CAMDRIVER_SetTargetPos__FPC4VEC3bfP15ApeGeomInstance(&pos, 0, 0.0f, 0);
    CAMDRIVER_SetTargetFacing__FPC4VEC3(&self->up);
}
