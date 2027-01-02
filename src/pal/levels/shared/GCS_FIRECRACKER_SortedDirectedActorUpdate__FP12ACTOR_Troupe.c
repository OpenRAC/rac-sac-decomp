/* GCS_FIRECRACKER_SortedDirectedActorUpdate__FP12ACTOR_Troupe
 * -- 944 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Walks every group of nodes of one effect and lowers the remaining time of
 * each node by one twenty-fifth of a second. A living node emits three kinds of
 * particles at rates that scale with its remaining life; each kind keeps a
 * fractional phase in the node and passes the whole number of particles, the
 * age of the first one and the time step to its emitter.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/15_giant_clank_metalis/LEVEL_15_114590.c.
 */

typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Node {
    struct Node *next;
    Vec3 position;
    float remaining;
    float smoke_phase;
    float spark_phase;
    float glow_phase;
    Vec3 direction;
    float speed;
} Node;

typedef struct NodeLists {
    Node *head;
    Node *free;
} NodeLists;

typedef struct Group {
    struct Group *next;
    char pad04[8];
    NodeLists *lists;
    int count;
} Group;

typedef struct Config {
    float duration;
    float smoke_rate;
    float smoke_low;
    float smoke_high;
    char smoke[0x30];
    float smoke_age;
    float spark_rate;
    float spark_low;
    float spark_high;
    char spark[0x34];
    float spark_age;
    float glow_rate;
    float glow_low;
    float glow_high;
    char pad94[4];
    char glow[0x38];
    char glow_colour[0x24];
    float glow_age;
} Config;

typedef struct Effect {
    char pad00[8];
    Group *groups;
    char pad0C[0x10];
    int smoke_handle;
    int spark_handle;
    int glow_handle;
    int pad28;
    const Config *config;
} Effect;

typedef struct Burst {
    Vec3 position;
    float low;
    float high;
    Vec3 direction;
    float speed;
    const char *config;
} Burst;

typedef struct GlowBurst {
    Vec3 position;
    float low;
    float high;
    const char *config;
    const char *colour;
} GlowBurst;

extern float floorf(float x);
extern void EmitParticles__FiPC21GCS_SPARK_ConeEmitteriff(int handle, Burst *burst, int count, float age, float step);
extern void EmitParticles__FiPC22GCS_STREAK_ConeEmitteriff(int handle, Burst *burst, int count, float age, float step);
extern void GCS_FIRESMOKE_EmitParticlesInSphere__FiPC27GCS_FIRESMOKE_SphereEmitteriff(int handle, GlowBurst *burst, int count, float age, float step);
extern void GCS_FIRECRACKER_DestroyActor__FPt21GCS_FIRECRACKER_Actor1Z38GCS_FIRECRACKER_SortedDirectedEmitData(Node *node);

void GCS_FIRECRACKER_SortedDirectedActorUpdate__FP12ACTOR_Troupe(Effect *effect)
{
    const Config *config = effect->config;
    int smoke_handle = effect->smoke_handle;
    int spark_handle = effect->spark_handle;
    int glow_handle = effect->glow_handle;
    Group *group = effect->groups;
    Burst smoke;
    Burst spark;
    GlowBurst glow;
    float smoke_rate = config->smoke_rate;
    float smoke_age = config->smoke_age;
    float spark_rate;
    float spark_age;
    float glow_rate;
    float glow_age;
    float inverse;

    smoke.low = config->smoke_low;
    smoke.high = config->smoke_high;
    smoke.config = config->smoke;
    spark_rate = config->spark_rate;
    spark_age = config->spark_age;
    spark.low = config->spark_low;
    spark.high = config->spark_high;
    spark.config = config->spark;
    glow_rate = config->glow_rate;
    glow_age = config->glow_age;
    glow.low = config->glow_low;
    glow.high = config->glow_high;
    glow.config = config->glow;
    glow.colour = config->glow_colour;
    inverse = 1.0f / config->duration;

    for (; group != 0; group = group->next) {
        NodeLists *lists = group->lists;
        int count = group->count;
        Node **link = &lists->head;
        Node *node;
        Node *next;

        for (node = *link; node != 0; node = next) {
            next = node->next;
            node->remaining -= 1.0f / 25.0f;
            if (node->remaining > 0.0f) {
                float left = node->remaining * inverse;
                float scale = 1.0f / left;

                {
                    float phase;
                    float step;
                    float total;
                    float whole;

                    smoke.position = node->position;
                    smoke.direction = node->direction;
                    smoke.speed = node->speed;
                    phase = node->smoke_phase;
                    step = smoke_age * scale;
                    total = phase + smoke_rate * left;
                    whole = floorf(total);
                    if (whole > 0.0f) {
                        EmitParticles__FiPC21GCS_SPARK_ConeEmitteriff(smoke_handle, &smoke, (int)whole, (1.0f - phase) * step, step);
                        node->smoke_phase = total - whole;
                    } else {
                        node->smoke_phase = total;
                    }
                }
                {
                    float phase;
                    float step;
                    float total;
                    float whole;

                    spark.position = node->position;
                    spark.direction = node->direction;
                    spark.speed = node->speed;
                    phase = node->spark_phase;
                    step = spark_age * scale;
                    total = phase + spark_rate * left;
                    whole = floorf(total);
                    if (whole > 0.0f) {
                        EmitParticles__FiPC22GCS_STREAK_ConeEmitteriff(spark_handle, &spark, (int)whole, (1.0f - phase) * step, step);
                        node->spark_phase = total - whole;
                    } else {
                        node->spark_phase = total;
                    }
                }
                {
                    float phase;
                    float step;
                    float total;
                    float whole;

                    glow.position = node->position;
                    phase = node->glow_phase;
                    step = glow_age * scale;
                    total = phase + glow_rate * left;
                    whole = floorf(total);
                    if (whole > 0.0f) {
                        GCS_FIRESMOKE_EmitParticlesInSphere__FiPC27GCS_FIRESMOKE_SphereEmitteriff(glow_handle, &glow, (int)whole, (1.0f - phase) * step, step);
                        node->glow_phase = total - whole;
                    } else {
                        node->glow_phase = total;
                    }
                }
            } else {
                GCS_FIRECRACKER_DestroyActor__FPt21GCS_FIRECRACKER_Actor1Z38GCS_FIRECRACKER_SortedDirectedEmitData(node);
                count--;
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
