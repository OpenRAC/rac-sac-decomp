/* CLANK_GetCollisionSphere__FP5CLANKP6Sphere -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the sphere Clank collides with: placed along his up axis, larger and
 * higher while he is in the air.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Sphere {
    VEC3 pos;                               /* 0x00 */
    float radius;                           /* 0x0C */
} Sphere;

typedef struct CLANK {
    char pad_000[0x30];
    VEC3 pos;                               /* 0x030 */
    char pad_03C[0x1B0];
    VEC3 up;                                /* 0x1EC */
} CLANK;

extern unsigned char CLANK_IsOnGround__FP6PLAYER(CLANK *player);

static __inline__ void AddScaled(VEC3 *out, const VEC3 *base, const VEC3 *dir, float scale)
{
    out->x = base->x + dir->x * scale;
    out->y = base->y + dir->y * scale;
    out->z = base->z + dir->z * scale;
}

void CLANK_GetCollisionSphere__FP5CLANKP6Sphere(CLANK *self, Sphere *sphere)
{
    float offset = 0.4f;

    sphere->radius = 0.25f;
    if (!CLANK_IsOnGround__FP6PLAYER(self)) {
        sphere->radius += 0.1f;
        offset = 0.55f;
    }
    AddScaled(&sphere->pos, &self->pos, &self->up, offset);
}
