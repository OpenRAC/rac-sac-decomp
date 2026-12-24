/* PostAnimCallback__15ArenaCartSiphonP4Moby -- 300 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the siphon while the camera is near: it either spits out a new set of
 * knives when its timer ends or pours, and always draws the vortex. The
 * camera-updated flag is tested twice when the camera matrix is chosen; the
 * retail code reads and tests it twice as well.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

struct Moby;

typedef struct ArenaCartSiphonConfig {
    int f00;                        /* 0x00 */
    int time;                       /* 0x04 */
    unsigned char spawnsKnives;     /* 0x08 */
} ArenaCartSiphonConfig;

typedef struct ArenaCartSiphon {
    char pad_00[0x0C];
    const ArenaCartSiphonConfig *config;    /* 0x0C */
    char pad_10[0x30];
    VEC4 pos;                       /* 0x40 */
    VEC4 floorPos;                  /* 0x50 */
    char pad_60[0x0C];
    int hasEffect;                  /* 0x6C */
    int timer;                      /* 0x70 */
} ArenaCartSiphon;

extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern const MATRIX4 g_identityMatrix;

extern struct Moby *Arena2CartKnives_Spawn__FP4VEC3(VEC4 *pos);
extern void Arena2CartKnives_SendSiphoned__FP4Moby(struct Moby *moby);
extern void DoPourStart__15ArenaCartSiphon(ArenaCartSiphon *self);
extern void DoPour__15ArenaCartSiphon(ArenaCartSiphon *self);
extern void DoVortex__15ArenaCartSiphon(ArenaCartSiphon *self);

static __inline__ const MATRIX4 *CameraMatrix(void)
{
    return g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;
}

static __inline__ const MATRIX4 *CameraMatrixOrIdentity(void)
{
    return CameraMatrix() ? CameraMatrix() : &g_identityMatrix;
}

static __inline__ float DistanceSquared(const VEC4 *a, const VEC4 *b)
{
    VEC3 d;

    d.x = a->x - b->x;
    d.y = a->y - b->y;
    d.z = a->z - b->z;
    return d.x * d.x + d.y * d.y + d.z * d.z;
}

void PostAnimCallback__15ArenaCartSiphonP4Moby(ArenaCartSiphon *self, struct Moby *moby)
{
    if (DistanceSquared(&CameraMatrixOrIdentity()->row[3], &self->pos) > 4000.0f) {
        return;
    }
    if (self->config->spawnsKnives) {
        if (--self->timer == 0) {
            struct Moby *knives = Arena2CartKnives_Spawn__FP4VEC3(&self->floorPos);

            if (knives != 0) {
                Arena2CartKnives_SendSiphoned__FP4Moby(knives);
            }
            self->timer = 30;
        }
    } else {
        if (self->timer != 0) {
            self->timer--;
            DoPourStart__15ArenaCartSiphon(self);
        }
        DoPour__15ArenaCartSiphon(self);
    }
    DoVortex__15ArenaCartSiphon(self);
}
