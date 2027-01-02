/* Arena4Sudzers_BumpMobys__FP4Moby -- 476 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Every 37 frames bumps the mobys near the sudzers and covers them in suds. As in the
 * retail code, the direction of the bump is the difference of the bumped moby's position
 * with itself, so it is always zero.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby Moby;

typedef struct MobyType {
    char pad_00[0x20];
    int (*damage)(Moby *moby, float amount, int type, int strength, const VEC4 *pos, const VEC4 *direction,
                   Moby *attacker); /* 0x20 */
    char pad_24[0xC];
    unsigned int id;                /* 0x30 */
} MobyType;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    char pad_44[0x14];
    void *state;                    /* 0x58 */
};

typedef struct SudzersState {
    char pad_00[0x4C];
    int bumpTimer;                  /* 0x4C */
} SudzersState;

extern float sqrtf(float x);
extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(
    Moby **out, int max, const VEC3 *pos, float radius, int formFlags, int typeFlags, int ignoreFlags, int category);
extern void Arena4_EnemyAddSudz__FP4Moby(Moby *moby);

static __inline__ void Copy(VEC4 *out, const VEC3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static __inline__ int FindMobys(Moby **mobys, const VEC3 *pos, float radius)
{
    return MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(
        mobys, 4, pos, radius, 0x29, 1, 0xA, 1);
}

static __inline__ void Subtract(VEC4 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(VEC4 *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static __inline__ void Normalize(VEC4 *v)
{
    float squared = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(squared < 9.53674316e-07f))
        Scale(v, 1.0f / sqrtf(squared));
}

void Arena4Sudzers_BumpMobys__FP4Moby(Moby *self)
{
    SudzersState *state = self->state;
    Moby *found[4];
    VEC4 pos;
    int count;
    int i;

    if (--state->bumpTimer == 0) {
        state->bumpTimer = 37;
        count = FindMobys(found, &self->pos, 1.5f);
        pos.w = 1.0f;
        Copy(&pos, &self->pos);
        for (i = 0; i < count; i++) {
            Moby *moby = found[i];

            if (moby->type->damage != 0 && moby->type->id != 0x20C6DB20) {
                VEC4 direction;

                direction.w = 1.0f;
                Subtract(&direction, &moby->pos, &moby->pos);
                Normalize(&direction);
                moby->type->damage(moby, 0.0f, 0, 1, &pos, &direction, self);
                Arena4_EnemyAddSudz__FP4Moby(moby);
            }
        }
    }
}
