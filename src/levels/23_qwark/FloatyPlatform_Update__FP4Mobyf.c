/* FloatyPlatform_Update__FP4Mobyf -- 572 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Bobs the floating platform: turns its phase, sways it sideways and up and down, sinks
 * it on its spring when the player lands on it, carries the player along and tilts it.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct MATRIX4 { VEC3 left; float lw; VEC3 up; float uw; VEC3 at; float aw; VEC3 pos; float pw; } MATRIX4;
struct Moby;
typedef struct ApeGeomDef { char data[4]; } ApeGeomDef;

typedef struct MobyForm {
    int field_00;
    const ApeGeomDef *geom;         /* 0x04 */
    char pad_08[0xC];
    void *field_14;                 /* 0x14 */
    char pad_18[8];
    unsigned int id;                /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    int field_00;
    const MobyForm *forms;          /* 0x04 */
    int field_08;
    struct Moby *mobys;             /* 0x0C */
    char pad_10[0x20];
    unsigned int id;                /* 0x30 */
    char pad_34[8];
    unsigned int mobyCount;         /* 0x3C */
} MobyType;

typedef struct Moby {
    MATRIX4 mat;                    /* 0x00 */
    const MobyType *type;           /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char state;            /* 0x45 */
    unsigned char substate;         /* 0x46 */
    unsigned char field_47;
    char pad_48[0xC];
    void *data;                     /* 0x54 */
    void *vars;                     /* 0x58 */
    unsigned int group;             /* 0x5C */
    char pad_60[4];
    union {
        unsigned int flags;         /* 0x64 */
        struct { unsigned char low; } flagBytes;
    } u;
    char pad_68[8];
    float timer;                    /* 0x70 */
    char pad_74[0xC];
} Moby;

typedef struct SpringCoeff { float xx, xv, vx, vv; } SpringCoeff;

typedef struct FloatyPlatformState {
    char pad_00[0x18];
    VEC3 offset;                    /* 0x18 */
    float bobSpeed;                 /* 0x24 */
    float bob;                      /* 0x28 */
    SpringCoeff spring;             /* 0x2C */
    float stepCos;                  /* 0x3C */
    float stepSin;                  /* 0x40 */
    float phaseSin;                 /* 0x44 */
    float phaseCos;                 /* 0x48 */
} FloatyPlatformState;

typedef struct FloatyPlatformParams {
    float tilt[8];                  /* 0x00 */
    float stiffness;                /* 0x20 */
    float damping;                  /* 0x24 */
    float landSpeed;                /* 0x28 */
    float stepAngle;                /* 0x2C */
    float swayRadius;               /* 0x30 */
    float height;                   /* 0x34 */
} FloatyPlatformParams;

typedef struct PLAYER {
    char pad_000[0x22C];
    const Moby *ground;             /* 0x22C */
    char pad_230[0x34];
    unsigned int flags;             /* 0x264 */
    char pad_268[0x64];
    float floorY;                   /* 0x2CC */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern const MATRIX4 *LEVEL_GetBackupMobyMatrix__FPC4Moby(const Moby *moby);
extern void MU_UnderdampedSpringSetup__FP11SpringCoefffff(SpringCoeff *spring, float stiffness, float damping, float step);

extern void GU_TiltyPlatform__FP4MobyPC7MATRIX4P7MATRIX4P4VEC3fffffffff(Moby *moby, const MATRIX4 *base, MATRIX4 *matrix, VEC3 *velocity,
    float a, float b, float c, float d, float e, float f, float g, float h, float i);

/* Turns a point around the origin. */
static __inline__ void Turn(float *x, float *y, float c, float s)
{
    float nx = *x * c - *y * s;
    float ny = *y * c + *x * s;

    *y = ny;
    *x = nx;
}

static __inline__ void Transform(float *x, float *v, float xx, float xv, float vx, float vv)
{
    float nx = xx * *x + xv * *v;
    float nv = vx * *x + vv * *v;

    *v = nv;
    *x = nx;
}

static __inline__ void ApplySpring(float *x, float *v, const SpringCoeff *c)
{
    Transform(x, v, c->xx, c->xv, c->vx, c->vv);
}

static __inline__ int IsNear(float a, float b, float tolerance)
{
    return __builtin_fabsf(a - b) <= tolerance;
}

void FloatyPlatform_Update__FP4Mobyf(Moby *self, float dt)
{
    FloatyPlatformParams *params = self->data;
    FloatyPlatformState *state = self->vars;
    const MATRIX4 *base = LEVEL_GetBackupMobyMatrix__FPC4Moby(self);
    PLAYER *player = g_pActivePlayer;
    float height = 0.0f;
    float oldY;

    if (self->state == 0) {
        Turn(&state->phaseSin, &state->phaseCos, state->stepCos, state->stepSin);
        state->offset.z += state->phaseCos * params->swayRadius;
        state->offset.x += state->phaseSin * params->swayRadius;
        height = state->phaseCos * params->height;
        if (player->ground == self && (player->flags & 2)) {
            unsigned char isNear = IsNear(self->mat.pos.y - height, base->pos.y, 0.1f);

            if (isNear) {
                MU_UnderdampedSpringSetup__FP11SpringCoefffff(&state->spring, params->stiffness, params->damping, dt);
                state->bobSpeed = params->landSpeed;
            }
            self->state = 1;
        }
    } else if (self->state == 1) {
        if (player->ground != self || !(player->flags & 2))
            self->state = 0;
    }

    oldY = self->mat.pos.y;
    ApplySpring(&state->bob, &state->bobSpeed, &state->spring);
    self->mat.pos.y = base->pos.y + state->bob + height;
    if (self->state == 1)
        player->floorY += self->mat.pos.y - oldY;
    GU_TiltyPlatform__FP4MobyPC7MATRIX4P7MATRIX4P4VEC3fffffffff(self, base, &self->mat, &state->offset,
        params->tilt[0], params->tilt[1], params->tilt[2], params->tilt[3], 0.3f,
        params->tilt[4], params->tilt[5], params->tilt[6], params->tilt[7]);
}
