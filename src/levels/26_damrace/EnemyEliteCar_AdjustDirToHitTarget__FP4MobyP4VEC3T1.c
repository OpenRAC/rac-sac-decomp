/* EnemyEliteCar_AdjustDirToHitTarget__FP4MobyP4VEC3T1 -- 680 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks for the other vehicle of the formation as a target: when the player is not
 * in the line of fire and the target nearly is, the shot is aimed at the target.
 * Returns the target, or the player when there is no target, when the formation is in
 * single file or when the player is in the line of fire.
 *
 * The retail code leaves a direction as it was when it is too short to normalise.
 * The flat direction of the shot then has no value yet, and the retail code still
 * reads it.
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
    struct EnemyEliteCar *vars; /* 0x58 */
    char pad_5C[8];
    unsigned int flags;         /* 0x64 */
} Moby;

typedef struct EnemyEliteCar {
    char pad_00[0xFC];
    Moby *link;                 /* 0xFC */
} EnemyEliteCar;

extern Moby *g_cvPMoby;
extern Moby *VehicleFormation_GetOtherVehicle__FP4MobyT0(Moby *formation, Moby *vehicle);
extern float sqrtf(float x);

static __inline__ void Vec2Normalize(VEC2 *out, const VEC2 *v)
{
    float one = 1.0f;
    float scale = v->x * v->x + v->y * v->y;
    float length;

    if (scale < 9.5367431640625e-7f)
        return;
    length = sqrtf(scale);
    scale = one / length;
    out->x = scale * v->x;
    out->y = scale * v->y;
}

static __inline__ void FlatNormalize(VEC2 *out, const VEC3 *v)
{
    float one = 1.0f;
    float scale = v->x * v->x + v->z * v->z;
    float length;

    if (scale < 9.5367431640625e-7f)
        return;
    length = sqrtf(scale);
    scale = one / length;
    out->x = scale * v->x;
    out->y = scale * v->z;
}

static __inline__ void FlatSubtract(VEC2 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->z - b->z;
}

static __inline__ float Vec2Dot(const VEC2 *a, const VEC2 *b)
{
    return a->x * b->x + a->y * b->y;
}

Moby *EnemyEliteCar_AdjustDirToHitTarget__FP4MobyP4VEC3T1(Moby *self, VEC3 *pos, VEC3 *dir)
{
    Moby *player = g_cvPMoby;
    Moby *formation = self->vars->link;
    Moby *target;
    VEC2 toPlayer, flatDir, toTarget;

    if (formation->data->singleFile) {
        return player;
    }
    target = VehicleFormation_GetOtherVehicle__FP4MobyT0(formation, self);
    if (target == 0 || (target->flags & 8)) {
        return player;
    }
    FlatSubtract(&toPlayer, &player->pos, pos);
    Vec2Normalize(&toPlayer, &toPlayer);
    FlatNormalize(&flatDir, dir);
    if (Vec2Dot(&flatDir, &toPlayer) >= 0.9f) {
        return player;
    }
    FlatSubtract(&toTarget, &target->pos, pos);
    Vec2Normalize(&toTarget, &toTarget);
    if (Vec2Dot(&toTarget, &flatDir) >= 0.87f) {
        dir->x = toTarget.x;
        dir->z = toTarget.y;
        dir->y = 0.0f;
    }
    return target;
}
