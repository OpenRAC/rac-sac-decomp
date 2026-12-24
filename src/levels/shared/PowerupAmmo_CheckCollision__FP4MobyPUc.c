/* PowerupAmmo_CheckCollision__FP4MobyPUc -- 428 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves an ammo pickup against the world: it bounces off what it hits. Returns 1 and
 * the next mode when it came to rest on a floor or touched a surface that hands it
 * to the player at once.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Sphere {
    VEC3 center;                    /* 0x00 */
    float radius;                   /* 0x0C */
} Sphere;

typedef struct CollSurfaceInfo {
    VEC3 normal;                    /* 0x00 */
    unsigned short flags;           /* 0x0C */
    char pad_0E[0x12];
} CollSurfaceInfo;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} Moby;

extern int MOBYCOLL_IntersectSphereWithWorld__FP4VEC3N30PfP15CollSurfaceInfoPC4VEC3fiiiUib(VEC3 *center, VEC3 *point, VEC3 *p2, VEC3 *p3, float *time, CollSurfaceInfo *surface, const VEC3 *position, float radius, int a, int b, int c, unsigned int d, int e);
extern int PowerupAmmo_HandleCollision__FP4MobyPC4VEC3P4VEC3T1(Moby *self, const VEC3 *from, VEC3 *to, const VEC3 *normal);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC3 *position, float height, float *floor, int snap);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

int PowerupAmmo_CheckCollision__FP4MobyPUc(Moby *self, unsigned char *mode)
{
    int result = 0;
    Sphere sphere;
    VEC3 center;
    VEC3 point;
    VEC3 p2;
    VEC3 p3;
    CollSurfaceInfo surface;
    float time;

    Copy(&sphere.center, &self->pos);
    sphere.radius = 0.18f;
    sphere.center.y += sphere.radius;
    if (MOBYCOLL_IntersectSphereWithWorld__FP4VEC3N30PfP15CollSurfaceInfoPC4VEC3fiiiUib(&center, &point, &p2, &p3, &time, &surface, &sphere.center, sphere.radius, 0x838, 0, 0, 0, 1)) {
        Copy(&sphere.center, &center);
        if (surface.flags & 8) {
            result = 1;
            if (mode != 0) {
                *mode = 3;
            }
        } else if (PowerupAmmo_HandleCollision__FP4MobyPC4VEC3P4VEC3T1(self, &point, &sphere.center, &surface.normal)) {
            if (mode != 0) {
                *mode = 2;
            }
            GU_ClampToFloor__FP4VEC3fPfb(&self->pos, 0.2f, 0, 1);
            self->pos.y += 0.1f;
            return 1;
        }
    }
    Copy(&self->pos, &sphere.center);
    self->pos.y -= 0.18f;
    return result;
}
