/* IMSporeFakeMoby_Update__FP4Mobyf -- 272 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets off the spore this stand-in belongs to once the player comes within one
 * unit of it.
 * The retail code also works out the normalized direction to the player and
 * never reads it; the computation is kept.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;               /* 0x30 */
    char pad_3C[0x1C];
    void *state;            /* 0x58 */
} Moby;

typedef struct FakeMobyState {
    char pad_00[0x20];
    Moby *spore;            /* 0x20 */
} FakeMobyState;

extern Moby *g_pActivePlayer;

extern float sqrtf(float x);
extern void ImmatureSpore_Explode__FP4Moby(Moby *moby);

static __inline__ float DistanceSquared(const VEC3 *a, const VEC3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

/* The direction from one point to another, on the ground plane. */
static __inline__ void SubtractXZ(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
    out->y = 0.0f;
}

/* Normalizes a direction on the ground plane. */
static __inline__ void NormalizeXZ(VEC3 *v)
{
    float length = v->x * v->x + v->z * v->z;

    if (!(length < 9.53674316e-07f)) {
        length = 1.0f / sqrtf(length);
        v->x = length * v->x;
        v->z = length * v->z;
    }
}

void IMSporeFakeMoby_Update__FP4Mobyf(Moby *moby, float dt)
{
    FakeMobyState *state = (FakeMobyState *)moby->state;
    const Moby *player = g_pActivePlayer;

    if (DistanceSquared(&moby->pos, &player->pos) <= 1.0f) {
        VEC3 direction;

        SubtractXZ(&direction, &player->pos, &moby->pos);
        NormalizeXZ(&direction);
        ImmatureSpore_Explode__FP4Moby(state->spore);
    }
}
