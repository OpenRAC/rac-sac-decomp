/* GCS_FIRECRACKER_NoSmokeActorUpdate__FP12ACTOR_Troupe -- 880 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Walks every group of nodes of an emitter and takes one twenty-fifth off the
 * remaining time of each node. The new node count is stored in the group.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/15_giant_clank_metalis/LEVEL_15_114D78.c.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct Node {
    struct Node *next;
    Vec3 position;
    float remaining;
    float phase[3];
} Node;

typedef struct {
    Node *active;
    Node *free;
} Lists;

typedef struct Group {
    struct Group *next;
    char pad04[8];
    Lists *nodes;
    int count;
} Group;

typedef struct {
    float lifetime, first_rate, first_min, first_max;
    unsigned char first_profile[0x30];
    float first_step, second_rate, second_min, second_max;
    unsigned char second_profile[0x34];
    float second_step, third_rate, third_min, third_max;
    unsigned char third_profile[0x1C];
    unsigned char third_extra[0x1C];
    float third_step;
} Settings;

typedef struct {
    char pad00[8];
    Group *groups;
    char pad0C[0x10];
    int first_emitter, second_emitter, third_emitter;
    char pad28[4];
    const Settings *settings;
} Emitter;

typedef struct {
    Vec3 position;
    float radius_min, radius_max;
    const void *profile;
} Emission;

typedef struct {
    Emission common;
    const void *extra;
} EmissionWithExtra;

extern float floorf(float value);
extern void EmitParticles__FiPC23GCS_SPARK_SphereEmitteriff(int emitter, const Emission *params, int count,
                        float position, float step);
extern void EmitParticles__FiPC24GCS_STREAK_SphereEmitteriff(int emitter, const Emission *params, int count,
                        float position, float step);
extern void GCS_BLAST_EmitParticlesInSphere__FiPC23GCS_BLAST_SphereEmitteriff(int emitter, const EmissionWithExtra *params, int count,
                        float position, float step);
extern void GCS_FIRECRACKER_DestroyActor__FPt21GCS_FIRECRACKER_Actor1Z31GCS_FIRECRACKER_NoSmokeEmitData(Node *node);

void GCS_FIRECRACKER_NoSmokeActorUpdate__FP12ACTOR_Troupe(Emitter *emitter)
{
    const Settings *settings = emitter->settings;
    Emission a;
    Emission b;
    EmissionWithExtra c;
    Group *group;
    float inverse_lifetime;
    int first = emitter->first_emitter;
    int second = emitter->second_emitter;
    int third = emitter->third_emitter;
    float first_rate;
    float first_step;
    float second_rate;
    float second_step;
    float third_rate;
    float third_step;

    first_rate = settings->first_rate;
    first_step = settings->first_step;
    a.radius_min = settings->first_min;
    a.radius_max = settings->first_max;
    a.profile = settings->first_profile;
    second_rate = settings->second_rate;
    second_step = settings->second_step;
    b.radius_min = settings->second_min;
    b.radius_max = settings->second_max;
    b.profile = settings->second_profile;
    third_rate = settings->third_rate;
    third_step = settings->third_step;
    c.common.radius_min = settings->third_min;
    c.common.radius_max = settings->third_max;
    c.common.profile = settings->third_profile;
    c.extra = settings->third_extra;
    inverse_lifetime = 1.0f / settings->lifetime;

    for (group = emitter->groups; group != 0; group = group->next) {
        Lists *lists = group->nodes;
        int count = group->count;
        Node **link;
        Node *node;
        Node *next;

        link = &lists->active;
        for (node = *link; node != 0; node = next) {
            next = node->next;
            node->remaining -= 1.0f / 25.0f;
            if (node->remaining > 0.0f) {
                float remaining = node->remaining * inverse_lifetime;
                float inverse = 1.0f / remaining;

                a.position = node->position;
                {
                    float step = first_step * inverse;
                    float phase = node->phase[0];
                    float advance = phase + first_rate * remaining;
                    float whole = floorf(advance);

                    if (whole > 0.0f) {
                        EmitParticles__FiPC23GCS_SPARK_SphereEmitteriff(first, &a, (int)whole, (1.0f - phase) * step, step);
                        node->phase[0] = advance - whole;
                    } else {
                        node->phase[0] = advance;
                    }
                }

                b.position = node->position;
                {
                    float step = second_step * inverse;
                    float phase = node->phase[1];
                    float advance = phase + second_rate * remaining;
                    float whole = floorf(advance);

                    if (whole > 0.0f) {
                        EmitParticles__FiPC24GCS_STREAK_SphereEmitteriff(second, &b, (int)whole, (1.0f - phase) * step, step);
                        node->phase[1] = advance - whole;
                    } else {
                        node->phase[1] = advance;
                    }
                }

                c.common.position = node->position;
                {
                    float step = third_step * inverse;
                    float phase = node->phase[2];
                    float advance = phase + third_rate * remaining;
                    float whole = floorf(advance);

                    if (whole > 0.0f) {
                        GCS_BLAST_EmitParticlesInSphere__FiPC23GCS_BLAST_SphereEmitteriff(third, &c, (int)whole, (1.0f - phase) * step, step);
                        node->phase[2] = advance - whole;
                    } else {
                        node->phase[2] = advance;
                    }
                }
            } else {
                count--;
                GCS_FIRECRACKER_DestroyActor__FPt21GCS_FIRECRACKER_Actor1Z31GCS_FIRECRACKER_NoSmokeEmitData(node);
                *link = next;
                node->next = lists->free;
                lists->free = node;
                continue;
            }
            link = &node->next;
        }
        group->count = count;
    }
}
