/* func_L01_16BD38 -- 920 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Ages the emitters of an effect made of three particle systems. For every
 * emitter in the block list it takes one twenty-fifth of a second from the
 * remaining time. While time is left, it adds the three emission rates,
 * scaled by the remaining part of the lifetime, to three fractional counters
 * and emits the whole part of each counter as particles at the emitter's
 * position, spread over the frame. When the time is over it moves the emitter
 * from the active to the unused list and lowers the count.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_0EFB78.c.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char data[0x28];
} SparkRanges;

typedef struct {
    char data[0x2C];
} SmokeRanges;

typedef struct {
    char data[0x34];
} DebrisRanges;

typedef struct {
    float lifetime;
    float sparkRate;
    float sparkSizeMin;
    float sparkSizeMax;
    SparkRanges sparks;
    float smokeRate;
    float smokeRadiusMin;
    float smokeRadiusMax;
    SmokeRanges smoke;
    float debrisRate;
    float debrisRadiusMin;
    float debrisRadiusMax;
    DebrisRanges debris;
    char debrisFlags[0x1C];
} Config;

typedef struct {
    Vec3 origin;
    float sizeMin;
    float sizeMax;
    SparkRanges *ranges;
} SparkEmission;

typedef struct {
    Vec3 origin;
    float radiusMin;
    float radiusMax;
    SmokeRanges *ranges;
} SmokeEmission;

typedef struct {
    Vec3 origin;
    float radiusMin;
    float radiusMax;
    float xScale;
    float yzScale;
    DebrisRanges *ranges;
    char *flags;
} DebrisEmission;

typedef struct Emitter {
    struct Emitter *next;
    Vec3 position;
    float timeLeft;
    float sparks;
    float smoke;
    float debris;
} Emitter;

typedef struct {
    Emitter *active;
    Emitter *unused;
} EmitterList;

typedef struct Block {
    struct Block *next;
    char pad04[8];
    EmitterList *list;
    int count;
} Block;

typedef struct {
    char pad00[8];
    Block *blocks;
    char pad0C[0x10];
    int sparkStream;
    int smokeStream;
    int debrisStream;
    char pad28[4];
    Config *config;
} Effect;

extern float floorf(float x);
extern void EmitParticles__FiPC31SparkSprite_FasterSphereEmitteriff(int stream, SparkEmission *emission, int count, float time, float step);
extern void EmitParticles__FiPC20STREAK_SphereEmitteriff(int stream, SmokeEmission *emission, int count, float time, float step);
extern void BLAST_EmitParticlesInSphere__FiPC19BLAST_SphereEmitteriff(int stream, DebrisEmission *emission, int count, float time, float step);
extern void func_L01_16BCB8(void *emitter);

static __inline__ void EmitSparks(int stream, SparkEmission *emission, float rate, float step, float life, float inverseLife, float *carried)
{
    float before;
    float total;
    float whole;

    before = *carried;
    total = before + rate * life;
    step *= inverseLife;
    whole = floorf(total);
    if (whole > 0.0f) {
        EmitParticles__FiPC31SparkSprite_FasterSphereEmitteriff(stream, emission, (int)whole, (1.0f - before) * step, step);
        *carried = total - whole;
    } else {
        *carried = total;
    }
}

static __inline__ void EmitSmoke(int stream, SmokeEmission *emission, float rate, float step, float life, float inverseLife, float *carried)
{
    float before;
    float total;
    float whole;

    before = *carried;
    total = before + rate * life;
    step *= inverseLife;
    whole = floorf(total);
    if (whole > 0.0f) {
        EmitParticles__FiPC20STREAK_SphereEmitteriff(stream, emission, (int)whole, (1.0f - before) * step, step);
        *carried = total - whole;
    } else {
        *carried = total;
    }
}

static __inline__ void EmitDebris(int stream, DebrisEmission *emission, float rate, float step, float life, float inverseLife, float *carried)
{
    float before;
    float total;
    float whole;

    before = *carried;
    total = before + rate * life;
    step *= inverseLife;
    whole = floorf(total);
    if (whole > 0.0f) {
        BLAST_EmitParticlesInSphere__FiPC19BLAST_SphereEmitteriff(stream, emission, (int)whole, (1.0f - before) * step, step);
        *carried = total - whole;
    } else {
        *carried = total;
    }
}

void func_L01_16BD38(Effect *effect)
{
    Config *config = effect->config;
    int sparkStream = effect->sparkStream;
    int smokeStream = effect->smokeStream;
    int debrisStream = effect->debrisStream;
    SparkEmission sparks;
    SmokeEmission smoke;
    DebrisEmission debris;
    float sparkRate;
    float sparkStep;
    float smokeRate;
    float smokeStep;
    float debrisRate;
    float debrisStep;
    float inverseLifetime;
    Block *block;

    sparkRate = config->sparkRate;
    sparkStep = 1.0f / sparkRate;
    sparks.sizeMin = config->sparkSizeMin;
    sparks.sizeMax = config->sparkSizeMax;
    sparks.ranges = &config->sparks;
    smokeRate = config->smokeRate;
    smokeStep = 1.0f / smokeRate;
    smoke.radiusMin = config->smokeRadiusMin;
    smoke.radiusMax = config->smokeRadiusMax;
    smoke.ranges = &config->smoke;
    debrisRate = config->debrisRate;
    debrisStep = 1.0f / debrisRate;
    debris.radiusMin = config->debrisRadiusMin;
    debris.radiusMax = config->debrisRadiusMax;
    debris.ranges = &config->debris;
    debris.flags = config->debrisFlags;
    debris.xScale = 1.0f;
    debris.yzScale = 1.0f;
    inverseLifetime = 1.0f / config->lifetime;

    for (block = effect->blocks; block; block = block->next) {
        EmitterList *list = block->list;
        int count = block->count;
        Emitter **link = &list->active;
        Emitter *emitter;
        Emitter *next;

        for (emitter = *link; emitter; emitter = next) {
            next = emitter->next;
            emitter->timeLeft -= 1.0f / 25.0f;
            if (emitter->timeLeft > 0.0f) {
                float life = emitter->timeLeft * inverseLifetime;
                float inverseLife = 1.0f / life;

                sparks.origin = emitter->position;
                EmitSparks(sparkStream, &sparks, sparkRate, sparkStep, life, inverseLife, &emitter->sparks);
                smoke.origin = emitter->position;
                EmitSmoke(smokeStream, &smoke, smokeRate, smokeStep, life, inverseLife, &emitter->smoke);
                debris.origin = emitter->position;
                EmitDebris(debrisStream, &debris, debrisRate, debrisStep, life, inverseLife, &emitter->debris);
            } else {
                func_L01_16BCB8(emitter);
                count--;
                *link = next;
                emitter->next = list->unused;
                list->unused = emitter;
                continue;
            }
            link = &emitter->next;
        }
        block->count = count;
    }
}
