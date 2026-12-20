/* GCSPAR_EmitEnemyBolt__FiPC4VEC3T1PC22GCSPAR_EnemyBoltConfig -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_123FA0.c (commit 3470a58cb).
 */

typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct ParticleParams {
    float first, second;
    Vec3 position, velocity;
    const float *params;
} ParticleParams;

extern void *PAR_Emit__FPiii(int *count, int index, int extra);

void GCSPAR_EmitEnemyBolt__FiPC4VEC3T1PC22GCSPAR_EnemyBoltConfig(int index, const Vec3 *position, const Vec3 *direction,
                 const float *params)
{
    int count;
    ParticleParams *particle = PAR_Emit__FPiii(&count, index, 1);

    if (count != 0) {
        Vec3 *velocity = &particle->velocity;
        Vec3 *destination = &particle->position;
        float scale = -params[3];

        velocity->x = scale * direction->x;
        velocity->y = scale * direction->y;
        velocity->z = scale * direction->z;
        destination->x = position->x - velocity->x;
        destination->y = position->y - velocity->y;
        destination->z = position->z - velocity->z;
        particle->params = params;
        particle->first = 1.0f;
        particle->second = 0.0f;
    }
}
