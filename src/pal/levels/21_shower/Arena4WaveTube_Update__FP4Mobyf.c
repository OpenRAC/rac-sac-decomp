/* Arena4WaveTube_Update__FP4Mobyf -- 1892 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the wave tube's two doors: swings them open or shut about their
 * hinges from the stored closed matrices, and counts down the delay that
 * follows closing.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;              /* 0x00 */
    VEC4 up;                 /* 0x10 */
    VEC4 fwd;                /* 0x20 */
    VEC4 pos;                /* 0x30 */
} MATRIX4;

typedef struct TubeDoors {
    MATRIX4 *left;           /* 0x00 */
    MATRIX4 *right;          /* 0x04 */
} TubeDoors;

typedef struct WaveTubeState {
    MATRIX4 left;            /* 0x00 */
    MATRIX4 right;           /* 0x40 */
    float leftAngle;         /* 0x80 */
    float rightAngle;        /* 0x84 */
} WaveTubeState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;      /* 0x45 */
    char pad_46[0x54 - 0x46];
    TubeDoors *params;       /* 0x54 */
    WaveTubeState *state;    /* 0x58 */
    char pad_5C[0x70 - 0x5C];
    float timer;             /* 0x70 */
} Moby;

enum {
    TUBE_READY = 0,
    TUBE_COOLDOWN = 1,
    TUBE_OPENING = 2,
    TUBE_OPEN = 3,
    TUBE_CLOSING = 4
};

#define OPEN_ANGLE 1.04719758f
#define SWING_STEP (80.0f * 3.14159265f / 180.0f * (1.0f / 50.0f))

extern void VEC_rotateMatrix4AroundY__FP7MATRIX4f(MATRIX4 *matrix, float angle);

/* Copies a matrix, the forward row first. */
static __inline__ void CopyMatrix(MATRIX4 *d, const MATRIX4 *s)
{
    d->fwd.x = s->fwd.x;
    d->fwd.y = s->fwd.y;
    d->fwd.z = s->fwd.z;
    d->fwd.w = s->fwd.w;
    d->right.x = s->right.x;
    d->right.y = s->right.y;
    d->right.z = s->right.z;
    d->right.w = s->right.w;
    d->up.x = s->up.x;
    d->up.y = s->up.y;
    d->up.z = s->up.z;
    d->up.w = s->up.w;
    d->pos.x = s->pos.x;
    d->pos.y = s->pos.y;
    d->pos.z = s->pos.z;
    d->pos.w = s->pos.w;
}

/* Copies a position. */
static __inline__ void CopyPosition(VEC3 *d, const VEC3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

void Arena4WaveTube_Update__FP4Mobyf(Moby *self, float dt)
{
    WaveTubeState *state = self->state;
    TubeDoors doors = { self->params->left, self->params->right };
    VEC3 pos;

    switch (self->mode) {
    case TUBE_COOLDOWN:
        self->timer -= 1.0f;
        if (self->timer <= 0.0f) {
            self->timer = 0.0f;
            self->mode = TUBE_READY;
        }
        break;
    case TUBE_OPENING:
        CopyMatrix(doors.left, &state->left);
        CopyPosition(&pos, (VEC3 *)&doors.left->pos);
        VEC_rotateMatrix4AroundY__FP7MATRIX4f(doors.left, state->leftAngle);
        CopyPosition((VEC3 *)&doors.left->pos, &pos);
        CopyMatrix(doors.right, &state->right);
        CopyPosition(&pos, (VEC3 *)&doors.right->pos);
        VEC_rotateMatrix4AroundY__FP7MATRIX4f(doors.right, state->rightAngle);
        CopyPosition((VEC3 *)&doors.right->pos, &pos);
        state->rightAngle += SWING_STEP;
        state->leftAngle -= SWING_STEP;
        if (state->rightAngle > OPEN_ANGLE && state->leftAngle < -OPEN_ANGLE) {
            state->leftAngle = -OPEN_ANGLE;
            state->rightAngle = OPEN_ANGLE;
            self->mode = TUBE_OPEN;
            CopyMatrix(doors.left, &state->left);
            CopyPosition(&pos, (VEC3 *)&doors.left->pos);
            VEC_rotateMatrix4AroundY__FP7MATRIX4f(doors.left, -OPEN_ANGLE);
            CopyPosition((VEC3 *)&doors.left->pos, &pos);
            CopyMatrix(doors.right, &state->right);
            CopyPosition(&pos, (VEC3 *)&doors.right->pos);
            VEC_rotateMatrix4AroundY__FP7MATRIX4f(doors.right, OPEN_ANGLE);
            CopyPosition((VEC3 *)&doors.right->pos, &pos);
        }
        break;
    case TUBE_OPEN:
        break;
    case TUBE_CLOSING:
        CopyMatrix(doors.left, &state->left);
        CopyPosition(&pos, (VEC3 *)&doors.left->pos);
        VEC_rotateMatrix4AroundY__FP7MATRIX4f(doors.left, state->leftAngle);
        CopyPosition((VEC3 *)&doors.left->pos, &pos);
        CopyMatrix(doors.right, &state->right);
        CopyPosition(&pos, (VEC3 *)&doors.right->pos);
        VEC_rotateMatrix4AroundY__FP7MATRIX4f(doors.right, state->rightAngle);
        CopyPosition((VEC3 *)&doors.right->pos, &pos);
        state->rightAngle -= SWING_STEP;
        state->leftAngle += SWING_STEP;
        if (state->rightAngle < 0.0f && state->leftAngle > 0.0f) {
            state->rightAngle = 0.0f;
            state->leftAngle = 0.0f;
            CopyMatrix(doors.left, &state->left);
            CopyMatrix(doors.right, &state->right);
            self->timer = 37.0f;
            self->mode = TUBE_COOLDOWN;
        }
        break;
    }
}
