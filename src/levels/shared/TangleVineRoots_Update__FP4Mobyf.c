/* TangleVineRoots_Update__FP4Mobyf -- 620 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Follows the object the roots stand on and grows them out, holds them and shrinks them away again.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct MoverMoby {
    struct Moby *moby;              /* 0x00 */
} MoverMoby;

typedef struct RootsState {
    float scale;                    /* 0x00 */
    MoverMoby mover;                /* 0x04 */
} RootsState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    struct RootsState *state;            /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
} Moby;

extern void MOVERMOBY_UpdateMoverMoby__FP9MoverMoby(MoverMoby *mover);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

static __inline__ void Scale(VEC4 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void ScaleAxes(MATRIX4 *m, float scale)
{
    Scale(&m->right, scale);
    Scale(&m->up, scale);
    Scale(&m->forward, scale);
}

void TangleVineRoots_Update__FP4Mobyf(Moby *self, float deltaTime)
{
    RootsState *state = self->state;

    if (state->mover.moby != 0) {
        MOVERMOBY_UpdateMoverMoby__FP9MoverMoby(&state->mover);
    } else {
        ScaleAxes(&self->matrix, 1.0f / state->scale);
    }
    self->timer -= deltaTime;
    switch (self->mode) {
    case 0:
        if (self->timer <= 0.0f) {
            self->mode = 2;
            self->timer = 0.5f;
        }
        break;
    case 1:
        state->scale = (1.0f - self->timer * 2.0f) * 5.0f;
        if (self->timer <= 0.0f) {
            self->mode = 0;
            self->timer = 6.0f;
        }
        break;
    case 2:
        state->scale = (self->timer * 2.0f + 0.01f) * 5.0f;
        if (self->timer <= 0.0f) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }
        break;
    }
    ScaleAxes(&self->matrix, state->scale);
}
