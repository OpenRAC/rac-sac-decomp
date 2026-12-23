/* Lvl04PistonBoss_ShootSparks__FP4MobyUi -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Throws the given number of sparks out from the position of the piston boss.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} Moby;

typedef struct STREAK_Config STREAK_Config;

typedef struct STREAK_SphereEmitter {
    VEC3 center;                    /* 0x00 */
    float radius0, radius1;         /* 0x0C */
    const STREAK_Config *config;    /* 0x14 */
} STREAK_SphereEmitter;

extern int D_L11_0028532C;
extern const STREAK_Config g_lvl04PistonSparksConfig;
extern void EmitParticles__FiPC20STREAK_SphereEmitteriff(int system, const STREAK_SphereEmitter *e, int wanted, float age, float step);

static __inline__ void Copy(VEC3 *out, const VEC3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

void Lvl04PistonBoss_ShootSparks__FP4MobyUi(Moby *self, unsigned int count)
{
    STREAK_SphereEmitter emitter;

    Copy(&emitter.center, &self->pos);
    emitter.radius0 = 0.25f;
    emitter.radius1 = 0.5f;
    emitter.config = &g_lvl04PistonSparksConfig;
    EmitParticles__FiPC20STREAK_SphereEmitteriff(D_L11_0028532C, &emitter, count, 0.0f, 0.0f);
}
