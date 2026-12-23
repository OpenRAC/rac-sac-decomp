/* SparkSprite_UpdateInternal__FP8Particle -- 644 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves, slows, turns and fades a spark sprite. Destroys it at the end of its life,
 * once it has shrunk to nothing or when it comes close to the camera, and then returns 0.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX4 {
    float row[3][4];                /* 0x00 */
    VEC3 pos;                       /* 0x30 */
    float w;                        /* 0x3C */
} MATRIX4;

typedef struct SparkMotion {
    VEC3 vel;                       /* 0x00 */
    float life;                     /* 0x0C */
    float fadeLife;                 /* 0x10: the spark fades below this */
    float turnSin;                  /* 0x14 */
    float turnCos;                  /* 0x18 */
    float growth;                   /* 0x1C */
    float gravity;                  /* 0x20 */
    float damping;                  /* 0x24 */
    char pad_28[4];
    float fadeStep;                 /* 0x2C */
    char pad_30[2];
    signed char dieNearCamera;      /* 0x32 */
    signed char dieWhenSmall;       /* 0x33 */
} SparkMotion;

typedef struct Particle {
    char pad_00[8];
    unsigned int color;             /* 0x08 */
    VEC3 pos;                       /* 0x0C */
    float size;                     /* 0x18 */
    float dirX;                     /* 0x1C */
    float dirY;                     /* 0x20 */
    SparkMotion motion;             /* 0x24 */
} Particle;

extern MATRIX4 g_cam_worldMat;
extern Particle *g_part_updatingPar;
extern void PAR_UnitDestroy__FPv(void *p);
extern unsigned int fptoui(float x);

#define KILL_SPARK(particle) do { \
    if ((particle) != 0) { \
        if ((particle) == g_part_updatingPar) g_part_updatingPar = 0; \
        else PAR_UnitDestroy__FPv(particle); \
    } \
    return 0; \
} while (0)

static __inline__ void AddVec(VEC3 *d, const VEC3 *s)
{
    d->x += s->x;
    d->y += s->y;
    d->z += s->z;
}

int SparkSprite_UpdateInternal__FP8Particle(Particle *self)
{
    SparkMotion *motion = &self->motion;
    const MATRIX4 *camera;

    self->size += motion->growth;
    motion->life -= 1.0f;
    if (motion->life <= 0.0f || (motion->dieWhenSmall && self->size < 0.0f)) {
        KILL_SPARK(self);
    }
    camera = &g_cam_worldMat;
    if (motion->dieNearCamera
        && __builtin_fabsf(camera->pos.x - self->pos.x) < 3.0f
        && __builtin_fabsf(camera->pos.y - self->pos.y) < 3.0f
        && __builtin_fabsf(camera->pos.z - self->pos.z) < 3.0f) {
        KILL_SPARK(self);
    }
    if (motion->life < motion->fadeLife) {
        float alpha = (float)(self->color >> 24) - motion->fadeStep;
        unsigned int color = self->color;

        if (alpha < 0.0f) {
            alpha = 0.0f;
        }
        self->color = (fptoui(alpha) << 24) | (color & 0xFFFFFF);
    }
    AddVec(&self->pos, &motion->vel);
    motion->vel.y -= motion->gravity;
    motion->vel.x *= motion->damping;
    motion->vel.z *= motion->damping;
    if (motion->vel.y > 0.0f) {
        motion->vel.y *= motion->damping;
    }
    {
        float s = motion->turnSin;
        float c = motion->turnCos;
        float y = self->dirY;
        float x = self->dirX;

        self->dirY = c * y - s * x;
        self->dirX = c * x + s * y;
    }
    return 1;
}
