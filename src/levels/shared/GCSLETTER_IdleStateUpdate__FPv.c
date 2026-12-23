/* GCSLETTER_IdleStateUpdate__FPv -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps an idle letter facing the way it flies, upright for the camera, and
 * starts its flight away once its time on the screen has run out.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX43 {
    VEC3 row[4];
} MATRIX43;

typedef struct GCSLETTER_Actor {
    struct GCSLETTER_Actor *next;           /* 0x000 */
    int state;                              /* 0x004 */
    float timer;                            /* 0x008 */
    char pad_00C[0x60];
    MATRIX43 matrix;                        /* 0x06C */
    char pad_09C[0x19C];
    float timeLeft;                         /* 0x238 */
} GCSLETTER_Actor;

typedef struct StateInfo {
    int unk_00;                             /* 0x00 */
    void (*destroy)(GCSLETTER_Actor *self); /* 0x04 */
    void (*enter)(GCSLETTER_Actor *self);   /* 0x08 */
    void (*leave)(GCSLETTER_Actor *self);   /* 0x0C */
    int unk_10[3];                          /* 0x10 */
} StateInfo;

typedef struct StateTable {
    const StateInfo *states;                /* 0x00 */
} StateTable;

extern StateTable D_L24_0025B800;
extern MATRIX43 D_L24_003A30A8;

extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(VEC3 *up, VEC3 *left, const VEC3 *forward,
    const VEC3 *upHint, const VEC3 *fallback);

static __inline__ void VEC_Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ const VEC3 *CameraUp(const MATRIX43 *camera)
{
    return &camera->row[1];
}

/* Builds a frame around a forward axis. */
static __inline__ void MakeLookAt(MATRIX43 *out, const VEC3 *forward, const VEC3 *upHint,
    const VEC3 *fallback)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(&out->row[0], &out->row[1], forward, upHint, fallback);
    VEC_Copy(&out->row[2], forward);
}

static __inline__ void ChangeState(GCSLETTER_Actor *self, int state)
{
    const StateInfo *info = &D_L24_0025B800.states[self->state];

    if (info->leave != 0) {
        info->leave(self);
    }
    self->state = state;
    info = &D_L24_0025B800.states[state];
    if (info->enter != 0) {
        info->enter(self);
    }
}

void GCSLETTER_IdleStateUpdate__FPv(GCSLETTER_Actor *self)
{
    self->timer -= 1.0f;
    MakeLookAt(&self->matrix, &self->matrix.row[2], CameraUp(&D_L24_003A30A8), &self->matrix.row[0]);
    if (self->timeLeft < 0.0f) {
        ChangeState(self, 1);
    }
}
