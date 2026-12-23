/* GCSPICKUP_PickupUpdateOnly__FP9PAR_Group -- 920 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves every pickup of a group along its curve towards the collector and leaves
 * four trail particles behind each one; pickups that arrived are counted and
 * removed from the front of their block.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct TrailConfig {
    char pad_00[0xC];
    float fade;                             /* 0x0C */
} TrailConfig;

typedef struct PickupConfig {
    char pad_00[0x20];
    float step;                             /* 0x20 */
} PickupConfig;

/* One pickup in flight; time runs from one down to zero. */
typedef struct Pickup {
    float time;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    VEC3 start;                             /* 0x10 */
    VEC3 control;                           /* 0x1C */
    float cosine;                           /* 0x28 */
    float sine;                             /* 0x2C */
    float spinCosine;                       /* 0x30 */
    float spinSine;                         /* 0x34 */
} Pickup;

typedef struct TrailParticle {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    const TrailConfig *config;              /* 0x10 */
} TrailParticle;

typedef struct PickupBlock {
    struct PickupBlock *previous;           /* 0x00 */
    struct PickupBlock *next;               /* 0x04 */
    Pickup *data;                           /* 0x08 */
    unsigned short first;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
} PickupBlock;

typedef struct PickupGroup {
    PickupBlock blocks;                     /* 0x00 */
    char pad_10[4];
    const PickupConfig *config;             /* 0x14 */
    int trailSystem;                        /* 0x18 */
    const TrailConfig *trailConfig;         /* 0x1C */
    VEC3 target;                            /* 0x20 */
    int collected;                          /* 0x2C */
} PickupGroup;

extern void *PAR_Emit__FPiii(int *count, int system, int wanted);
extern TrailParticle *PAR_EmitReserve__FPii(int *count, int system);

static __inline__ void Set(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

void GCSPICKUP_PickupUpdateOnly__FP9PAR_Group(PickupGroup *group)
{
    TrailParticle *batch = 0;
    TrailParticle *out = 0;
    TrailParticle *outEnd = 0;
    const TrailConfig *trailConfig = group->trailConfig;
    const VEC3 *target = &group->target;
    float step = group->config->step;
    float fade = trailConfig->fade * 0.25f;
    PickupBlock *block;
    int emitted;

    for (block = group->blocks.next; block != &group->blocks; block = block->next) {
        Pickup *first = block->data + block->first;
        Pickup *end = first + block->count;
        Pickup *pickup = first;

        do {
            float t = pickup->time - step;

            if (t < 0.0f) {
                first++;
                group->collected++;
            } else {
                float t2 = t * t;
                float s2 = 1.0f - t2;
                float a = t2 * t2;
                float b = t2 * s2;
                float c = s2 * s2;
                float cosine = pickup->cosine;
                float sine = pickup->sine;
                float spinSine = pickup->spinSine;
                float spinCosine = pickup->spinCosine;
                float x, y, z;
                float stepX, stepY, stepZ;
                float trailX, trailY, trailZ;
                float life;
                int i;

                pickup->time = t;
                pickup->cosine = spinCosine * cosine - spinSine * sine;
                pickup->sine = spinCosine * sine + spinSine * cosine;
                x = pickup->start.x * a + pickup->control.x * b + target->x * c;
                y = pickup->start.y * a + pickup->control.y * b + target->y * c;
                z = pickup->start.z * a + pickup->control.z * b + target->z * c;
                stepX = (x - pickup->pos.x) * 0.25f;
                stepY = (y - pickup->pos.y) * 0.25f;
                stepZ = (z - pickup->pos.z) * 0.25f;
                trailX = x;
                trailY = y;
                trailZ = z;
                i = 4;
                life = 1.0f;
                do {
                    if (out == outEnd) {
                        int count;
                        int reserved;

                        if (out - batch != 0) {
                            PAR_Emit__FPiii(&count, group->trailSystem, out - batch);
                        }
                        batch = PAR_EmitReserve__FPii(&reserved, group->trailSystem);
                        if (reserved == 0) {
                            first = end;
                            break;
                        }
                        out = batch;
                        outEnd = batch + reserved;
                    }
                    trailX -= stepX;
                    trailY -= stepY;
                    trailZ -= stepZ;
                    Set(&out->pos, trailX, trailY, trailZ);
                    out->life = life;
                    life -= fade;
                    out->config = trailConfig;
                    out++;
                } while (--i != 0);
                Set(&pickup->pos, x, y, z);
            }
            pickup++;
        } while (pickup != end);
        block->count = end - first;
        block->first = first - block->data;
    }
    if (out - batch != 0) {
        PAR_Emit__FPiii(&emitted, group->trailSystem, out - batch);
    }
}
