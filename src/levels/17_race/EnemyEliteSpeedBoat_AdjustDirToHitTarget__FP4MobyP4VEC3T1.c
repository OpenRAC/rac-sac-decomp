/* EnemyEliteSpeedBoat_AdjustDirToHitTarget__FP4MobyP4VEC3T1 -- 304 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks what the elite speed boat shoots at: the other vehicle of the formation, towards which
 * the direction is turned, or the player when there is none or the formation is in single file.
 *
 * Adapted from rac-sac-decomp src/levels/08_snowboard/Skier_AdjustDirToHitTarget__FP4MobyP4VEC3T1.c.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC2 { float x, y; } VEC2;

typedef struct Formation {
    char pad_00[0xD];
    unsigned char singleFile;   /* 0x0D */
} Formation;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x18];
    Formation *data;            /* 0x54 */
    struct EnemyEliteSpeedBoat *vars;         /* 0x58 */
    char pad_5C[8];
    unsigned int flags;         /* 0x64 */
} Moby;

typedef struct EnemyEliteSpeedBoat {
    char pad_00[0xFC];
    Moby *link;                 /* 0xFC */
} EnemyEliteSpeedBoat;

extern Moby *g_cvPMoby;
extern Moby *VehicleFormation_GetOtherVehicle__FP4MobyT0(Moby *formation, Moby *vehicle);
extern float sqrtf(float x);

static __inline__ float Vec2Normalize(VEC2 *out, const VEC2 *v)
{
    float one = 1.0f;
    float scale = v->x * v->x + v->y * v->y;
    float length;

    if (scale < 9.5367431640625e-7f)
        return 0.0f;
    length = sqrtf(scale);
    scale = one / length;
    out->x = scale * v->x;
    out->y = scale * v->y;
    return length;
}

static __inline__ void FlatSubtract(VEC2 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->z - b->z;
}

Moby *EnemyEliteSpeedBoat_AdjustDirToHitTarget__FP4MobyP4VEC3T1(Moby *self, VEC3 *pos, VEC3 *dir)
{
    Moby *player = g_cvPMoby;
    Moby *formation = self->vars->link;
    Moby *target;
    VEC2 toTarget;

    if (formation->data->singleFile) {
        return player;
    }
    target = VehicleFormation_GetOtherVehicle__FP4MobyT0(formation, self);
    if (target == 0 || (target->flags & 8)) {
        return player;
    }
    FlatSubtract(&toTarget, &target->pos, pos);
    Vec2Normalize(&toTarget, &toTarget);
    dir->x = toTarget.x;
    dir->z = toTarget.y;
    dir->y = 0.0f;
    return target;
}
