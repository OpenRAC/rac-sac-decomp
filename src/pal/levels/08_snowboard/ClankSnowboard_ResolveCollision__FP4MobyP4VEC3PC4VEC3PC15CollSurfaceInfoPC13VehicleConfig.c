/* ClankSnowboard_ResolveCollision__FP4MobyP4VEC3PC4VEC3PC15CollSurfaceInfoPC13VehicleConfig -- 800 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Collision answer of the snowboard: obstacles and hard frontal impacts hurt
 * the player and spoil the skill point, skiers are pushed aside, everything
 * else is handled like for every vehicle. Returns 1 when an obstacle was
 * driven through.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct MobyModel { char pad_00[0x20]; unsigned int id; char pad_24[0x10]; } MobyModel;
typedef struct MobyType { int pad_00; const MobyModel *models; char pad_08[0x28]; unsigned int id; } MobyType;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 at;                /* 0x20 */
    char pad_2C[0x14];
    const MobyType *type;   /* 0x40 */
    unsigned char index;    /* 0x44 */
    char pad_45[0x13];
    void *vars;             /* 0x58 */
} Moby;

typedef struct SnowboardVars {
    char pad_00[0x2C];
    float speed;            /* 0x2C */
    char pad_30[0xC4];
    float field_F4;         /* 0xF4 */
    char pad_F8[0x74];
    unsigned int flags;     /* 0x16C */
} SnowboardVars;

typedef struct VehicleConfig { char pad_00[0x24]; float radius; } VehicleConfig;

typedef struct CollSurfaceInfo {
    VEC3 normal;                /* 0x00 */
    unsigned char flags;        /* 0x0C, bit 0: tunnel surface */
    Moby *moby;                 /* 0x10 */
    int type;                   /* 0x14 */
} CollSurfaceInfo;

typedef struct SkillPointTempData {
    char pad_00[0xC];
    unsigned char snowboard;    /* 0x0C */
} SkillPointTempData;

extern SkillPointTempData g_skillPointTempData;
extern const char D_L08_00222DA8[];

extern int VehicleObstacle_GetReaction__FPC4Moby(const Moby *obstacle);
extern int VehicleObstacle_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(Moby *m, float amount, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *source);
extern int ClankSnowboard_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(Moby *m, float amount, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *source);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern void Skier_Push__FP4Mobyb(Moby *skier, int hard);
extern int VehicleTunnel_IsActive__Fv(void);
extern int VehicleTunnel_IsTunnelSection__Fv(void);
extern void Vehicle_DepenetrateCollision__FP4VEC3PC4VEC3T1f(VEC3 *out, const VEC3 *from, const CollSurfaceInfo *info, float radius);
extern void Vehicle_ResolveCollisionDefault__FP4MobyP4VEC3PC4VEC3PC15CollSurfaceInfoPC13VehicleConfig(Moby *m, VEC3 *out, const VEC3 *from, const CollSurfaceInfo *info, const VehicleConfig *c);

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

/* A skill point attempt that is still running is lost. */
static __inline__ void FailSkillPoint(SkillPointTempData *data)
{
    if (data->snowboard > 0 && data->snowboard < 0x40)
        data->snowboard = 0x80;
}

static __inline__ int IsNotType(const CollSurfaceInfo *info, int type)
{
    return info->type != type;
}

static __inline__ int IsNotTunnel(const CollSurfaceInfo *info)
{
    return !(info->flags & 1);
}

/* Tells whether the surface is something else than the inside of a tunnel. */
static __inline__ int IsWall(const CollSurfaceInfo *info)
{
    return !VehicleTunnel_IsTunnelSection__Fv() || IsNotType(info, 1) || IsNotTunnel(info);
}

#define SHOW_JUMP_HELP() \
    do { \
        HUDHELP_showHelp__FPCciUibT3(D_L08_00222DA8, -0x8F, 0xFFFFFFFF, 1, 0); \
    } while (0)

static __inline__ void Hurt(Moby *moby)
{
    FailSkillPoint(&g_skillPointTempData);
    ClankSnowboard_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(moby, 5.0f, 2, 1, 0, 0, 0);
}

int ClankSnowboard_ResolveCollision__FP4MobyP4VEC3PC4VEC3PC15CollSurfaceInfoPC13VehicleConfig(Moby *moby, VEC3 *out, const VEC3 *from, const CollSurfaceInfo *info, const VehicleConfig *config)
{
    SnowboardVars *v = (SnowboardVars *)moby->vars;
    unsigned int id = 0;

    if (info->type == 2) {
        id = info->moby->type->id;
        if (id == 0xC469A500) {
            if (VehicleObstacle_GetReaction__FPC4Moby(info->moby) == 1) {
                Hurt(moby);
                SHOW_JUMP_HELP();
                return 1;
            }
            if (info->moby->type->models[info->moby->index].id == 0x4F042DA4)
                SHOW_JUMP_HELP();
        } else if (id == 0x82A4A0ED) {
            if (v->flags & 1) {
                Skier_Push__FP4Mobyb(info->moby, v->field_F4 > 0.0f);
                return 0;
            }
            Vehicle_DepenetrateCollision__FP4VEC3PC4VEC3T1f(out, from, info, config->radius);
            return 0;
        }
    }
    if (v->speed >= 10.0f * 0.44704f * (1.0f / 25.0f) && !VehicleTunnel_IsActive__Fv() && Dot(&moby->at, &info->normal) <= -0.6f) {
        unsigned char wall = IsWall(info);

        if (wall) {
            Hurt(moby);
            if (id == 0xC469A500)
                VehicleObstacle_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(info->moby, 0.0f, 2, 1, 0, 0, 0);
        }
    }
    Vehicle_ResolveCollisionDefault__FP4MobyP4VEC3PC4VEC3PC15CollSurfaceInfoPC13VehicleConfig(moby, out, from, info, config);
    return 0;
}
