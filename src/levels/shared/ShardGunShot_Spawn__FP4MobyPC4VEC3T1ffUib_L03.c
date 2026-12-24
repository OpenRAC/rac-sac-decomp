/* ShardGunShot_Spawn__FP4MobyPC4VEC3T1ffUib -- 272 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fires a shard gun shot: a ray gives the distance to what it hits, a miss gets
 * a random distance.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

struct Moby;

typedef struct CollSurfaceInfo {
    VEC3 normal; /* 0x00 */
    int field_0C;
    struct Moby *moby; /* 0x10 */
    int type;          /* 0x14 */
    int field_18[2];
} CollSurfaceInfo;

extern int rand(void);
extern int MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi(float *hit, CollSurfaceInfo *info, const VEC3 *from, const VEC3 *dir, float length, int a, int b, const struct Moby *ignore, unsigned int c, unsigned int d);
extern struct Moby *ShardGunShot_SpawnAtDist__FP4MobyPC4VEC3T1fffUib(struct Moby *owner, const VEC3 *pos, const VEC3 *dir, float speed, float distance, float size, unsigned int damage, int reflected);

static __inline__ float RandFloat(float max)
{
    return rand() * (1.0f / 2147483648.0f) * max;
}

struct Moby *ShardGunShot_Spawn__FP4MobyPC4VEC3T1ffUib(struct Moby *owner, const VEC3 *pos, const VEC3 *dir, float range, float charge, unsigned int level, int reflected)
{
    CollSurfaceInfo info;
    float dist = 0.0f;

    if (MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi(&dist, &info, pos, dir, range, 40, 0, owner, 0, 0)) {
        return ShardGunShot_SpawnAtDist__FP4MobyPC4VEC3T1fffUib(owner, pos, dir, range, dist, charge, level, 0);
    }
    return ShardGunShot_SpawnAtDist__FP4MobyPC4VEC3T1fffUib(owner, pos, dir, range, RandFloat(4.6f), charge, level, reflected);
}
