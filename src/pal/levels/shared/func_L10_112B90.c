/* func_L10_112B90 -- 1484 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates a crowd of background people: moves each one's model to its place, takes the removed ones
 * out of their list and runs the idle, cheer and return animations of the others.
 * The retail code also stores a local copy of the model's matrix that nothing reads. The fourth
 * components of its rows are never set.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 left;                              /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC4 pos;                               /* 0x30 */
} MATRIX4;

static __inline__ void Set3(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Copy3(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

#define POS(m) ((VEC3 *)&(m)->matrix.pos)
#define LEFT(m) ((VEC3 *)&(m)->matrix.left)
#define UP(m) ((VEC3 *)&(m)->matrix.up)
#define FORWARD(m) ((VEC3 *)&(m)->matrix.forward)

typedef struct AnimState {
    char pad_00[0x1C];
} AnimState;

typedef struct CheerEffects {
    int f00;                                /* 0x00 */
    const struct SOUND_ASSET_HANDLE *sound; /* 0x04 */
    const struct Noise *noise;              /* 0x08 */
    const struct Confetti_EmitterConfig *config;    /* 0x0C */
    const unsigned int *colors;             /* 0x10 */
    int numColors;                          /* 0x14 */
    int system;                             /* 0x18 */
} CheerEffects;

typedef struct Noise {
    float loudness;                         /* 0x00 */
    float nearDist;                         /* 0x04 */
    float farDist;                          /* 0x08 */
    float duration;                         /* 0x0C */
    unsigned int flags;                     /* 0x10 */
    unsigned char timed;                    /* 0x14 */
} Noise;

typedef struct Model {
    char pad_00[0x1C];
    int accumulator;                        /* 0x1C */
    int table[2];                           /* 0x20 */
    AnimState states[6];                    /* 0x28: walk, turn, cheer, then the idle ones */
    CheerEffects *effects;                  /* 0xD0 */
} Model;

typedef union PVec3 {
    VEC3 v;
    u128 q;
} PVec3;

typedef struct PMtx {
    PVec3 row[4];                           /* 0x00 */
} PMtx;

typedef struct ApeObj {
    char pad_00[0x10];
    PMtx matrix;                            /* 0x10 */
} ApeObj;

/* One person of the crowd. */
typedef struct Actor {
    MATRIX4 matrix;                         /* 0x00 */
    int f40;                                /* 0x40 */
    unsigned char form;                     /* 0x44 */
    unsigned char mode;                     /* 0x45 */
    unsigned char group;                    /* 0x46 */
    unsigned char variant;                  /* 0x47 */
    float speed;                            /* 0x48 */
    float time;                             /* 0x4C */
    int delay;                              /* 0x50 */
    int anim;                               /* 0x54 */
    int numIdle;                            /* 0x58 */
    struct Actor *next;                     /* 0x5C */
    char context[8];                        /* 0x60 */
    void *compositor;                       /* 0x68 */
    char pad_6C[0x60];
    ApeObj *model;                          /* 0xCC */
} Actor;

typedef struct ActorList {
    Actor *first;                           /* 0x00 */
    Actor *free;                            /* 0x04 */
} ActorList;

typedef struct ActorBlock {
    struct ActorBlock *next;                /* 0x00 */
    char pad_04[8];
    ActorList *list;                        /* 0x0C */
    int count;                              /* 0x10 */
} ActorBlock;

typedef struct Troupe {
    char pad_00[8];
    ActorBlock *blocks;                     /* 0x08 */
    char pad_0C[0x10];
    Model *models;                          /* 0x1C */
    int numModels;                          /* 0x20 */
    unsigned int removed;                   /* 0x24: one bit per group */
} Troupe;

typedef struct Confetti_ConeEmitter {
    VEC3 pos;                               /* 0x00 */
    float f0C;                              /* 0x0C */
    float f10;                              /* 0x10 */
    VEC3 direction;                         /* 0x14 */
    float cosAngle;                         /* 0x20 */
    const struct Confetti_EmitterConfig *config;    /* 0x24 */
    const unsigned int *colors;             /* 0x28 */
    int numColors;                          /* 0x2C */
} Confetti_ConeEmitter;

typedef struct IntRange {
    int min;                                /* 0x00 */
    int max;                                /* 0x04 */
} IntRange;

typedef struct CrowdConfig {
    char pad_00[0x28];
    const IntRange *idleDelay;              /* 0x28 */
} CrowdConfig;

extern const CrowdConfig D_L10_003B6730[];
extern const VEC3 G_UpVector;
extern int rand(void);
extern void func_L10_112B20(Actor *self);
extern void Dirty__6ApeObj(ApeObj *self);
extern void LWANIM_AccumulatorUpdateBegin__FP18LWANIM_Accumulator(void *accumulator);
extern void LWANIM_TableUpdate__FP12LWANIM_Table(void *table);
extern float LWANIM_GetTime__FP14LWANIM_Context(void *context);
extern float LWANIM_GetDuration__FP12LWANIM_State(AnimState *state);

extern int LWANIM_BlendActive__FP17ApeAnimCompositorP12LWANIM_TableP14LWANIM_ContextP12LWANIM_Statefff(
    void *compositor, void *table, void *context, AnimState *state, float time, float speed,
    float blendTime);

extern void EmitParticles__FiPC20Confetti_ConeEmitteriff(int system,
                                                          const Confetti_ConeEmitter *emitter,
                                                          int count, float a, float b);

extern struct AudioEvent *AudioEvent_Create__FffffPC4VEC3Uib(float loudness, float nearDist,
                                                              float farDist, float duration,
                                                              const VEC3 *pos, unsigned int flags,
                                                              int timed);

extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
    const struct SOUND_ASSET_HANDLE *sound, const VEC3 *pos, float volume, float pitch, int flag,
    float a, float b, float c);

static __inline__ void SetRow(VEC3 *out, const VEC3 *v)
{
    Set3(out, v->x, v->y, v->z);
}

static __inline__ void CopyRows(PMtx *out, const PMtx *in)
{
    u128 r0 = in->row[0].q;
    u128 r1 = in->row[1].q;
    u128 r2 = in->row[2].q;
    u128 r3 = in->row[3].q;

    out->row[0].q = r0;
    out->row[1].q = r1;
    out->row[2].q = r2;
    out->row[3].q = r3;
}

static __inline__ void SetObjectMatrix(ApeObj *self, const PMtx *matrix)
{
    CopyRows(&self->matrix, matrix);
    Dirty__6ApeObj(self);
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void EmitConfetti(const Model *model,
                                    const struct Confetti_EmitterConfig *config,
                                    const VEC3 *pos)
{
    Confetti_ConeEmitter emitter;

    AddScaled(&emitter.pos, pos, &G_UpVector, 0.5f);
    emitter.f0C = 0.0f;
    emitter.f10 = 0.0f;
    Copy3(&emitter.direction, &G_UpVector);
    emitter.cosAngle = 0.0f;
    emitter.config = config;
    emitter.colors = model->effects->colors;
    emitter.numColors = model->effects->numColors;
    EmitParticles__FiPC20Confetti_ConeEmitteriff(model->effects->system, &emitter, 40, 0.0f, 0.0f);
}

static __inline__ VEC3 *Row(PMtx *matrix, int index)
{
    return &matrix->row[index].v;
}

static __inline__ void MakeMatrix(PMtx *out, const Actor *actor)
{
    PMtx rows;

    SetRow(Row(&rows, 0), LEFT(actor));
    SetRow(Row(&rows, 1), UP(actor));
    SetRow(Row(&rows, 2), FORWARD(actor));
    SetRow(Row(&rows, 3), POS(actor));
    out->row[0].q = rows.row[0].q;
    out->row[1].q = rows.row[1].q;
    out->row[2].q = rows.row[2].q;
    out->row[3].q = rows.row[3].q;
}

static __inline__ const CrowdConfig *GetConfig(void)
{
    return D_L10_003B6730;
}

static __inline__ int RandomInt(int range)
{
    return range != 0 ? rand() % range : 0;
}

static __inline__ int RandomRange(int min, int max)
{
    return min + RandomInt(max - min);
}

static __inline__ int RandomIn(const IntRange *range)
{
    return RandomRange(range->min, range->max);
}

void func_L10_112B90(Troupe *self)
{
    Model *end = self->models + self->numModels;
    Model *model;
    ActorBlock *block;

    for (model = self->models; model != end; model++)
        LWANIM_AccumulatorUpdateBegin__FP18LWANIM_Accumulator(&model->accumulator);
    for (block = self->blocks; block != 0; block = block->next) {
        float step = 1.0f / 25.0f;
        float margin = 0.15f;
        ActorList *list = block->list;
        int count = block->count;
        Actor *previous = 0;
        Actor *actor = list->first;

        while (actor != 0) {
            Actor *next = actor->next;
            Model *model = &self->models[actor->form];
            VEC3 *pos = POS(actor);
            void *context = actor->context;

            PMtx matrix;

            MakeMatrix(&matrix, actor);
            SetObjectMatrix(actor->model, &matrix);
            if ((self->removed & (1 << actor->group)) || actor->mode == 4) {
                func_L10_112B20(actor);
                if (previous != 0)
                    previous->next = next;
                else
                    list->first = next;
                actor->next = list->free;
                count--;
                list->free = actor;
            } else {
                switch (actor->mode) {
                case 0: {
                    int numIdle = actor->numIdle;

                    if (numIdle != 0) {
                        if (actor->delay <= 0) {
                            actor->anim = rand() % numIdle + 3;
                            if (LWANIM_BlendActive__FP17ApeAnimCompositorP12LWANIM_TableP14LWANIM_ContextP12LWANIM_Statefff(
                                    actor->compositor, model->table, context,
                                    &model->states[actor->anim], 0.0f, 1.0f, 0.15f))
                                actor->mode = 3;
                        } else {
                            actor->delay--;
                        }
                    }
                    break;
                }
                case 3:
                    if (LWANIM_GetTime__FP14LWANIM_Context(context) + step >=
                        LWANIM_GetDuration__FP12LWANIM_State(&model->states[actor->anim]) - margin) {
                        if (LWANIM_BlendActive__FP17ApeAnimCompositorP12LWANIM_TableP14LWANIM_ContextP12LWANIM_Statefff(
                                actor->compositor, model->table, context, &model->states[0],
                                actor->time, actor->speed, 0.15f)) {
                            actor->mode = 0;
                            actor->delay = RandomIn(GetConfig()->idleDelay);
                        }
                    }
                    break;
                case 1:
                    if (LWANIM_BlendActive__FP17ApeAnimCompositorP12LWANIM_TableP14LWANIM_ContextP12LWANIM_Statefff(
                            actor->compositor, model->table, context, &model->states[2], 0.0f,
                            1.0f, 0.15f)) {
                        const CheerEffects *effects;
                        const struct Confetti_EmitterConfig *config;

                        actor->mode = 2;
                        effects = model->effects;
                        config = effects->config;
                        if (config != 0) {
                            EmitConfetti(model, config, pos);
                        }
                        if (model->effects->noise != 0) {
                            const Noise *noise = model->effects->noise;

                            AudioEvent_Create__FffffPC4VEC3Uib(noise->loudness, noise->nearDist,
                                                                noise->farDist, noise->duration,
                                                                pos, noise->flags,
                                                                noise->timed);
                        }
                        if (model->effects->sound != 0)
                            SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
                                model->effects->sound, pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
                    }
                    break;
                case 2:
                    if (LWANIM_GetTime__FP14LWANIM_Context(context) + step >=
                        LWANIM_GetDuration__FP12LWANIM_State(&model->states[2]) - margin) {
                        if (LWANIM_BlendActive__FP17ApeAnimCompositorP12LWANIM_TableP14LWANIM_ContextP12LWANIM_Statefff(
                                actor->compositor, model->table, context,
                                &model->states[actor->variant], actor->time, actor->speed, 0.15f))
                            actor->mode = 0;
                    }
                    break;
                }
                previous = actor;
            }
            actor = next;
        }
        block->count = count;
    }
    for (model = self->models; model != end; model++)
        LWANIM_TableUpdate__FP12LWANIM_Table(model->table);
    self->removed = 0;
}
