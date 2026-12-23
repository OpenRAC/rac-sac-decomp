/* PLAYER_CheckWaterState__FP6PLAYERPfT1UsPb -- 268 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the player is in water. Over level water it stores how far
 * the given height is above it, less 1000, and returns 2. Otherwise, when the
 * flag asks for it, it looks for ground below, stores the distance to it (1000
 * when there is none) and returns 2; in the other cases it returns 1.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct CollSurfaceInfo {
    char pad_00[0x20];
} CollSurfaceInfo;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
} PLAYER;

extern float D_L01_002D7CC4;
extern int GU_CheckLevelWater__FfPf(float height, float *water);
extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(float *hitHeight, CollSurfaceInfo *info, const VEC4 *from, float bottom, int mask, int unk);

int PLAYER_CheckWaterState__FP6PLAYERPfT1UsPb(PLAYER *self, float *height, float *water, unsigned short flags, unsigned char *unused)
{
    if (GU_CheckLevelWater__FfPf(*height, water)) {
        *height = *water - 1000.0f;
        return 2;
    }
    if (flags & 8) {
        if (water != 0) {
            VEC4 from;
            CollSurfaceInfo info;
            float ground;

            *water = *height;
            from.x = self->pos.x;
            from.y = *height - 1e-05f;
            from.z = self->pos.z;
            if ((unsigned char)MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(&ground, &info, &from, from.y - D_L01_002D7CC4, 0x68, 0)) {
                *height = from.y - ground;
            } else {
                *height = from.y - 1000.0f;
            }
            return 2;
        }
    }
    return 1;
}
