/* GCSENEMY_JetUpdateAndDrawActorArrayInternal__FP12ACTOR_TroupeiPC16JET_EffectConfigiii -- 276 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates and draws the jet flame of every actor of a troupe. The three offsets
 * locate the jet, its frame and its throttle inside an actor.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct FLARE_Cluster {
    char pad_00[0x48];
} FLARE_Cluster;

typedef struct JET_Effect {
    FLARE_Cluster flares;           /* 0x00 */
    VEC3 position;                  /* 0x48 */
} JET_Effect;

typedef struct FLARE_ClusterConfig {
    float baseSize;                 /* 0x00 */
} FLARE_ClusterConfig;

typedef struct JET_EffectConfig {
    int unk_00;                     /* 0x00 */
    unsigned int color;             /* 0x04 */
    float baseSize;                 /* 0x08 */
    float throttleSize;             /* 0x0C */
    FLARE_ClusterConfig flares;     /* 0x10 */
} JET_EffectConfig;

typedef struct ACTOR_Type {
    int unk_00;                     /* 0x00 */
    int size;                       /* 0x04 */
} ACTOR_Type;

/* A run of actors stored one after the other. */
typedef struct ACTOR_Block {
    struct ACTOR_Block *next;       /* 0x00 */
    char pad_04[8];
    char *actors;                   /* 0x0C */
    int count;                      /* 0x10 */
} ACTOR_Block;

typedef struct ACTOR_Troupe {
    char pad_00[8];
    ACTOR_Block *blocks;            /* 0x08 */
    char pad_0C[8];
    const ACTOR_Type *type;         /* 0x14 */
} ACTOR_Troupe;

struct DRAW_VertexUVColorPosF;

extern void JET_EffectUpdate__FP10JET_EffectPC16JET_EffectConfigf(JET_Effect *effect, const JET_EffectConfig *config, float throttle);
extern void FLARE_Draw__FP22DRAW_VertexUVColorPosFPC13FLARE_ClusterPC19FLARE_ClusterConfigifPC4VEC3N35Ui(
    struct DRAW_VertexUVColorPosF *vertices, const FLARE_Cluster *flares,
    const FLARE_ClusterConfig *config, int count, float size, const VEC3 *right, const VEC3 *up,
    const VEC3 *forward, const VEC3 *position, unsigned int color);

void GCSENEMY_JetUpdateAndDrawActorArrayInternal__FP12ACTOR_TroupeiPC16JET_EffectConfigiii(
    ACTOR_Troupe *troupe, int system, const JET_EffectConfig *config, int effectOffset,
    int frameOffset, int throttleOffset)
{
    int size = troupe->type->size;
    ACTOR_Block *block;

    for (block = troupe->blocks; block != 0; block = block->next) {
        char *throttle = block->actors + throttleOffset;
        char *frame = block->actors + frameOffset;
        char *effect = block->actors + effectOffset;
        char *end = effect + block->count * size;

        while (effect != end) {
            JET_EffectUpdate__FP10JET_EffectPC16JET_EffectConfigf((JET_Effect *)effect, config, *(float *)throttle);
            FLARE_Draw__FP22DRAW_VertexUVColorPosFPC13FLARE_ClusterPC19FLARE_ClusterConfigifPC4VEC3N35Ui(
                0, &((JET_Effect *)effect)->flares, &config->flares, 2,
                config->baseSize + config->throttleSize * *(float *)throttle, &((VEC3 *)frame)[0],
                &((VEC3 *)frame)[1], &((VEC3 *)frame)[2], &((JET_Effect *)effect)->position,
                config->color);
            effect += size;
            frame += size;
            throttle += size;
        }
    }
}
