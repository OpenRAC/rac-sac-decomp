/* SwarmManager_SetBeeHQ__FP4MobyP4VEC4 -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Places the bees' hive: takes a position, lifts it off the floor found below
 * it and stores it in the moby.
 */
typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    float x, y, z, w;
} VEC4;

typedef struct {
    char pad_00[0x20];
} CollSurfaceInfo;

typedef struct {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
} Moby;

extern float D_L03_00302A44;
extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(float *distance, CollSurfaceInfo *info, const VEC3 *pos, float height, int flags, int unk);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void SwarmManager_SetBeeHQ__FP4MobyP4VEC4(Moby *self, VEC4 *position)
{
    VEC3 pos;
    CollSurfaceInfo info;
    float distance;

    pos.x = position->x;
    pos.y = position->y;
    pos.z = position->z;
    distance = 0.0f;
    if (MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(&distance, &info, &pos, position->y - D_L03_00302A44, 0x28, 0) & 0xFF) {
        if (distance < 1.1f) {
            pos.y -= distance - 1.1f;
        }
    }
    CopyVec3(&self->pos, &pos);
}
