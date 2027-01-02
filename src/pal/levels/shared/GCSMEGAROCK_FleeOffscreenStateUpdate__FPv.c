/* GCSMEGAROCK_FleeOffscreenStateUpdate__FPv -- 756 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Flies a fleeing mega rock ahead for one frame: aims it at a point that moves
 * off screen, speeds it up, rebuilds its matrices, and marks it dead when its
 * time is over or its collider is off.
 *
 * The look-at helper is called in place on the actor's own forward axis, so its
 * closing copy changes nothing there and leaves no instruction in the retail code.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_10F728.c.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX3 {
    VEC3 row[3];
} MATRIX3;

typedef struct MATRIX43 {
    MATRIX3 rotation;
    VEC3 position;
} MATRIX43;

typedef struct FleeConfig {
    char pad_00[0x1C];
    float maxSpeed;                         /* 0x1C */
    float acceleration;                     /* 0x20 */
    char pad_24[0xC];
    float aimSpeed;                         /* 0x30 */
    char pad_34[4];
    float thrustScale;                      /* 0x38 */
} FleeConfig;

typedef struct GCSMEGAROCK_Actor {
    char pad_000[8];
    unsigned char dead;                     /* 0x008 */
    char pad_009;
    unsigned char colliderFlags;            /* 0x00A */
    char pad_00B;
    VEC3 fleeDir;                           /* 0x00C */
    float aimDistance;                      /* 0x018 */
    float speed;                            /* 0x01C */
    float timer;                            /* 0x020 */
    char pad_024[0x184];
    MATRIX43 matrix;                        /* 0x1A8 */
    MATRIX43 local;                         /* 0x1D8 */
    MATRIX43 world;                         /* 0x208 */
    MATRIX43 model;                         /* 0x238 */
    char pad_268[0x12C];
    VEC3 heading;                           /* 0x394 */
    float scale;                            /* 0x3A0 */
    char pad_3A4[4];
    float health;                           /* 0x3A8 */
    float turnSpeed;                        /* 0x3AC */
    char pad_3B0[0x1F4];
    const FleeConfig *config;               /* 0x5A4 */
    char pad_5A8[0x3C4];
    float thrust;                           /* 0x96C */
} GCSMEGAROCK_Actor;

typedef struct LWMODEL_File {
    char pad_00[0x10];
} LWMODEL_File;

extern const MATRIX43 D_L24_003A30A8;
extern const VEC3 D_L24_0025BBA0;
extern LWMODEL_File D_L24_003A4A98;
extern void VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(VEC3 *out, const MATRIX43 *m, const VEC3 *v);
extern float sqrtf(float x);
extern float fabsf(float x);
extern void MU_DampedSpringSlerp3D__FP4VEC3PfPC4VEC3ff(VEC3 *current, float *speed,
    const VEC3 *target, float dt, float damping);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(VEC3 *left, VEC3 *up,
    const VEC3 *forward, const VEC3 *worldUp, const VEC3 *worldLeft);
extern void MatrixMul__FP8MATRIX43PC8MATRIX43T1(MATRIX43 *out, const MATRIX43 *a, const MATRIX43 *b);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP8MATRIX43fff(int op, MATRIX43 *m, float x, float y, float z);
extern float LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(const LWMODEL_File *model, int index);
extern void MatrixMul__FP8MATRIX4321MatrixOpTranslateEnumPC8MATRIX43fff(MATRIX43 *out, int op,
    const MATRIX43 *in, float x, float y, float z);

static __inline__ void VEC_Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float VEC_Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void VEC_Scale(VEC3 *out, float scale, const VEC3 *v)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static __inline__ void VEC_AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void VEC_Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ float Min(float a, float b)
{
    return (a + b - fabsf(b - a)) * 0.5f;
}

/* Completes a matrix whose third row points along forward. */
static __inline__ void MAT_LookAlong(MATRIX3 *out, const VEC3 *forward, const MATRIX43 *world)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(&out->row[0], &out->row[1], forward,
        &world->rotation.row[1], &out->row[0]);
    VEC_Copy(&out->row[2], forward);
}

static __inline__ void MatrixScale(MATRIX43 *m, float scale)
{
    MatrixMulAssign__F17MatrixOpScaleEnumP8MATRIX43fff(0, m, scale, scale, scale);
}

static __inline__ void MatrixTranslate(MATRIX43 *out, const MATRIX43 *in, const VEC3 *offset)
{
    MatrixMul__FP8MATRIX4321MatrixOpTranslateEnumPC8MATRIX43fff(out, 0, in, offset->x, offset->y, offset->z);
}

/* Moves the point to follow further away and turns the heading toward it. */
static __inline__ void AimAhead(GCSMEGAROCK_Actor *self, VEC3 *heading, const MATRIX43 *space)
{
    VEC3 offset;
    VEC3 point;
    VEC3 delta;
    float square;
    float inverse;

    self->aimDistance += self->config->aimSpeed;
    VEC_Scale(&offset, self->aimDistance, &self->fleeDir);
    VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&point, space, &offset);
    VEC_Sub(&delta, &point, &self->world.position);
    square = VEC_Dot(&delta, &delta);
    if (!(square < 9.5367431640625e-07f)) {
        inverse = 1.0f / sqrtf(square);
        VEC_Scale(heading, inverse, &delta);
    }
}

void GCSMEGAROCK_FleeOffscreenStateUpdate__FPv(GCSMEGAROCK_Actor *self)
{
    float scale;
    const FleeConfig *config = self->config;
    const MATRIX43 *space = &D_L24_003A30A8;

    AimAhead(self, &self->heading, space);
    MU_DampedSpringSlerp3D__FP4VEC3PfPC4VEC3ff(&self->matrix.rotation.row[2], &self->turnSpeed,
        &self->heading, 1.0f / 50.0f, 0.98347002f);
    MAT_LookAlong(&self->matrix.rotation, &self->matrix.rotation.row[2], space);
    self->speed = Min(self->speed + config->acceleration, config->maxSpeed);
    VEC_AddScaled(&self->matrix.position, &self->matrix.position, &self->matrix.rotation.row[2], self->speed);
    self->thrust = self->speed * config->thrustScale * 0.5f;
    MatrixMul__FP8MATRIX43PC8MATRIX43T1(&self->world, &self->local, &self->matrix);
    MatrixScale(&self->world, self->scale);
    scale = LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(&D_L24_003A4A98, 0);
    MatrixTranslate(&self->model, &self->world, &D_L24_0025BBA0);
    MatrixScale(&self->model, scale);
    self->timer -= 1.0f;
    if (!(self->colliderFlags & 2) || self->timer < 0.0f) {
        self->health = 0.0f;
        self->dead = 1;
    }
}
