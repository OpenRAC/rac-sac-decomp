/* AcidBomb_Spawn__FP4MobyP4VEC4T1f -- 1312 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Creates an acid bomb at a position, turned along its direction of flight, and starts
 * its state: owner, scaled velocity, a random unit axis and a random value from 0.5 to 0.6.
 * The retail code clears the w of the three axes again after they were already set.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

struct AcidBombState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    struct AcidBombState *state;    /* 0x58 */
} Moby;

typedef struct AcidBombState {
    Moby *owner;                    /* 0x00 */
    float unk_04;                   /* 0x04 */
    float unk_08;                   /* 0x08 */
    float unk_0C;                   /* 0x0C */
    VEC4 velocity;                  /* 0x10 */
    VEC3 axis;                      /* 0x20 */
    char pad_2C[0x4];
    float speed;                    /* 0x30 */
    float unk_34;                   /* 0x34 */
    int unk_38;                     /* 0x38 */
    int sound;                      /* 0x3C */
} AcidBombState;

typedef struct SoundHandle {
    int id;                         /* 0x00 */
} SoundHandle;

extern SoundHandle G_invalidSoundHandle;

extern int rand(void);
extern float sqrtf(float x);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *matrix, unsigned char form);

static __inline__ void Copy(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void Cross(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Scale(VEC4 *out, const VEC4 *in, float scale)
{
    out->x = in->x * scale;
    out->y = in->y * scale;
    out->z = in->z * scale;
}

static __inline__ void Normalize(VEC3 *v)
{
    float squared = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (squared < 9.53674316e-07f)
        return;
    scale = 1.0f / sqrtf(squared);
    v->x = v->x * scale;
    v->y = v->y * scale;
    v->z = v->z * scale;
}

/* Completes a matrix whose forward axis is set. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC4 *up)
{
    Cross(&m->right, up, &m->forward);
    m->right.w = 0.0f;
    Normalize((VEC3 *)&m->right);
    Cross(&m->up, &m->forward, &m->right);
    m->up.w = 0.0f;
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return low + rand() * 4.65661287e-10f * range;
}

Moby *AcidBomb_Spawn__FP4MobyP4VEC4T1f(Moby *owner, VEC4 *pos, VEC4 *velocity, float speed)
{
    MATRIX4 matrix;
    Moby *moby;
    AcidBombState *state;
    float initial;

    Copy(&matrix.forward, velocity);
    Normalize((VEC3 *)&matrix.forward);
    BuildBasis(&matrix, &owner->matrix.up);
    Copy(&matrix.pos, pos);
    initial = 1.0f;
    matrix.right.w = 0.0f;
    matrix.up.w = 0.0f;
    matrix.forward.w = 0.0f;
    Scale(&matrix.forward, &matrix.forward, 0.75f);
    Scale(&matrix.up, &matrix.up, 0.75f);
    Scale(&matrix.right, &matrix.right, 0.75f);
    moby = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xE70C9C6C, 0xE70C9C6C, &matrix, 0);
    if (moby == 0)
        return 0;
    state = moby->state;
    state->owner = owner;
    state->unk_0C = initial;
    state->velocity.x = velocity->x * speed;
    state->velocity.y = velocity->y * speed;
    state->velocity.z = velocity->z * speed;
    state->velocity.w = velocity->w;
    state->sound = G_invalidSoundHandle.id;
    state->speed = speed;
    state->unk_08 = 0.002f;
    state->axis.x = RandomRange(0.01f, 1.0f);
    state->axis.y = RandomRange(0.01f, 1.0f);
    state->axis.z = RandomRange(0.01f, 1.0f);
    Normalize(&state->axis);
    state->unk_04 = RandomRange(0.5f, 0.6f);
    state->unk_34 = 2.0f * (1.0f / 25.0f);
    state->unk_38 = 0;
    moby->mode = 0;
    moby->matrix.forward.w = moby->matrix.right.w = moby->matrix.up.w = 0.0f;
    moby->matrix.pos.w = 1.0f;
    return moby;
}
