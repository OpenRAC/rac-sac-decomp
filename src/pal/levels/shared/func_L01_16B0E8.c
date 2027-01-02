/* func_L01_16B0E8 -- 912 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Ages every living point of all trails of an effect system by a twenty-fifth.
 * At each living point three particle channels emit, with a count that falls
 * as the point gets older and a fraction that is kept in the point. A
 * finished point goes from the used list to the free list of its pool, and
 * the trail's point count is lowered.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_0EEF48.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float life_00;
    float rate_04;
    float size_08[2];
    char profile_10[0x28];
    float rate_38;
    float size_3C[2];
    char profile_44[0x2C];
    float rate_70;
    float size_74[2];
    char pad_7C[4];
    char profile_80[0x38];
    char motion_B8[4];
} Config;

typedef struct Point {
    struct Point *next_00;
    Vec3 pos_04;
    float life_10;
    float phase_14;
    float phase_18;
    float phase_1C;
} Point;

typedef struct {
    Point *used_00;
    Point *free_04;
} Pool;

typedef struct Trail {
    struct Trail *next_00;
    int pad_04[2];
    Pool *pool_0C;
    int count_10;
} Trail;

typedef struct {
    int pad_00[2];
    Trail *trails_08;
    int pad_0C[4];
    int emitter_1C;
    int emitter_20;
    int emitter_24;
    int pad_28;
    Config *config_2C;
} System;

typedef struct {
    Vec3 pos;
    float size_0C;
    float size_10;
    char *profile_14;
} Puff;

typedef struct {
    Vec3 pos;
    float size_0C;
    float size_10;
    char *profile_14;
    char *motion_18;
} Drift;

extern float floorf(float x);
extern void EmitParticles__FiPC31SparkSprite_FasterSphereEmitteriff(int emitter, Puff *puff, int count, float first, float step);
extern void EmitParticles__FiPC20STREAK_SphereEmitteriff(int emitter, Puff *puff, int count, float first, float step);
extern void FIRESMOKE_EmitParticlesInSphere__FiPC23FIRESMOKE_SphereEmitteriff(int emitter, Drift *drift, int count, float first, float step);
extern void func_L01_16B090(Point *point);

void func_L01_16B0E8(System *system)
{
    Config *config = system->config_2C;
    int smoke_emitter = system->emitter_1C;
    int burst_emitter = system->emitter_20;
    int drift_emitter = system->emitter_24;
    Puff smoke;
    Puff burst;
    Drift drift;
    float smoke_rate;
    float smoke_step;
    float burst_rate;
    float burst_step;
    float drift_rate;
    float drift_step;
    float inverse_life;
    Trail *trail;

    smoke_rate = config->rate_04;
    smoke_step = 1.0f / smoke_rate;
    smoke.size_0C = config->size_08[0];
    smoke.size_10 = config->size_08[1];
    smoke.profile_14 = config->profile_10;
    burst_rate = config->rate_38;
    burst_step = 1.0f / burst_rate;
    burst.size_0C = config->size_3C[0];
    burst.size_10 = config->size_3C[1];
    burst.profile_14 = config->profile_44;
    drift_rate = config->rate_70;
    drift_step = 1.0f / drift_rate;
    drift.size_0C = config->size_74[0];
    drift.size_10 = config->size_74[1];
    drift.profile_14 = config->profile_80;
    drift.motion_18 = config->motion_B8;
    inverse_life = 1.0f / config->life_00;
    for (trail = system->trails_08; trail != 0; trail = trail->next_00) {
        Pool *pool = trail->pool_0C;
        int count = trail->count_10;
        Point **link = &pool->used_00;
        Point *point;
        Point *next;

        for (point = *link; point != 0; point = next) {
            float life;

            next = point->next_00;
            life = point->life_10 - 1.0f / 25.0f;
            point->life_10 = life;
            if (life > 0.0f) {
                float age;
                float scale;

                smoke.pos = point->pos_04;
                age = life * inverse_life;
                scale = 1.0f / age;
                {
                    float step = smoke_step * scale;
                    float start = point->phase_14;
                    float total = start + smoke_rate * age;
                    float whole = floorf(total);

                    if (whole > 0.0f) {
                        EmitParticles__FiPC31SparkSprite_FasterSphereEmitteriff(smoke_emitter, &smoke, (int)whole, (1.0f - start) * step, step);
                        point->phase_14 = total - whole;
                    } else {
                        point->phase_14 = total;
                    }
                }
                burst.pos = point->pos_04;
                {
                    float step = burst_step * scale;
                    float start = point->phase_18;
                    float total = start + burst_rate * age;
                    float whole = floorf(total);

                    if (whole > 0.0f) {
                        EmitParticles__FiPC20STREAK_SphereEmitteriff(burst_emitter, &burst, (int)whole, (1.0f - start) * step, step);
                        point->phase_18 = total - whole;
                    } else {
                        point->phase_18 = total;
                    }
                }
                drift.pos = point->pos_04;
                {
                    float step = drift_step * scale;
                    float start = point->phase_1C;
                    float total = start + drift_rate * age;
                    float whole = floorf(total);

                    if (whole > 0.0f) {
                        FIRESMOKE_EmitParticlesInSphere__FiPC23FIRESMOKE_SphereEmitteriff(drift_emitter, &drift, (int)whole, (1.0f - start) * step, step);
                        point->phase_1C = total - whole;
                    } else {
                        point->phase_1C = total;
                    }
                }
            } else {
                func_L01_16B090(point);
                count--;
                *link = next;
                point->next_00 = pool->free_04;
                pool->free_04 = point;
                continue;
            }
            link = &point->next_00;
        }
        trail->count_10 = count;
    }
}
