/* KlunkGadgetbotAttack_Setup__FP4MobyP4VEC2 -- 392 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Launches the attack object along a horizontal direction, 45 degrees upwards.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC2 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
} VEC2;

typedef struct MATRIX4 {
    VEC3 left;                      /* 0x00 */
    float leftW;
    VEC3 up;                        /* 0x10 */
    float upW;
    VEC3 at;                        /* 0x20 */
    float atW;
    VEC3 pos;                       /* 0x30 */
    float posW;
} MATRIX4;

typedef struct AttackState {
    VEC3 velocity;                  /* 0x00 */
    struct Moby *bots[4];           /* 0x0C */
    int timer;                      /* 0x1C */
    int current;                    /* 0x20 */
} AttackState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    AttackState *state;         /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
} Moby;

extern float sqrtf(float x);

static __inline__ float LengthSquared(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

/* Unit vector along `in`; leaves `out` alone and returns 0 when it is too short. */
static __inline__ int Normalize(VEC3 *out, const VEC3 *in)
{
    float lengthSq = LengthSquared(in);
    float scale;

    if (lengthSq < 9.53674316e-07f)
        return 0;
    scale = 1.0f / sqrtf(lengthSq);
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
    return 1;
}

static __inline__ int Normalize2(VEC2 *out, const VEC2 *in)
{
    float lengthSq = in->x * in->x + in->y * in->y;
    float scale;

    if (lengthSq < 9.53674316e-07f)
        return 0;
    scale = 1.0f / sqrtf(lengthSq);
    out->x = scale * in->x;
    out->y = scale * in->y;
    return 1;
}

static __inline__ void Set(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void Scale(VEC3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

void KlunkGadgetbotAttack_Setup__FP4MobyP4VEC2(Moby *self, VEC2 *dir)
{
    AttackState *state = self->state;

    Normalize2(dir, dir);
    Set(&state->velocity, dir->x, 1.0f, dir->y);
    Normalize(&state->velocity, &state->velocity);
    Scale(&state->velocity, 20.0f * (1.0f / 50.0f));
    self->mode = 1;
}
