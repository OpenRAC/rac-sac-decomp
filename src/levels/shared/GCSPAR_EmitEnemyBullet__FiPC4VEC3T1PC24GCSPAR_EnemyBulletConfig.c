/* GCSPAR_EmitEnemyBullet__FiPC4VEC3T1PC24GCSPAR_EnemyBulletConfig -- 256 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits one enemy bullet particle at a position, flying along a direction,
 * with its life, speed and fade taken from the bullet configuration.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct GCSPAR_EnemyBulletConfig {
    float speed;        /* 0x00 */
    float unk_04;       /* 0x04 */
    float fadeStart;    /* 0x08 */
    float range;        /* 0x0C */
} GCSPAR_EnemyBulletConfig;

typedef struct EnemyBullet {
    float life;                         /* 0x00 */
    float decay;                        /* 0x04 */
    VEC3 position;                      /* 0x08 */
    VEC3 velocity;                      /* 0x14 */
    float fadeScale;                    /* 0x20 */
    const GCSPAR_EnemyBulletConfig *config; /* 0x24 */
} EnemyBullet;

extern void *PAR_Emit__FPiii(int *count, int system, int wanted);
extern float MobyUtil_GetEnemyProjectileSpeedCoefficient__Fv(void);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

void GCSPAR_EmitEnemyBullet__FiPC4VEC3T1PC24GCSPAR_EnemyBulletConfig(int system, const VEC3 *position,
    const VEC3 *direction, const GCSPAR_EnemyBulletConfig *config)
{
    int count;
    EnemyBullet *bullet = PAR_Emit__FPiii(&count, system, 1);

    if (count != 0) {
        float speed = config->speed * MobyUtil_GetEnemyProjectileSpeedCoefficient__Fv();
        float range = config->range;
        float fadeRange = range - config->fadeStart;
        float duration = range / speed;
        float fadeScale = range / fadeRange;
        float decay = 1.0f / duration;

        Copy(&bullet->position, position);
        Scale(&bullet->velocity, direction, range * decay);
        bullet->life = 1.0f;
        bullet->decay = decay;
        bullet->fadeScale = fadeScale;
        bullet->config = config;
    }
}
