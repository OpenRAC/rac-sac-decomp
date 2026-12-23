/* FlyingCarEffects_GenericA__FP12ACTOR_Troupe -- 520 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits jet fire from both exhausts of every car of the troupe, at a fixed rate kept
 * in a fractional particle counter.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;   /* 0x00 */
    VEC4 forward; /* 0x10 */
    VEC4 up;      /* 0x20 */
    VEC4 pos;     /* 0x30 */
} MATRIX4;

typedef struct GENPAR_FlyingCarJetsConfig {
    char pad_00[0x24];
    float speed; /* 0x24 */
    char pad_28[0x30];
} GENPAR_FlyingCarJetsConfig;

typedef struct JetEmitter {
    const GENPAR_FlyingCarJetsConfig *config; /* 0x00 */
    const VEC3 *volume;                       /* 0x04 */
    const VEC3 *velocity;                     /* 0x08 */
} JetEmitter;

typedef struct Actor {
    struct Actor *next; /* 0x00 */
    char pad_04[0x40];
    MATRIX4 matrix; /* 0x44 */
} Actor;

typedef struct ActorList {
    Actor *first; /* 0x00 */
} ActorList;

typedef struct ActorGroup {
    struct ActorGroup *next; /* 0x00 */
    char pad_04[8];
    ActorList *actors; /* 0x0C */
} ActorGroup;

typedef struct ACTOR_Troupe {
    char pad_00[8];
    ActorGroup *groups; /* 0x08 */
} ACTOR_Troupe;

typedef struct JetCounter {
    float amount; /* 0x00 */
} JetCounter;

extern int D_L01_0026BA08;
extern GENPAR_FlyingCarJetsConfig D_L01_0026BA10;
extern VEC3 D_L01_0026BA68[2];
extern JetCounter D_L01_0026BA80;
extern JetEmitter g_fce_generica_jetFireEmitter;

extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern float floorf(float x);
extern void GENPAR_FlyingCarJetsEmit__FiPC26GENPAR_FlyingCarJetsConfigPC18GENPAR_PointVolumePC4VEC3iff(
    int texture, const GENPAR_FlyingCarJetsConfig *config, const VEC3 *volume, const VEC3 *velocity, int count,
    float start, float step);

static __inline__ void ScaleVec3(VEC3 *out, const VEC4 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ void EmitJets(int texture, float amount)
{
    float count = floorf(amount + 0.5f);

    if (count > 0.0f) {
        GENPAR_FlyingCarJetsEmit__FiPC26GENPAR_FlyingCarJetsConfigPC18GENPAR_PointVolumePC4VEC3iff(
            texture, g_fce_generica_jetFireEmitter.config, g_fce_generica_jetFireEmitter.volume, g_fce_generica_jetFireEmitter.velocity, (int)count, (1.0f - amount) * 2.0f, 2.0f);
    }
}

void FlyingCarEffects_GenericA__FP12ACTOR_Troupe(ACTOR_Troupe *troupe)
{
    ActorGroup *group;
    Actor *actor;
    Actor *next;
    VEC3 velocity;
    VEC3 pos;
    int i;

    D_L01_0026BA80.amount += 0.5f;
    for (group = troupe->groups; group != 0; group = group->next) {
        for (actor = group->actors->first; actor != 0; actor = next) {
            next = actor->next;
            ScaleVec3(&velocity, &actor->matrix.up, -D_L01_0026BA10.speed);
            g_fce_generica_jetFireEmitter.velocity = &velocity;
            for (i = 0; i < 2; i++) {
                VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&pos, &actor->matrix, &D_L01_0026BA68[i]);
                g_fce_generica_jetFireEmitter.volume = &pos;
                EmitJets(D_L01_0026BA08, D_L01_0026BA80.amount);
            }
        }
    }
    D_L01_0026BA80.amount -= (unsigned int)D_L01_0026BA80.amount;
}
