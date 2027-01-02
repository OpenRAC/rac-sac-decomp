/* func_L01_14FD50 -- 1188 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Ages every node of an effect and removes the ones whose life is over. Each living
 * node emits chute, streak and fire smoke particles at its position, at rates
 * that fall with its remaining life; fractions carry over to the next tick.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct CHUTE_Config { char pad_00[0x6C]; } CHUTE_Config;
typedef struct STREAK_Config { char pad_00[0x2C]; } STREAK_Config;
typedef struct FIRESMOKE_Config { char pad_00[0x38]; } FIRESMOKE_Config;
typedef struct FIRESMOKE_Ramp { char pad_00[4]; } FIRESMOKE_Ramp;

typedef struct CHUTE_SphereEmitter {
    VEC3 center;                    /* 0x00 */
    float field_0C;                 /* 0x0C */
    float field_10;                 /* 0x10 */
    const CHUTE_Config *config;     /* 0x14 */
} CHUTE_SphereEmitter;

typedef struct STREAK_SphereEmitter {
    VEC3 center;                    /* 0x00 */
    float field_0C;                 /* 0x0C */
    float field_10;                 /* 0x10 */
    const STREAK_Config *config;    /* 0x14 */
} STREAK_SphereEmitter;

typedef struct FIRESMOKE_SphereEmitter {
    VEC3 center;                    /* 0x00 */
    float field_0C;                 /* 0x0C */
    float field_10;                 /* 0x10 */
    const FIRESMOKE_Config *config; /* 0x14 */
    const FIRESMOKE_Ramp *ramp;     /* 0x18 */
} FIRESMOKE_SphereEmitter;

typedef struct EffectParams {
    float lifetime;                 /* 0x000 */
    float chuteRate;                /* 0x004 */
    float field_08;                 /* 0x008 */
    float field_0C;                 /* 0x00C */
    CHUTE_Config chute;             /* 0x010 */
    float streakRate;               /* 0x07C */
    float field_80;                 /* 0x080 */
    float field_84;                 /* 0x084 */
    STREAK_Config streak;           /* 0x088 */
    float sparkRate;                /* 0x0B4 */
    float field_B8;                 /* 0x0B8 */
    float field_BC;                 /* 0x0BC */
    STREAK_Config spark;            /* 0x0C0 */
    float smokeRate;                /* 0x0EC */
    float field_F0;                 /* 0x0F0 */
    float field_F4;                 /* 0x0F4 */
    FIRESMOKE_Config smoke;         /* 0x0F8 */
    FIRESMOKE_Ramp smokeRamp;       /* 0x130 */
} EffectParams;

typedef struct Node {
    struct Node *next;              /* 0x00 */
    VEC3 pos;                       /* 0x04 */
    float life;                     /* 0x10 */
    float chuteCarry;               /* 0x14 */
    float streakCarry;              /* 0x18 */
    float sparkCarry;               /* 0x1C */
    float smokeCarry;               /* 0x20 */
} Node;

/* Heads of the used and the free nodes of a group. */
typedef struct NodeList {
    Node *used;                     /* 0x00 */
    Node *free;                     /* 0x04 */
} NodeList;

typedef struct Group {
    struct Group *next;             /* 0x00 */
    char pad_04[8];
    NodeList *list;                 /* 0x0C */
    int count;                      /* 0x10 */
} Group;

typedef struct Effect {
    char pad_00[8];
    Group *groups;                  /* 0x08 */
    char pad_0C[0x10];
    int chuteSystem;                /* 0x1C */
    int streakSystem;               /* 0x20 */
    int sparkSystem;                /* 0x24 */
    int smokeSystem;                /* 0x28 */
    const EffectParams *params;     /* 0x2C */
} Effect;

extern float floorf(float x);
extern void func_L01_150818(void *node);
extern void EmitParticles__FiPC19CHUTE_SphereEmitteriff(
    int system, const CHUTE_SphereEmitter *emitter, int count, float start, float step);
extern void EmitParticles__FiPC20STREAK_SphereEmitteriff(
    int system, const STREAK_SphereEmitter *emitter, int count, float start, float step);
extern void FIRESMOKE_EmitParticlesInSphere__FiPC23FIRESMOKE_SphereEmitteriff(
    int system, const FIRESMOKE_SphereEmitter *emitter, int count, float start, float step);

void func_L01_14FD50(Effect *self)
{
    const EffectParams *params = self->params;
    CHUTE_SphereEmitter chuteEmitter;
    STREAK_SphereEmitter streakEmitter;
    STREAK_SphereEmitter sparkEmitter;
    FIRESMOKE_SphereEmitter smokeEmitter;
    int chuteSystem;
    float chuteRate;
    float chuteInterval;
    int streakSystem;
    float streakRate;
    float streakInterval;
    int sparkSystem;
    float sparkRate;
    float sparkInterval;
    int smokeSystem;
    float smokeRate;
    float smokeInterval;
    float lifeScale;
    Group *group;

    chuteSystem = self->chuteSystem;
    chuteRate = params->chuteRate;
    chuteInterval = chuteSystem != 0 ? 1.0f / chuteRate : 0.0f;
    chuteEmitter.field_0C = params->field_08;
    chuteEmitter.field_10 = params->field_0C;
    chuteEmitter.config = &params->chute;

    streakSystem = self->streakSystem;
    streakRate = params->streakRate;
    streakInterval = streakSystem != 0 ? 1.0f / streakRate : 0.0f;
    streakEmitter.field_0C = params->field_80;
    streakEmitter.field_10 = params->field_84;
    streakEmitter.config = &params->streak;

    sparkSystem = self->sparkSystem;
    sparkRate = params->sparkRate;
    sparkInterval = sparkSystem != 0 ? 1.0f / sparkRate : 0.0f;
    sparkEmitter.field_0C = params->field_B8;
    sparkEmitter.field_10 = params->field_BC;
    sparkEmitter.config = &params->spark;

    smokeSystem = self->smokeSystem;
    smokeRate = params->smokeRate;
    smokeInterval = smokeSystem != 0 ? 1.0f / smokeRate : 0.0f;
    smokeEmitter.field_0C = params->field_F0;
    smokeEmitter.field_10 = params->field_F4;
    smokeEmitter.config = &params->smoke;
    smokeEmitter.ramp = &params->smokeRamp;

    lifeScale = 1.0f / self->params->lifetime;
    for (group = self->groups; group != 0; group = group->next) {
        NodeList *list = group->list;
        int count = group->count;
        Node **link = &list->used;
        Node *node;
        Node *next;

        for (node = *link; node != 0; node = next) {
            next = node->next;

            node->life -= 1.0f / 25.0f;
            if (node->life > 0.0f) {
                float strength = node->life * lifeScale;
                float spacing = 1.0f / strength;

                if (chuteSystem != 0) {
                    float carry;
                    float total;
                    float step;
                    float whole;

                    chuteEmitter.center = node->pos;
                    carry = node->chuteCarry;
                    total = carry + chuteRate * strength;
                    step = chuteInterval * spacing;
                    whole = floorf(total);
                    if (whole > 0.0f) {
                        EmitParticles__FiPC19CHUTE_SphereEmitteriff(
                            chuteSystem, &chuteEmitter, (int)whole, (1.0f - carry) * step, step);
                        node->chuteCarry = total - whole;
                    } else {
                        node->chuteCarry = total;
                    }
                }
                if (streakSystem != 0) {
                    float carry;
                    float total;
                    float step;
                    float whole;

                    streakEmitter.center = node->pos;
                    carry = node->streakCarry;
                    total = carry + streakRate * strength;
                    step = streakInterval * spacing;
                    whole = floorf(total);
                    if (whole > 0.0f) {
                        EmitParticles__FiPC20STREAK_SphereEmitteriff(
                            streakSystem, &streakEmitter, (int)whole, (1.0f - carry) * step, step);
                        node->streakCarry = total - whole;
                    } else {
                        node->streakCarry = total;
                    }
                }
                if (sparkSystem != 0) {
                    float carry;
                    float total;
                    float step;
                    float whole;

                    sparkEmitter.center = node->pos;
                    carry = node->sparkCarry;
                    total = carry + sparkRate * strength;
                    step = sparkInterval * spacing;
                    whole = floorf(total);
                    if (whole > 0.0f) {
                        EmitParticles__FiPC20STREAK_SphereEmitteriff(
                            sparkSystem, &sparkEmitter, (int)whole, (1.0f - carry) * step, step);
                        node->sparkCarry = total - whole;
                    } else {
                        node->sparkCarry = total;
                    }
                }
                if (smokeSystem != 0) {
                    float carry;
                    float total;
                    float step;
                    float whole;

                    smokeEmitter.center = node->pos;
                    carry = node->smokeCarry;
                    total = carry + smokeRate * strength;
                    step = smokeInterval * spacing;
                    whole = floorf(total);
                    if (whole > 0.0f) {
                        FIRESMOKE_EmitParticlesInSphere__FiPC23FIRESMOKE_SphereEmitteriff(
                            smokeSystem, &smokeEmitter, (int)whole, (1.0f - carry) * step, step);
                        node->smokeCarry = total - whole;
                    } else {
                        node->smokeCarry = total;
                    }
                }
            } else {
                func_L01_150818(node);
                count--;
                *link = next;
                node->next = list->free;
                list->free = node;
                continue;
            }
            link = &node->next;
        }
        group->count = count;
    }
}
