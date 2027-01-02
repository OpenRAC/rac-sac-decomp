/* GCSPOPPLER_Update__FP12ACTOR_Troupe -- 1388 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates every poppler of the troupe: runs its state and motor, enters it in
 * the collision grid and eases its engine flare, or rewards the player and breaks
 * it up once it has no health left. Its sound follows it. The engine flares are drawn afterwards.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX43 {
    VEC3 row[4];
} MATRIX43;

typedef struct Motor {
    int words[68];
} Motor;

typedef struct JET_Effect {
    char pad_00[0x30];
    VEC3 previousPosition;                  /* 0x30 */
    VEC3 previousDirection;                 /* 0x3C */
    VEC3 position;                          /* 0x48 */
    VEC3 direction;                         /* 0x54 */
} JET_Effect;

typedef struct FLARE_ClusterConfig {
    float baseSize;
} FLARE_ClusterConfig;

typedef struct JET_EffectConfig {
    int unk_00;                             /* 0x00 */
    unsigned int material;                  /* 0x04 */
    float sizeBase;                         /* 0x08 */
    float sizeScale;                        /* 0x0C */
    FLARE_ClusterConfig cluster;            /* 0x10 */
} JET_EffectConfig;

typedef struct GCSSOUND_Handle {
    char pad_00[8];
    unsigned int sound;                     /* 0x08 */
    int source;                             /* 0x0C */
} GCSSOUND_Handle;

typedef struct Actor {
    struct Actor *next;                     /* 0x00 */
    int state;                              /* 0x04 */
    char pad_08[0x74];
    MATRIX43 matrix;                        /* 0x7C */
    MATRIX43 motorMatrix;                   /* 0xAC */
    MATRIX43 world;                         /* 0xDC */
    unsigned char flags;                    /* 0x10C */
    char pad_10D;
    short bolts;                            /* 0x10E */
    Motor motor;                            /* 0x110 */
    char pad_220[0x24];
    float scale;                            /* 0x244 */
    float timer;                            /* 0x248 */
    float health;                           /* 0x24C */
    char pad_250[8];
    int collider;                           /* 0x258 */
    JET_Effect jet;                         /* 0x25C */
    char pad_2BC[8];
    float thrust;                           /* 0x2C4 */
    float thrustSpeed;                      /* 0x2C8 */
    float thrustTarget;                     /* 0x2CC */
    GCSSOUND_Handle sound;                  /* 0x2D0 */
} Actor;

typedef struct ActorList {
    Actor *first;                           /* 0x00 */
    Actor *free;                            /* 0x04 */
} ActorList;

typedef struct Block {
    struct Block *next;                     /* 0x00 */
    char pad_04[8];
    ActorList *list;                        /* 0x0C */
    int count;                              /* 0x10 */
} Block;

typedef struct Troupe {
    char pad_00[8];
    Block *blocks;                          /* 0x08 */
} Troupe;

typedef struct StateInfo {
    int unk_00[4];                          /* 0x00 */
    void (*update)(Actor *self);            /* 0x10 */
    void (*postAnimate)(Actor *self);       /* 0x14 */
    void (*postCollide)(Actor *self);       /* 0x18 */
} StateInfo;

typedef struct StateTable {
    const StateInfo *states;
} StateTable;

typedef struct GridEntry {
    VEC3 position;                          /* 0x00 */
    float radius;                           /* 0x0C */
    int mask;                               /* 0x10 */
    void *collider;                         /* 0x14 */
} GridEntry;

typedef struct GridCell {
    GridEntry *entries;                     /* 0x00 */
    int count;                              /* 0x04 */
} GridCell;

typedef struct World {
    MATRIX43 camera;                        /* 0x00 */
    char pad_30[0xC8];
    GridCell *cells;                        /* 0xF8 */
} World;

typedef struct Frag {
    char pad_00[0x68];
} Frag;

typedef struct FragWorld {
    char pad_00[0x18];
    Frag *troupes;                          /* 0x18 */
    int count;                              /* 0x1C */
} FragWorld;

extern StateTable D_L24_0025C188;
extern const VEC3 D_L24_0025C178;
extern World D_L24_003A30A8;
extern FragWorld D_L24_003A501C;
extern const JET_EffectConfig D_L24_0035C438;

extern void GCSENEMY_MotorUpdate__FP8MATRIX43P14GCSENEMY_Motor(MATRIX43 *matrix, Motor *motor);
extern void MatrixMul__FP8MATRIX43PC8MATRIX43T1(MATRIX43 *out, const MATRIX43 *a,
    const MATRIX43 *b);
extern void MatrixMul__FP8MATRIX4317MatrixOpScaleEnumPC8MATRIX43fff(MATRIX43 *out, int op,
    const MATRIX43 *in, float x, float y, float z);
extern void VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(VEC3 *out, const MATRIX43 *m,
    const VEC3 *v);
extern void GCS_GrantReward__F12GCS_RewardIDiPC4VEC3f(int id, int amount, const VEC3 *pos,
    float radius);
extern void GCS_FIRECRACKER_Emit__F31GCS_FIRECRACKER_SortedBuiltinIDPC4VEC3(int id,
    const VEC3 *pos);
extern void *GCSFRAG_Emit__FP14GCSFRAG_TroupePC8MATRIX43f36GCS_FIRECRACKER_SortedTrailBuiltinID(
    Frag *troupe, const MATRIX43 *m, float scale, int trail);
extern void GCSPOPPLER_DestroyActor__FP16GCSPOPPLER_Actor(Actor *actor);
extern void GCSSOUND_LoopUpdate__FP15GCSSOUND_HandlePC4VEC3f(GCSSOUND_Handle *handle,
    const VEC3 *pos, float volume);
extern void GCSSOUND_Move__FP15GCSSOUND_HandlePC4VEC3(GCSSOUND_Handle *handle, const VEC3 *pos);
extern void GCSSOUND_Play__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_HandlebT3(int source,
    const VEC3 *pos, GCSSOUND_Handle *handle, unsigned char loop, unsigned char force);
extern void JET_EffectUpdate__FP10JET_EffectPC16JET_EffectConfigf(JET_Effect *effect,
    const JET_EffectConfig *config, float thrust);
extern void *FLARE_Draw__FP22DRAW_VertexUVColorPosFPC13FLARE_ClusterPC19FLARE_ClusterConfigifPC4VEC3N35Ui(
    void *vertices, const JET_Effect *cluster, const FLARE_ClusterConfig *config, int count,
    float size, const VEC3 *right, const VEC3 *up, const VEC3 *forward, const VEC3 *pos,
    unsigned int material);

static __inline__ void VEC_Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void VEC_Negate(VEC3 *out, const VEC3 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

static __inline__ float VEC_Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ int IsOutside(int column, int line)
{
    return (column < 0 || column >= 16) | (line < 0) | (line >= 8);
}

static __inline__ void SetEntry(GridEntry *entry, const VEC3 *pos, float radius, void *collider,
    int mask)
{
    entry->position = *pos;
    entry->radius = radius;
    entry->mask = mask;
    entry->collider = collider;
}

/* Enters a sphere in the cell of the collision grid that holds its centre. */
static __inline__ void AddCollider(const VEC3 *pos, float radius, void *collider, int mask)
{
    float x = VEC_Dot(pos, &D_L24_003A30A8.camera.row[0]);
    float y = VEC_Dot(pos, &D_L24_003A30A8.camera.row[1]);
    int column = (int)((x - -96.0f) * 0.083333336f);
    int line = (int)((y - -48.0f) * 0.083333336f);

    if (!IsOutside(column, line)) {
        GridCell *cell = &D_L24_003A30A8.cells[line * 16 + column];

        if (cell->count < 64) {
            SetEntry(&cell->entries[cell->count], pos, radius, collider, mask);
            cell->count++;
        }
    }
}

/* Moves a value towards its target like a critically damped spring; decay is still
 * the exponential of minus 0.5, the step at 30 frames a second. */
static __inline__ void UpdateSpring(float *value, float *speed, float target, float step,
    float decay)
{
    float offset = *value - target;
    float pull = (*speed + offset * step) * decay;
    float moved = pull + offset * decay;

    *value = moved + target;
    *speed = pull - moved * step;
}

static __inline__ const StateInfo *GetState(const Actor *actor)
{
    return &D_L24_0025C188.states[actor->state];
}

static __inline__ void RunCallback(void (*callback)(Actor *self), Actor *actor)
{
    if (callback != 0) {
        callback(actor);
    }
}

/* Moves the jet along with the actor. */
static __inline__ void MoveJet(Actor *actor, const MATRIX43 *matrix, const VEC3 *offset,
    const VEC3 *forward)
{
    VEC_Copy(&actor->jet.previousPosition, &actor->jet.position);
    VEC_Copy(&actor->jet.previousDirection, &actor->jet.direction);
    VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&actor->jet.position, matrix, offset);
    VEC_Negate(&actor->jet.direction, forward);
}

static __inline__ void MatrixScale(MATRIX43 *out, const MATRIX43 *in, float scale)
{
    MatrixMul__FP8MATRIX4317MatrixOpScaleEnumPC8MATRIX43fff(out, 0, in, scale, scale, scale);
}

/* Places an actor in the world; the matrix without its scale is left in the output. */
static __inline__ void PlaceActor(Actor *actor, MATRIX43 *unscaled)
{
    MatrixMul__FP8MATRIX43PC8MATRIX43T1(unscaled, &actor->motorMatrix, &actor->matrix);
    MatrixScale(&actor->world, unscaled, actor->scale);
}

void GCSPOPPLER_Update__FP12ACTOR_Troupe(Troupe *troupe)
{
    Block *block;
    int total = 0;

    for (block = troupe->blocks; block != 0; block = block->next) {
        ActorList *list = block->list;
        int count = block->count;
        Actor *previous = (Actor *)list;
        Actor *actor;
        Actor *next;

        for (actor = list->first; actor != 0; actor = next) {
            MATRIX43 matrix;
            float scale;
            float radius;
            Frag *frag;
            Frag *end;

            next = actor->next;
            actor->timer -= 1.0f;
            RunCallback(GetState(actor)->update, actor);
            GCSENEMY_MotorUpdate__FP8MATRIX43P14GCSENEMY_Motor(&actor->motorMatrix, &actor->motor);
            scale = actor->scale;
            PlaceActor(actor, &matrix);
            radius = scale * 1.5f;

            if (actor->health <= 0.0f) {
                if (actor->flags & 1) {
                    goto retire;
                }
                goto kill;
            }
            RunCallback(GetState(actor)->postAnimate, actor);
            AddCollider(&actor->world.row[3], radius, &actor->collider, 0x1F);
            RunCallback(GetState(actor)->postCollide, actor);
            UpdateSpring(&actor->thrust, &actor->thrustSpeed, actor->thrustTarget, 15.0f * (1.0f / 25.0f),
                0.60653067f);
            MoveJet(actor, &actor->world, &D_L24_0025C178, &matrix.row[2]);
            GCSSOUND_LoopUpdate__FP15GCSSOUND_HandlePC4VEC3f(&actor->sound,
                &actor->world.row[3], actor->thrust);
            GCSSOUND_Move__FP15GCSSOUND_HandlePC4VEC3(&actor->sound, &actor->world.row[3]);
            previous = actor;
            continue;
        kill:
            GCS_GrantReward__F12GCS_RewardIDiPC4VEC3f((actor->flags & 2) ? 10 : 7,
                actor->bolts, &actor->world.row[3], radius);
            GCS_FIRECRACKER_Emit__F31GCS_FIRECRACKER_SortedBuiltinIDPC4VEC3(0,
                &actor->world.row[3]);
            frag = D_L24_003A501C.troupes;
            end = frag + D_L24_003A501C.count;
            for (; frag != end; frag++) {
                GCSFRAG_Emit__FP14GCSFRAG_TroupePC8MATRIX43f36GCS_FIRECRACKER_SortedTrailBuiltinID(
                    frag, &matrix, scale, -1);
            }
            GCSSOUND_Play__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_HandlebT3(13,
                &actor->world.row[3], 0, 0, 0);
        retire:
            GCSPOPPLER_DestroyActor__FP16GCSPOPPLER_Actor(actor);
            count--;
            previous->next = next;
            actor->next = list->free;
            list->free = actor;
        }
        block->count = count;
        total += count;
    }

    if (total > 0) {
        Block *block;
        Actor *actor;

        for (block = troupe->blocks; block != 0; block = block->next) {
            for (actor = block->list->first; actor != 0; actor = actor->next) {
                const JET_EffectConfig *config = &D_L24_0035C438;

                JET_EffectUpdate__FP10JET_EffectPC16JET_EffectConfigf(&actor->jet, config,
                    actor->thrust);
                FLARE_Draw__FP22DRAW_VertexUVColorPosFPC13FLARE_ClusterPC19FLARE_ClusterConfigifPC4VEC3N35Ui(
                    0, &actor->jet, &config->cluster, 2,
                    config->sizeBase + config->sizeScale * actor->thrust,
                    &actor->world.row[0], &actor->world.row[1], &actor->world.row[2],
                    &actor->jet.position, config->material);
            }
        }
    }
}
