/* Level08TurretBullet_EmitSpark__FP4Moby -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits three upward sparks at the bullet's position.
 */

typedef struct VEC3 {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
} VEC3;

typedef struct STREAK_Config STREAK_Config;

typedef struct STREAK_ConeEmitter {
    VEC3 center;                /* 0x00 */
    float radius0;              /* 0x0C */
    float radius1;              /* 0x10 */
    VEC3 axis;                  /* 0x14 */
    float minCosine;            /* 0x20 */
    const STREAK_Config *config; /* 0x24 */
} STREAK_ConeEmitter;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
} Moby;

extern const VEC3 G_UpVector;
extern signed char D_L22_0027D12C;
extern const STREAK_Config D_L22_002BB270;

extern void EmitParticles__FiPC18STREAK_ConeEmitteriff(int system, const STREAK_ConeEmitter *e, int wanted,
                                                       float age, float step);

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

void Level08TurretBullet_EmitSpark__FP4Moby(Moby *self)
{
    STREAK_ConeEmitter emitter;

    Copy(&emitter.center, &self->pos);
    Copy(&emitter.axis, &G_UpVector);
    emitter.minCosine = 0.0f;
    emitter.radius0 = 0.01f;
    emitter.radius1 = 0.01f;
    emitter.config = &D_L22_002BB270;
    EmitParticles__FiPC18STREAK_ConeEmitteriff(D_L22_0027D12C, &emitter, 3, 0.0f, 0.0f);
}
