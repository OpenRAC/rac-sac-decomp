/* SmokeBomb_Create__FPC4VEC3T0i -- 476 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Creates an upright smoke bomb at a point, with its direction of flight towards
 * a target, its life and the delay before it goes off.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct SmokeBombState {
    float smokeTime;                /* 0x00 */
    VEC3 direction;                 /* 0x04 */
    int delay;                      /* 0x10 */
} SmokeBombState;

typedef struct Moby {
    VEC3 right;                     /* 0x00 */
    float pad_0C;
    VEC3 forward;                   /* 0x10 */
    float pad_1C;
    VEC3 up;                        /* 0x20 */
    float pad_2C;
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x9];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    SmokeBombState *state;          /* 0x58 */
    char pad_5C[0x14];
    float life;                     /* 0x70 */
} Moby;

extern const VEC3 G_UpVector;
extern const VEC3 G_LeftVector;
extern const VEC3 G_AtVector;

extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const void *matrix, int form);
extern float sqrtf(float x);

static __inline__ void VEC_Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void VEC_Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

/* Leaves vectors that are almost zero alone. */
static __inline__ void VEC_Normalize(VEC3 *out, const VEC3 *in)
{
    float lengthSq = in->x * in->x + in->y * in->y + in->z * in->z;
    float scale;

    if (lengthSq < 9.53674316e-07f) {
        return;
    }
    scale = 1.0f / sqrtf(lengthSq);
    out->x = in->x * scale;
    out->y = in->y * scale;
    out->z = in->z * scale;
}

void SmokeBomb_Create__FPC4VEC3T0i(const VEC3 *pos, const VEC3 *target, int delay)
{
    Moby *moby = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xCF5FDD98, 0xCF5FDD98, 0, 0);

    if (moby != 0) {
        SmokeBombState *state = moby->state;

        state->smokeTime = 0.0f;
        VEC_Subtract(&state->direction, target, pos);
        VEC_Normalize(&state->direction, &state->direction);
        VEC_Copy(&moby->up, &G_UpVector);
        VEC_Copy(&moby->right, &G_LeftVector);
        VEC_Copy(&moby->forward, &G_AtVector);
        VEC_Copy(&moby->pos, pos);
        moby->life = 50.0f;
        moby->mode = 0;
        state->delay = delay;
    }
}
