/* ClankVehicleHover_ResolveCollision__FP4MobyP4VEC3PC4VEC3PC15CollSurfaceInfoPC13VehicleConfig -- 908 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Collision answer of the hovering vehicle. Obstacles may damage it, enemy vehicles
 * only push it back and receive the bombs that stick to it, and a hard frontal
 * impact hurts it. Returns 1 when the vehicle may pass through the obstacle.
 * The default collision answer is called in both arms of the last test, as in the retail
 * code. The results of the damage methods and of the sound call are not used.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
struct Moby;

typedef struct MobyType {
    char pad_00[0x20];
    int (*damage)(struct Moby *moby, float amount, int type, int strength, const VEC4 *pos, const VEC4 *dir, struct Moby *source); /* 0x20 */
    char pad_24[0xC];
    unsigned int id;                /* 0x30 */
    char pad_34[0x17];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct VehicleMethod {
    short offset;
    short pad_02;
    int (*call)(void *self);
} VehicleMethod;

typedef struct VehicleTable {
    VehicleMethod slot[5];
} VehicleTable;

typedef struct VehicleVars {
    char pad_00[0x2C];
    float speed;                    /* 0x2C */
    char pad_30[0xC0];
    const VehicleTable *table;      /* 0xF0 */
} VehicleVars;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 forward;                   /* 0x20 */
    float forwardW;
    VEC3 pos;                       /* 0x30 */
    float posW;
    const MobyType *type;           /* 0x40 */
    char pad_44[0x14];
    VehicleVars *vars;              /* 0x58 */
} Moby;

typedef struct SOUND_ASSET_HANDLE { int handle; } SOUND_ASSET_HANDLE;

typedef struct VehicleConfig {
    int data[9];
    float radius;                   /* 0x24 */
} VehicleConfig;

typedef struct CollSurfaceInfo {
    VEC3 normal;                    /* 0x00 */
    int pad_0C;
    Moby *moby;                     /* 0x10 */
    int type;                       /* 0x14 */
} CollSurfaceInfo;

extern SOUND_ASSET_HANDLE g_rssSoundHandle[];

extern float sqrtf(float x);
extern int VehicleObstacle_GetReaction__FPC4Moby(const Moby *obstacle);
extern int VehicleObstacle_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(
    Moby *moby, float amount, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *source);
extern int VehicleTunnel_IsActive__Fv(void);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(
    Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int follow, float distance, unsigned char group, int loop);
extern Moby *StickyBomb_AnyAttachedToMe__FP4Moby(Moby *moby);
extern void StickyBomb_Throw__FP4VEC3P4MobyT1(VEC3 *dir, Moby *bomb, Moby *target);
extern void Vehicle_DepenetrateCollision__FP4VEC3PC4VEC3T1f(VEC3 *out, const VEC3 *from, const VEC3 *normal, float radius);
extern void Vehicle_ResolveCollisionDefault__FP4MobyP4VEC3PC4VEC3PC15CollSurfaceInfoPC13VehicleConfig(
    Moby *moby, VEC3 *out, const VEC3 *from, const CollSurfaceInfo *info, const VehicleConfig *config);

static __inline__ void Vec3Sub(VEC3 *out, const VEC3 *a, const VEC3 *b) { out->x = a->x - b->x; out->y = a->y - b->y; out->z = a->z - b->z; }
static __inline__ float Vec3Dot(const VEC3 *a, const VEC3 *b) { return a->x * b->x + a->y * b->y + a->z * b->z; }
static __inline__ float Vec3Length(const VEC3 *v) { return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z); }
static __inline__ void Vec3Times(VEC3 *out, float s, const VEC3 *v) { out->x = s * v->x; out->y = s * v->y; out->z = s * v->z; }

static __inline__ void Vec3Direction(VEC3 *out, const VEC3 *v)
{
    float inv = 1.0f / Vec3Length(v);

    Vec3Times(out, inv, v);
}

/* Direction from b to a. */
static __inline__ void Vec3Toward(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    Vec3Sub(out, a, b);
    Vec3Direction(out, out);
}

int ClankVehicleHover_ResolveCollision__FP4MobyP4VEC3PC4VEC3PC15CollSurfaceInfoPC13VehicleConfig(
    Moby *self, VEC3 *out, const VEC3 *from, const CollSurfaceInfo *info, const VehicleConfig *config)
{
    VehicleVars *vars = self->vars;
    unsigned int id = 0;

    if (info->type == 2) {
        id = info->moby->type->id;
        if (id == 0xC469A500) {
            int reaction = VehicleObstacle_GetReaction__FPC4Moby(info->moby);
            int result = VehicleObstacle_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(info->moby, 0.0f, 2, 1, 0, 0, 0);

            if (reaction == 1) {
                self->type->damage(self, 5.0f, 2, 1, 0, 0, 0);
                return result != 5;
            }
        } else if (info->moby->type->category == 1) {
            Moby *bomb;

            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, g_rssSoundHandle, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            bomb = StickyBomb_AnyAttachedToMe__FP4Moby(self);
            if (bomb) {
                VEC3 away;

                Vec3Toward(&away, &info->moby->pos, &self->pos);
                StickyBomb_Throw__FP4VEC3P4MobyT1(&away, bomb, info->moby);
            }
            Vehicle_DepenetrateCollision__FP4VEC3PC4VEC3T1f(out, from, &info->normal, config->radius);
            return 0;
        } else if (id == 0x6A1C6CB2 || id == 0x58B3DE40) {
            return 1;
        }
    }

    if (vars->speed >= 10.0f * 0.44704f * (1.0f / 25.0f) && !VehicleTunnel_IsActive__Fv()) {
        if (Vec3Dot(&self->forward, &info->normal) <= -0.15f
            || vars->table->slot[4].call((char *)vars + vars->table->slot[4].offset))
            self->type->damage(self, 5.0f, 2, 1, 0, 0, 0);
    }

    if (id == 0x8A94EE0B) {
        VEC3 old = *out;

        Vehicle_ResolveCollisionDefault__FP4MobyP4VEC3PC4VEC3PC15CollSurfaceInfoPC13VehicleConfig(self, out, from, info, config);
        if (out->y < old.y)
            out->y = old.y;
    } else {
        Vehicle_ResolveCollisionDefault__FP4MobyP4VEC3PC4VEC3PC15CollSurfaceInfoPC13VehicleConfig(self, out, from, info, config);
    }
    return 0;
}
