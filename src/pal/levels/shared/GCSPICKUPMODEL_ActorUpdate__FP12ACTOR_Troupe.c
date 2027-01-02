/* GCSPICKUPMODEL_ActorUpdate__FP12ACTOR_Troupe -- 1016 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves every pickup model along its curve to the middle of the view, then on
 * to its place on the screen, spinning it and its flare, and removes the ones
 * that have arrived.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX3 {
    VEC3 row[3];
} MATRIX3;

typedef struct MATRIX43 {
    VEC3 row[4];
} MATRIX43;

typedef struct FLARE_ClusterConfig {
    char pad_00[0x98];
} FLARE_ClusterConfig;

typedef struct FLARE_Cluster {
    char pad_00[0x30];
} FLARE_Cluster;

typedef struct FlareConfig {
    char pad_00[8];
    FLARE_ClusterConfig cluster;            /* 0x08 */
} FlareConfig;

typedef struct GCSPICKUPMODEL_Config {
    char pad_00[8];
    float scale;                            /* 0x08 */
    int flare;                              /* 0x0C */
} GCSPICKUPMODEL_Config;

typedef struct GCSPICKUPMODEL_Actor {
    float time;                             /* 0x00 */
    float scale;                            /* 0x04 */
    VEC3 start;                             /* 0x08 */
    VEC3 control;                           /* 0x14 */
    MATRIX3 matrix;                         /* 0x20 */
    VEC3 position;                          /* 0x44 */
    MATRIX3 spin;                           /* 0x50 */
    FLARE_Cluster flare;                    /* 0x74 */
} GCSPICKUPMODEL_Actor;

typedef struct ACTOR_Block {
    struct ACTOR_Block *next;               /* 0x00 */
    char pad_04[8];
    GCSPICKUPMODEL_Actor *actors;           /* 0x0C */
    int count;                              /* 0x10 */
} ACTOR_Block;

typedef struct ACTOR_Troupe {
    char pad_00[8];
    ACTOR_Block *blocks;                    /* 0x08 */
    char pad_0C[0x28];
    const GCSPICKUPMODEL_Config *config;    /* 0x34 */
} ACTOR_Troupe;

typedef struct PickupGoal {
    char pad_0000[0x4040];
    int state;                              /* 0x4040 */
    char pad_4044[0xC];
    VEC3 position;                          /* 0x4050 */
} PickupGoal;

extern MATRIX43 D_L24_003A30A8;
extern VEC3 D_L24_0025C7B8;
extern PickupGoal D_L24_0039EE78;
extern FlareConfig g_AttentionGetter_flareConfig[3];

extern void VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(VEC3 *out, const MATRIX43 *m, const VEC3 *v);
extern void VEC_MultiplyMatrix3__FP7MATRIX3PC7MATRIX3T1(MATRIX3 *out, const MATRIX3 *a, const MATRIX3 *b);
extern void FLARE_Update__FP13FLARE_ClusterPC19FLARE_ClusterConfigi(FLARE_Cluster *cluster,
    const FLARE_ClusterConfig *config, int count);
extern void GCS_CommitCompletionBonus__Fv(void);
extern void GCSPICKUPMODEL_Destroy__FP20GCSPICKUPMODEL_Actor(GCSPICKUPMODEL_Actor *actor);

static __inline__ float EaseInOut(float t)
{
    if (t < 0.5f) {
        return 2.0f * t * t;
    }
    return 1.0f - 2.0f * (1.0f - t) * (1.0f - t);
}

static __inline__ void VEC_Blend(VEC3 *out, const VEC3 *from, const VEC3 *to, float t)
{
    float s = 1.0f - t;

    out->x = from->x * s + to->x * t;
    out->y = from->y * s + to->y * t;
    out->z = from->z * s + to->z * t;
}

/* A point of the quadratic curve from a to c with the control point b. */
static __inline__ void VEC_Curve(VEC3 *out, const VEC3 *a, const VEC3 *b, const VEC3 *c, float t)
{
    float s = 1.0f - t;
    float ss = s * s;
    float tt = t * t;

    out->x = a->x * ss + 2.0f * b->x * s * t + c->x * tt;
    out->y = a->y * ss + 2.0f * b->y * s * t + c->y * tt;
    out->z = a->z * ss + 2.0f * b->z * s * t + c->z * tt;
}

void GCSPICKUPMODEL_ActorUpdate__FP12ACTOR_Troupe(ACTOR_Troupe *self)
{
    const GCSPICKUPMODEL_Config *config = self->config;
    ACTOR_Block *block;
    VEC3 middle;

    VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&middle, &D_L24_003A30A8, &D_L24_0025C7B8);
    for (block = self->blocks; block != 0; block = block->next) {
        GCSPICKUPMODEL_Actor *actor = block->actors;
        GCSPICKUPMODEL_Actor *end = actor + block->count;

        do {
            const FlareConfig *flare;
            float time = actor->time + 1.0f;

            if (!(time < 75.0f)) {
                if (time < 150.0f) {
                    VEC_Curve(&actor->position, &actor->start, &actor->control, &middle,
                        EaseInOut((time - 75.0f) * (1.0f / 75.0f)));
                } else {
                    float t;
                    float eased;

                    if (actor->time < 150.0f) {
                        GCS_CommitCompletionBonus__Fv();
                    }
                    if (D_L24_0039EE78.state == 2) {
                        time = 150.0f;
                    }
                    t = (time - 150.0f) * (1.0f / 18.75f);
                    if (t >= 1.0f) {
                        goto arrived;
                    }
                    eased = EaseInOut(t);
                    actor->scale = (1.0f - config->scale) * eased + config->scale;
                    VEC_Blend(&actor->position, &middle, &D_L24_0039EE78.position, eased);
                }
            }
            actor->time = time;
            VEC_MultiplyMatrix3__FP7MATRIX3PC7MATRIX3T1(&actor->matrix, &actor->spin, &actor->matrix);
            flare = &g_AttentionGetter_flareConfig[config->flare];
            FLARE_Update__FP13FLARE_ClusterPC19FLARE_ClusterConfigi(&actor->flare, &flare->cluster, 2);
            actor++;
            continue;

arrived:
            GCSPICKUPMODEL_Destroy__FP20GCSPICKUPMODEL_Actor(actor);
            end--;
            *actor = *end;
        } while (actor != end);
        block->count = end - block->actors;
    }
}
