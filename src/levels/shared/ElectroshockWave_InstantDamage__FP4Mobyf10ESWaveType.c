/* ElectroshockWave_InstantDamage__FP4Mobyf10ESWaveType -- 592 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Hits every moby within the given range of the wave, for the wave type that
 * does damage at once. The point half a unit below the wave is computed and
 * stored but never read. The target's damage handler is tested a second time
 * right before it is called, and its result is dropped. Damage modes 0 and 1
 * are tested for although they use the same value as the default.
 */

typedef struct { float x, y, z; } VEC3;

typedef struct Moby Moby;

typedef int (*HitFn)(Moby *target, float damage, int kind, int flags, const VEC3 *pos, const VEC3 *dir, Moby *source);

typedef struct MobyType {
    char pad_00[0x20];
    HitFn hit;                      /* 0x20 */
} MobyType;

struct Moby {
    char pad_00[0x10];
    VEC3 up;                        /* 0x10 */
    char pad_1C[0x14];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
};

typedef struct DamageInfo {
    int mode;                       /* 0x00 */
    float value;                    /* 0x04 */
    int kind;                       /* 0x08 */
    int flags;                      /* 0x0C */
} DamageInfo;

extern DamageInfo g_weaponstats_damageInfo[];

extern float sqrtf(float x);
extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(Moby **out, int max, const VEC3 *pos, float range, int formFlags, int typeFlags, int ignoreFlags, int category);

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(VEC3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void Resize(VEC3 *v, float length, float newLength)
{
    Scale(v, newLength / length);
}

static __inline__ void Normalize(VEC3 *v, float minSquare)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < minSquare)) {
        Resize(v, sqrtf(square), 1.0f);
    }
}

static __inline__ int DispatchHit(Moby *target, int index, const VEC3 *pos, const VEC3 *dir, Moby *source)
{
    MobyType *type = target->type;
    DamageInfo *info;
    float damage;

    if (type->hit == 0)
        return -1;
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
    return type->hit(target, damage, info->kind, info->flags, pos, dir, source);
}

void ElectroshockWave_InstantDamage__FP4Mobyf10ESWaveType(Moby *self, float range, int waveType)
{
    Moby *found[16];
    VEC3 below;
    int count;
    int i;

    count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(found, 16, &self->pos, range, 0x469, 1, 0x36, 1);
    AddScaled(&below, &self->pos, &self->up, -0.5f);
    for (i = 0; i < count; i++) {
        Moby *target = found[i];

        if (target != 0 && target->type != 0 && target->type->hit != 0) {
            VEC3 dir;

            Subtract(&dir, &target->pos, &self->pos);
            Normalize(&dir, 9.5367432e-7f);
            if (waveType == 0) {
                DispatchHit(target, 294, &self->pos, &dir, self);
            }
        }
    }
}
