/* Damage__17StaticMidge_StompPC4VEC3fP4Moby -- 448 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Damages every living moby within the radius of a point, pushing it away from the point.
 * The w components of the direction and the point are set to 1, though both are passed on
 * as three-component vectors. The result of the damage call is not used.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MobyType {
    char pad_00[0x20];
    void *stats;                    /* 0x20 */
} MobyType;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
} Moby;

typedef struct StateContext {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateContext;

typedef struct StaticMidge_Stomp {
    char pad_00[4];
    StateContext *context;          /* 0x04 */
} StaticMidge_Stomp;

extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(Moby **out, int max, const VEC3 *pos, float radius, int formFlags, int typeFlags, int ignoreFlags, int category);
extern int ENEMYSTATS_DamageMoby__FP4MobyUiUiP4VEC3T3T0(Moby *moby, unsigned int source, unsigned int type, VEC4 *dir, VEC4 *pos, Moby *attacker);
extern float sqrtf(float x);

static __inline__ void Set(VEC4 *out, float x, float y, float z, float w)
{
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
}

static __inline__ void Subtract(VEC4 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Normalize(VEC4 *v, float epsilon)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lengthSq < epsilon)) {
        float scale = 1.0f / sqrtf(lengthSq);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

void Damage__17StaticMidge_StompPC4VEC3fP4Moby(StaticMidge_Stomp *self, const VEC3 *pos, float radius, Moby *attacker)
{
    Moby *found[32];
    VEC4 center;
    int count;
    int i;

    count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(found, 32, pos, radius, 0x29, 1, 0x38, 1);
    center.w = 1.0f;
    center.x = pos->x;
    center.y = pos->y;
    center.z = pos->z;
    for (i = 0; i < count; i++) {
        Moby *moby = found[i];

        if (moby != self->context->moby && moby->type->stats != 0) {
            VEC4 dir;

            dir.w = 1.0f;
            Subtract(&dir, &moby->pos, pos);
            Normalize(&dir, 9.5367432e-07f);
            ENEMYSTATS_DamageMoby__FP4MobyUiUiP4VEC3T3T0(moby, 0xF29C4C65, 0xFA17ADA1, &dir, &center, attacker);
        }
    }
}
