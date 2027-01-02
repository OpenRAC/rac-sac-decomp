/* Arena1CameraStand_Update__FP4Mobyf -- 652 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Swings the camera stand between its centre and its two end angles with a
 * spring, pausing each time it arrives.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct CameraStandParams {
    MATRIX4 *camera;                        /* 0x00 */
} CameraStandParams;

typedef struct CameraStandState {
    float angle;                            /* 0x00 */
    float velocity;                         /* 0x04 */
} CameraStandState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;                     /* 0x45 */
    char pad_46[0x54 - 0x46];
    CameraStandParams *params;              /* 0x54 */
    CameraStandState *state;                /* 0x58 */
    char pad_5C[0x70 - 0x5C];
    float timer;                            /* 0x70 */
} Moby;

extern float D_L03_003D5AD0;
extern float Arena1CameraStand_GetPauseTime__Fv(void);
extern void VEC_rotateMatrix4AroundYNoTranslate__FP7MATRIX4f(MATRIX4 *matrix, float angle);

static __inline__ int IsNear(float a, float b)
{
    int near = 1;

    if (!(__builtin_fabsf(a - b) <= 0.00001f)) near = 0;
    return near;
}

/* Brings an angle that left -pi..pi by less than a turn back into it. */
static __inline__ float WrapAngle(float angle)
{
    if (angle > 3.1415927f) angle -= 6.2831855f;
    else if (angle < -3.1415927f) angle += 6.2831855f;
    return angle;
}

/* Critically damped spring towards an angle. */
static __inline__ float SpringAngle(float angle, float target, float *velocity, float stiffness, float decay)
{
    float offset = WrapAngle(angle - target);
    float step = (*velocity + offset * stiffness) * decay;
    float moved = step + offset * decay;

    *velocity = step - moved * stiffness;
    return WrapAngle(moved + target);
}

void Arena1CameraStand_Update__FP4Mobyf(Moby *self, float dt)
{
    CameraStandParams *params = self->params;
    CameraStandState *state = self->state;
    MATRIX4 *camera;
    float target;
    float previous;
    unsigned char arrived;

    self->timer -= 1.0f / 25.0f;
    if (self->timer > 0.0f) return;

    target = 0.0f;
    if (self->mode == 0) {
        arrived = IsNear(state->angle, target);
        if (arrived) {
            self->mode = 1;
            self->timer = Arena1CameraStand_GetPauseTime__Fv();
            return;
        }
    } else if (self->mode == 1) {
        target = 0.628318f;
        arrived = IsNear(state->angle, target);
        if (arrived) {
            self->mode = 2;
            self->timer = Arena1CameraStand_GetPauseTime__Fv();
            return;
        }
    } else if (self->mode == 2) {
        target = -0.628318f;
        arrived = IsNear(state->angle, target);
        if (arrived) {
            self->mode = 1;
            self->timer = Arena1CameraStand_GetPauseTime__Fv();
            return;
        }
    }
    previous = state->angle;
    state->angle = SpringAngle(previous, target, &state->velocity, 4.5f * (1.0f / 50.0f), D_L03_003D5AD0);
    VEC_rotateMatrix4AroundYNoTranslate__FP7MATRIX4f(params->camera, state->angle - previous);
    camera = params->camera;
    camera->row[0].w = 0.0f;
    camera->row[1].w = 0.0f;
    camera->row[2].w = 0.0f;
    camera->row[3].w = 1.0f;
}
