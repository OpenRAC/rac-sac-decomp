/* CrystalGroundShard_Damage__FP4Moby -- 1108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Damages every moby around the base and around the tip of a crystal ground shard,
 * pushing each one away from the shard.
 * The retail code also adds 0.0f to both distances, tests the hit callback twice
 * per moby and gives the default damage mode the same result as modes 0 and 1.
 */

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct Moby Moby;

typedef int (*HitFn)(float damage, Moby *target, int a, int b, const VEC4 *pos, const VEC4 *direction, Moby *source);

typedef struct MobyType {
    char pad_00[0x20];
    HitFn hit; /* 0x20 */
} MobyType;

typedef struct DamageInfo {
    int mode; /* 0x00 */
    float value; /* 0x04 */
    int a; /* 0x08 */
    int b; /* 0x0C */
} DamageInfo;

typedef struct ShardState {
    char pad_00[0x4];
    float scale; /* 0x04 */
} ShardState;

struct Moby {
    VEC4 right; /* 0x00 */
    VEC4 forward; /* 0x10 */
    VEC4 up; /* 0x20 */
    VEC4 pos; /* 0x30 */
    MobyType *type; /* 0x40 */
    char pad_44[0x14];
    ShardState *state; /* 0x58 */
};

enum { DAMAGE_CRYSTAL_GROUND_SHARD = 0x121 };

extern DamageInfo g_weaponstats_damageInfo[];

extern float sqrtf(float x);
extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(Moby **out, int max, const VEC4 *pos, float range, int formFlags, int typeFlags, int ignoreFlags, int category);

static __inline__ void AddScaled(VEC4 *out, const VEC4 *a, const VEC4 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void Copy3(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Subtract(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void SetLength(VEC4 *v, const float *length, float epsilon)
{
    float len2;
    float ratio;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < epsilon) {
        return;
    }
    ratio = *length / sqrtf(len2);
    v->x = v->x * ratio;
    v->y = v->y * ratio;
    v->z = v->z * ratio;
}

static __inline__ void Normalize(VEC4 *v, float epsilon)
{
    float unit = 1.0f;

    SetLength(v, &unit, epsilon);
}

static __inline__ int DispatchHit(Moby *target, int index, const VEC4 *pos, const VEC4 *direction, Moby *source)
{
    MobyType *type;
    DamageInfo *info;
    float damage;

    type = target->type;
    if (type->hit == 0) {
        return -1;
    }
    info = &g_weaponstats_damageInfo[index];
    switch (info->mode) {
    case 0:
    case 1:
        damage = info->value;
        break;
    case 2:
        damage = info->value * 0.5f;
        break;
    default:
        damage = info->value;
        break;
    }
    return type->hit(damage, target, info->a, info->b, pos, direction, source);
}

void CrystalGroundShard_Damage__FP4Moby(Moby *self)
{
    Moby *found[16];
    VEC4 base;
    ShardState *state = self->state;
    float radius = state->scale * 0.117f + 0.0f;

    AddScaled(&base, &self->pos, &self->forward, radius);
    {
        int i;
        int count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(found, 16, &base, radius, 0x129, 0x101, 0x36, 1);

        for (i = 0; i < count; i++) {
            Moby *target = found[i];

            if (target->type->hit != 0) {
                VEC4 hitPos;
                VEC4 direction;

                Copy3(&hitPos, &target->pos);
                Subtract(&direction, &hitPos, &self->pos);
                Normalize(&direction, 9.5367431640625e-07f);
                DispatchHit(target, DAMAGE_CRYSTAL_GROUND_SHARD, &hitPos, &direction, self);
            }
        }
    }
    {
        VEC4 tip;
        int i;
        int count;

        AddScaled(&tip, &self->pos, &self->forward, state->scale * 0.55f + 0.0f);
        count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(found, 16, &tip, radius, 0x129, 0x101, 0x36, 1);
        for (i = 0; i < count; i++) {
            Moby *target = found[i];

            if (target->type->hit != 0) {
                VEC4 hitPos;
                VEC4 direction;

                Copy3(&hitPos, &target->pos);
                Subtract(&direction, &hitPos, &self->pos);
                Normalize(&direction, 9.5367431640625e-07f);
                DispatchHit(target, DAMAGE_CRYSTAL_GROUND_SHARD, &hitPos, &direction, self);
            }
        }
    }
}
