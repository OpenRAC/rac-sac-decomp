/* FireProjectile__10Drone_FirePC4VEC3P4VEC3 -- 1068 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fires a pair of shots, one from each gun of the drone, turned two degrees to
 * either side of the given direction.
 * For each shot the w of the side axis is cleared twice, and the w copied into the
 * forward axis is overwritten with zero, as in the original.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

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

struct SOUND_ASSET_HANDLE;

typedef struct DroneParams {
    char pad_00[0x38];
    struct Moby *controller;        /* 0x38 */
} DroneParams;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x14];
    DroneParams *params;            /* 0x54 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct State {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
} State;

extern const VEC3 G_UpVector;
extern const struct SOUND_ASSET_HANDLE D_L16_003B96E0;
extern const VEC3 D_L16_002B8A98;
extern const VEC3 D_L16_002B8AA8;

extern float sqrtf(float x);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
    const struct SOUND_ASSET_HANDLE *sound, const VEC3 *pos, float volume, float pitch, int a,
    float b, float c, float d);
extern void VEC_ConstructRotYMat4__FP7MATRIX4f(MATRIX4 *m, float angle);
extern void VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(VEC4 *out, const MATRIX4 *m, const VEC4 *v);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id,
                                                const MATRIX4 *m, int n);
extern void DroneShot_SetParent__FP4MobyN20f(Moby *shot, Moby *parent, Moby *controller,
                                             float damage);
extern void Drone_EmitMuzzleFlash__FP4MobyP4VEC4(Moby *moby, VEC4 *pos);

static __inline__ void Cross(VEC4 *out, const VEC3 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC4 *v)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float inv;

    if (len2 < 9.5367431640625e-07f)
        return;
    length = sqrtf(len2);
    inv = 1.0f / length;
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

/* Builds an upright matrix around a forward axis. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC4 *forward, const VEC3 *up)
{
    m->forward.x = forward->x;
    m->forward.y = forward->y;
    m->forward.z = forward->z;
    m->forward.w = forward->w;
    Cross(&m->right, up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, (const VEC3 *)&m->forward, &m->right);
}

static __inline__ void SetAffine(MATRIX4 *m)
{
    m->right.w = 0.0f;
    m->up.w = 0.0f;
    m->forward.w = 0.0f;
    m->pos.w = 1.0f;
}

void FireProjectile__10Drone_FirePC4VEC3P4VEC3(State *self, const VEC3 *origin, VEC3 *aim)
{
    Moby *moby = self->machine->moby;
    DroneParams *params = moby->params;
    VEC4 direction;
    VEC4 secondDirection;
    VEC4 firstDirection;
    MATRIX4 m;
    Moby *shot;

    direction.x = aim->x;
    direction.y = aim->y;
    direction.z = aim->z;
    direction.w = 0.0f;
    SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
        &D_L16_003B96E0, (const VEC3 *)&moby->matrix.pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);

    VEC_ConstructRotYMat4__FP7MATRIX4f(&m, 0.0349065848f);
    VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(&firstDirection, &m, &direction);
    BuildBasis(&m, &firstDirection, &G_UpVector);
    SetAffine(&m);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3((VEC3 *)&m.pos, &moby->matrix, &D_L16_002B8A98);
    shot = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xD9A0B1B8, 0xD9A0B1B8, &m, 0);
    if (shot == 0)
        return;
    DroneShot_SetParent__FP4MobyN20f(shot, moby, params->controller, 10.0f);
    Drone_EmitMuzzleFlash__FP4MobyP4VEC4(moby, &m.pos);

    VEC_ConstructRotYMat4__FP7MATRIX4f(&m, -0.0349065848f);
    VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(&secondDirection, &m, &direction);
    BuildBasis(&m, &secondDirection, &G_UpVector);
    SetAffine(&m);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3((VEC3 *)&m.pos, &moby->matrix, &D_L16_002B8AA8);
    shot = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xD9A0B1B8, 0xD9A0B1B8, &m, 0);
    if (shot == 0)
        return;
    DroneShot_SetParent__FP4MobyN20f(shot, moby, params->controller, 10.0f);
    Drone_EmitMuzzleFlash__FP4MobyP4VEC4(moby, &m.pos);
}
