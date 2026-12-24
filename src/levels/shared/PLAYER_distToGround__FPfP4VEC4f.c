/* PLAYER_distToGround__FPfP4VEC4f -- 228 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Measures how far the ground lies below a position, starting the ray a little
 * above it, and returns the kind of ground found.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct CollSurfaceInfo {
    VEC3 normal;                    /* 0x00 */
    unsigned short flags;           /* 0x0C */
    unsigned short surface;         /* 0x0E */
    char pad_10[0x10];
} CollSurfaceInfo;

typedef struct SurfaceTypeDef {
    int id;                         /* 0x00 */
    char pad_04[0xC];
} SurfaceTypeDef;

extern float D_L01_002D7CC4;
extern SurfaceTypeDef *G_collisionSurfaceTypeDefs;
extern int D_L01_003B5E2C;
extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(
    float *height, CollSurfaceInfo *info, const VEC4 *start, float end, int mask, int flags);

static __inline__ int IsSurface(const SurfaceTypeDef *def, int id)
{
    return def->id == id;
}

int PLAYER_distToGround__FPfP4VEC4f(float *distance, VEC4 *position, float lift)
{
    VEC4 start;
    CollSurfaceInfo info;
    float height;
    unsigned char hit;

    start.x = position->x;
    start.y = position->y + lift;
    start.z = position->z;
    hit = MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(
        &height, &info, &start, start.y - D_L01_002D7CC4, 0x78, 0);
    if (hit) {
        *distance = height - lift;
        if (info.flags & 1) {
            return 5;
        }
        if (info.flags & 8) {
            return 2;
        }
        return IsSurface(&G_collisionSurfaceTypeDefs[info.surface], D_L01_003B5E2C) ? 7 : 0;
    }
    *distance = 1000.0f;
    return 1;
}
