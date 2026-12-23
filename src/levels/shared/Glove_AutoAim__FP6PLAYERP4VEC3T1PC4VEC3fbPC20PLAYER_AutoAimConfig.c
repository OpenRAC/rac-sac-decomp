/* Glove_AutoAim__FP6PLAYERP4VEC3T1PC4VEC3fbPC20PLAYER_AutoAimConfig -- 520 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks for an auto-aim target of a glove and reports the ground point under it
 * and the ground normal there; without ground, the position of the target itself.
 */

typedef struct VEC3 {
    float x; /* 0x00 */
    float y; /* 0x04 */
    float z; /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x; /* 0x00 */
    float y; /* 0x04 */
    float z; /* 0x08 */
    float w; /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4]; /* 0x00 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
} Moby;

typedef struct CollSurfaceInfo {
    VEC3 normal; /* 0x00 */
    float field_0C;
    int field_10; /* 0x10 */
    int field_14; /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

struct PLAYER;
struct PLAYER_AutoAimConfig;

extern const VEC3 G_UpVector;
extern float D_L01_002D7CC4;
extern const MATRIX4 *PLAYER_GetAimMatrix__FP6PLAYER(struct PLAYER *player);
extern Moby *PLAYER_AutoAim__FP6PLAYERP4VEC3PC7MATRIX4PC4VEC3fbPC20PLAYER_AutoAimConfig(
    struct PLAYER *player, VEC3 *aimPoint, const MATRIX4 *aim, const VEC3 *from, float range,
    int flag, const struct PLAYER_AutoAimConfig *config);
extern int MOBYCOLL_CollideDownRayWithWorldFilterMoby__FPfP15CollSurfaceInfoPC4VEC3fiiP4Moby(
    float *distance, CollSurfaceInfo *surface, const VEC3 *origin, float length, int category,
    int mask, Moby *filter);

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void AddVector(VEC3 *out, const VEC3 *in)
{
    out->x += in->x;
    out->y += in->y;
    out->z += in->z;
}

static __inline__ float LengthSquared(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ int IsNearZero(float value)
{
    if (!(__builtin_fabsf(value) <= 0.00001f)) {
        return 0;
    }
    return 1;
}

static __inline__ int IsZeroVector(const VEC3 *v)
{
    return IsNearZero(LengthSquared(v));
}

static __inline__ void InitSurface(CollSurfaceInfo *surface)
{
    surface->field_14 = 0;
    surface->field_10 = 0;
}

Moby *Glove_AutoAim__FP6PLAYERP4VEC3T1PC4VEC3fbPC20PLAYER_AutoAimConfig(
    struct PLAYER *player, VEC3 *point, VEC3 *normal, const VEC3 *from, float range, int flag,
    const struct PLAYER_AutoAimConfig *config)
{
    VEC3 aimPoint;
    CollSurfaceInfo surface;
    VEC3 origin;
    float distance;
    unsigned char hit;
    Moby *target;

    target = PLAYER_AutoAim__FP6PLAYERP4VEC3PC7MATRIX4PC4VEC3fbPC20PLAYER_AutoAimConfig(
        player, &aimPoint, PLAYER_GetAimMatrix__FP6PLAYER(player), from, range, flag, config);
    if (target == 0) {
        return 0;
    }
    InitSurface(&surface);
    distance = 0.0f;
    CopyVector(&origin, (const VEC3 *)&target->matrix.row[3]);
    AddVector(&origin, (const VEC3 *)&target->matrix.row[1]);
    hit = MOBYCOLL_CollideDownRayWithWorldFilterMoby__FPfP15CollSurfaceInfoPC4VEC3fiiP4Moby(
        &distance, &surface, &origin, origin.y - D_L01_002D7CC4, 8, 0, target);
    if (hit) {
        unsigned char noNormal;

        point->x = origin.x;
        point->y = origin.y + (0.01f - distance);
        point->z = origin.z;
        noNormal = IsZeroVector(&surface.normal);
        if (!noNormal) {
            CopyVector(normal, &surface.normal);
        } else {
            CopyVector(normal, &G_UpVector);
        }
    } else {
        CopyVector(point, (const VEC3 *)&target->matrix.row[3]);
        CopyVector(normal, &G_UpVector);
    }
    return target;
}
