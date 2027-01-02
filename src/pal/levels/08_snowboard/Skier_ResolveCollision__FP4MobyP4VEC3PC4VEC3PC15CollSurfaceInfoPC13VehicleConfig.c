/* Skier_ResolveCollision__FP4MobyP4VEC3PC4VEC3PC15CollSurfaceInfoPC13VehicleConfig -- 700 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Collision answer of the skiers: a deadly obstacle knocks the skier down (1), a
 * hard frontal impact or a steep landing splats it (2), other vehicles only push
 * it out, everything else is handled like for every vehicle (0).
 *
 * Adapted from rac-sac-decomp src/levels/08_snowboard/Skier_UpdateNormal__FP4MobyT0PC4VEC3i.c.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC2 { float x, y; } VEC2;
typedef struct QUAT { float x, y, z, w; } QUAT;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;            /* 0x30 */
} MobyType;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 at;                    /* 0x20 */
    char pad_2C[0x14];
    const MobyType *type;       /* 0x40 */
    unsigned char form;         /* 0x44 */
    unsigned char mode;         /* 0x45 */
    unsigned char phase;        /* 0x46 */
    char pad_47[0x11];
    void *vars;                 /* 0x58 */
    char pad_5C[8];
    unsigned int flags;         /* 0x64 */
} Moby;

typedef struct ANIM_BlendInfo { int data[4]; } ANIM_BlendInfo;
typedef struct ANIM_Instance { char pad_00[0x10]; ANIM_BlendInfo blend; } ANIM_Instance;
typedef struct ANIM_Secondary { ANIM_Instance *instance; int pad_04[2]; float weight; } ANIM_Secondary;

typedef struct Skier {
    char pad_00[0x2C];
    float speed;                /* 0x2C */
    char pad_30[0x70];
    int bodyAnim;               /* 0xA0 */
    int riderAnim;              /* 0xA4 */
    ANIM_Secondary rider;       /* 0xA8 */
    char pad_B8[0x3C];
    QUAT torso;                 /* 0xF4 */
    char pad_104[0x58];
    char charge[0x68];          /* 0x15C: particles of the weapon */
} Skier;

typedef struct VehicleConfig {
    char pad_00[0x24];
    float radius;               /* 0x24 */
} VehicleConfig;

typedef struct CollSurfaceInfo {
    VEC3 normal;                /* 0x00 */
    unsigned char flags;        /* 0x0C */
    Moby *moby;                 /* 0x10 */
    int type;                   /* 0x14 */
} CollSurfaceInfo;

extern const QUAT D_L08_003218E8;

extern int VehicleObstacle_GetReaction__FPC4Moby(const Moby *obstacle);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned anim, float blend, int a, int b, float start);
extern void ANIM_SetAutoBlend__FP14ANIM_BlendInfobf(ANIM_BlendInfo *b, int on, float time);
extern int PAR_IsGroupDestroyed__FPC9PAR_Group(const void *g);
extern void PAR_DestroyGroup__FP9PAR_Group(void *g);
extern void VehicleEnemy_RemoveFromGrid__FP4Moby(Moby *m);
extern void Vehicle_DepenetrateCollision__FP4VEC3PC4VEC3T1f(VEC3 *out, const VEC3 *from, const CollSurfaceInfo *info, float radius);
extern float sqrtf(float x);
extern void Skier_Splat__FP4MobyPC15CollSurfaceInfoPC4VEC3(Moby *m, const CollSurfaceInfo *info, const VEC3 *from);
extern void Vehicle_ResolveCollisionDefault__FP4MobyP4VEC3PC4VEC3PC15CollSurfaceInfoPC13VehicleConfig(Moby *m, VEC3 *out, const VEC3 *from, const CollSurfaceInfo *info, const VehicleConfig *c);

static __inline__ Skier *Vars(Moby *moby) { return (Skier *)moby->vars; }
static __inline__ int IsRiderAnim(const Skier *v, int anim) { return v->riderAnim == anim; }

/* Blends to a new animation of the whole body. */
static __inline__ void SetBodyAnim(Moby *moby, int anim)
{
    Vars(moby)->bodyAnim = anim;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, anim, 0.15f, 0, 1, 0.0f);
}

/* Lowers the weapon and turns the torso back to the front. */
static __inline__ void StopFire(Moby *moby)
{
    Skier *v = Vars(moby);

    if (!IsRiderAnim(v, 20)) {
        ANIM_SetAutoBlend__FP14ANIM_BlendInfobf(&v->rider.instance->blend, 1, 0.15f);
        v->riderAnim = 20;
    }
    moby->phase = 0;
    if (!PAR_IsGroupDestroyed__FPC9PAR_Group(v->charge))
        PAR_DestroyGroup__FP9PAR_Group(v->charge);
    v->torso = D_L08_003218E8;
}

static __inline__ void FlatDirection(VEC2 *out, const VEC3 *v)
{
    float inv = 1.0f / sqrtf(v->x * v->x + v->z * v->z);

    out->x = inv * v->x;
    out->y = inv * v->z;
}

int Skier_ResolveCollision__FP4MobyP4VEC3PC4VEC3PC15CollSurfaceInfoPC13VehicleConfig(Moby *moby, VEC3 *out, const VEC3 *from, const CollSurfaceInfo *info, const VehicleConfig *config)
{
    Skier *v = Vars(moby);

    if (info->type == 2) {
        unsigned int id = info->moby->type->id;

        if (id == 0xC469A500) {
            if (VehicleObstacle_GetReaction__FPC4Moby(info->moby) == 1 && !(moby->flags & 8)) {
                moby->mode = 1;
                SetBodyAnim(moby, 1);
                StopFire(moby);
                moby->flags |= 8;
                VehicleEnemy_RemoveFromGrid__FP4Moby(moby);
                return 1;
            }
        } else if (id == 0x3FD638C5 || id == 0x82A4A0ED) {
            Vehicle_DepenetrateCollision__FP4VEC3PC4VEC3T1f(out, from, info, config->radius);
            return 0;
        }
        if (!(moby->flags & 8)) {
            VEC2 look;

            FlatDirection(&look, &moby->at);
            if (-(look.x * info->normal.x + look.y * info->normal.z) * v->speed >= 10.0f * 0.44704f * (1.0f / 25.0f)) {
                Skier_Splat__FP4MobyPC15CollSurfaceInfoPC4VEC3(moby, info, from);
                return 2;
            }
        }
    } else if (moby->mode == 3 && info->normal.y <= 0.5f) {
        Skier_Splat__FP4MobyPC15CollSurfaceInfoPC4VEC3(moby, info, from);
        return 2;
    }
    Vehicle_ResolveCollisionDefault__FP4MobyP4VEC3PC4VEC3PC15CollSurfaceInfoPC13VehicleConfig(moby, out, from, info, config);
    return 0;
}
