/* GCSLANCER_Update__FP12ACTOR_Troupe -- 1908 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates every lancer of the troupe: runs its state callbacks and its motor, places it,
 * enters it in the collision world, moves its shield and its jet, and rewards and takes
 * back the dead ones; then draws the jets and the shields of those that remain.
 * As in the retail code, the third component of the sliding of a shield is worked out and never
 * read. For the draw call the sliding is cleared as a whole before two of its components are
 * written, and it is copied twice on the stack.
 * After the source of GCSBOMBER_Update.
 */

/* The coordinates can also be read as an array. */
typedef struct VEC3 {
    union {
        struct { float x, y, z; };
        float v[3];
    };
} VEC3;
typedef struct QUAT { float x, y, z, w; } QUAT;
typedef struct MATRIX43 { VEC3 row[3]; VEC3 pos; } MATRIX43;

typedef struct GCSENEMY_Motor { char pad_00[0x110]; } GCSENEMY_Motor;
typedef struct GCSWORLD_Collider { const void *callbacks; } GCSWORLD_Collider;

typedef struct JET_Effect {
    char pad_00[0x30];
    VEC3 previousPosition;                  /* 0x30 */
    VEC3 previousDirection;                 /* 0x3C */
    VEC3 position;                          /* 0x48 */
    VEC3 direction;                         /* 0x54 */
} JET_Effect;

typedef struct FLARE_ClusterConfig { char pad_00[4]; } FLARE_ClusterConfig;

typedef struct JET_EffectConfig {
    int unk_00;                             /* 0x00 */
    unsigned int material;                  /* 0x04 */
    float sizeBase;                         /* 0x08 */
    float sizeScale;                        /* 0x0C */
    FLARE_ClusterConfig cluster;            /* 0x10 */
} JET_EffectConfig;

typedef struct GCSSHIELD_Effect {
    char pad_00[0x84];
    float slideX;                           /* 0x84 */
    float slideY;                           /* 0x88 */
} GCSSHIELD_Effect;

typedef struct GCSSHIELD_EffectType { char pad_00[4]; } GCSSHIELD_EffectType;

typedef struct Throttle {
    float value;                            /* 0x00 */
    float speed;                            /* 0x04 */
    float target;                           /* 0x08 */
} Throttle;

typedef struct GCSLANCER_Actor {
    struct GCSLANCER_Actor *next;           /* 0x000 */
    int state;                              /* 0x004 */
    char pad_008[0x30];
    VEC3 formation;                         /* 0x038 */
    char pad_044[4];
    MATRIX43 local;                         /* 0x048 */
    MATRIX43 world;                         /* 0x078 */
    QUAT rotation;                          /* 0x0A8 */
    VEC3 pos;                               /* 0x0B8 */
    unsigned char flags_C4;                 /* 0x0C4 */
    unsigned char flags_C5;                 /* 0x0C5 */
    short reward;                           /* 0x0C6 */
    GCSENEMY_Motor motor;                   /* 0x0C8 */
    VEC3 spawnPos;                          /* 0x1D8 */
    char pad_1E4[0x0C];
    VEC3 home;                              /* 0x1F0 */
    QUAT targetRotation;                    /* 0x1FC */
    float scale;                            /* 0x20C */
    float timer;                            /* 0x210 */
    float health;                           /* 0x214 */
    float shield;                           /* 0x218 */
    float flash;                            /* 0x21C */
    float turnSpeed;                        /* 0x220 */
    const void *config;                     /* 0x224 */
    GCSWORLD_Collider collider;             /* 0x228 */
    JET_Effect jet;                         /* 0x22C */
    char pad_28C[8];
    Throttle throttle;                      /* 0x294 */
    GCSSHIELD_Effect shieldEffect;          /* 0x2A0 */
} GCSLANCER_Actor;

typedef struct ActorList {
    GCSLANCER_Actor *head;                  /* 0x00 */
    GCSLANCER_Actor *free;                  /* 0x04 */
} ActorList;

typedef struct ActorGroup {
    struct ActorGroup *next;                /* 0x00 */
    char pad_04[8];
    ActorList *actors;                      /* 0x0C */
    int count;                              /* 0x10 */
} ActorGroup;

typedef struct ACTOR_Troupe {
    char pad_00[8];
    ActorGroup *groups;                     /* 0x08 */
} ACTOR_Troupe;

typedef void (*StateCallback)(GCSLANCER_Actor *actor);

typedef struct StateEntry {
    char pad_00[0x10];
    StateCallback update;                   /* 0x10 */
    StateCallback postAnimate;              /* 0x14 */
    StateCallback postCollide;              /* 0x18 */
} StateEntry;

typedef struct StateTable {
    const StateEntry *states;               /* 0x00 */
    int count;                              /* 0x04 */
} StateTable;

typedef struct ShieldModel {
    char pad_00[0x194];
    float radius;                           /* 0x194 */
} ShieldModel;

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

typedef struct Grid {
    MATRIX43 camera;                        /* 0x00 */
    char pad_30[0xC8];
    GridCell *cells;                        /* 0xF8 */
} Grid;

typedef struct World {
    char pad_00[0x174];
    GridCell large;                         /* 0x174 */
} World;

extern "C" {
extern StateTable D_L24_0025B778;
extern const VEC3 D_L24_0025B738;
extern const JET_EffectConfig D_L24_0035AA28;
extern const ShieldModel D_L24_0035ABC8;
extern Grid D_L24_003A30A8;
extern World g_gcs_world;
extern const GCSSHIELD_EffectType g_gcslancer_shield_type;

extern void GCSENEMY_MotorUpdate__FP8MATRIX43P14GCSENEMY_Motor(MATRIX43 *out, GCSENEMY_Motor *motor);
extern void Quat_ConvertToMatrix__FP7MATRIX3PC4QUAT(MATRIX43 *m, const QUAT *q);
extern void MatrixMul__FP8MATRIX43PC8MATRIX43T1(MATRIX43 *out, const MATRIX43 *a, const MATRIX43 *b);
extern void MatrixMul__FP8MATRIX4317MatrixOpScaleEnumPC8MATRIX43fff(MATRIX43 *out, int op, const MATRIX43 *in, float x, float y, float z);
extern void VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(VEC3 *out, const MATRIX43 *m, const VEC3 *v);
extern void GCSSHIELD_Update__FP16GCSSHIELD_EffectPC20GCSSHIELD_EffectType(GCSSHIELD_Effect *effect, const GCSSHIELD_EffectType *type);
extern void GCSSHIELD_Draw__FP16GCSSHIELD_EffectPC20GCSSHIELD_EffectTypePC8MATRIX43PC4VEC3(GCSSHIELD_Effect *effect, const GCSSHIELD_EffectType *type, const MATRIX43 *matrix, const VEC3 *slide);
extern void GCS_GrantReward__F12GCS_RewardIDiPC4VEC3f(int id, int amount, const VEC3 *pos, float radius);
extern void GCSLANCER_Explode__FP15GCSLANCER_Actor(GCSLANCER_Actor *actor);
extern void GCSLANCER_DestroyActor__FP15GCSLANCER_Actor(GCSLANCER_Actor *actor);
extern void JET_EffectUpdate__FP10JET_EffectPC16JET_EffectConfigf(JET_Effect *effect, const JET_EffectConfig *config, float thrust);
extern void *FLARE_Draw__FP22DRAW_VertexUVColorPosFPC13FLARE_ClusterPC19FLARE_ClusterConfigifPC4VEC3N35Ui(
    void *vertices, const void *cluster, const void *config, int count, float size, const VEC3 *right, const VEC3 *up,
    const VEC3 *forward, const VEC3 *position, unsigned int color);

void GCSLANCER_Update__FP12ACTOR_Troupe(ACTOR_Troupe *troupe);
}

static inline void VEC_Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void VEC_Negate(VEC3 *out, const VEC3 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

static inline void VEC_Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline float VEC_Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

/* How far a point given by its coordinates reaches along an axis. */
static inline float DotAxis(float x, float y, float z, const VEC3 *axis)
{
    return x * axis->x + y * axis->y + z * axis->z;
}

/* Turns a vector into the frame of a matrix. */
static inline void ToLocal(VEC3 *out, const MATRIX43 *m, const VEC3 *v)
{
    float x = VEC_Dot(v, &m->row[0]);
    float y = VEC_Dot(v, &m->row[1]);
    float z = VEC_Dot(v, &m->row[2]);

    out->x = x;
    out->y = y;
    out->z = z;
}

static inline void Mul(MATRIX43 *out, const MATRIX43 *a, const MATRIX43 *b)
{
    MatrixMul__FP8MATRIX43PC8MATRIX43T1(out, a, b);
}

static inline void MatrixScale(MATRIX43 *out, const MATRIX43 *in, float scale)
{
    MatrixMul__FP8MATRIX4317MatrixOpScaleEnumPC8MATRIX43fff(out, 0, in, scale, scale, scale);
}

/* The smaller of two values, without a branch. */
static inline float Min(float a, float b)
{
    return (a + b - __builtin_fabsf(b - a)) * 0.5f;
}

static inline void ClampMax(float *value, float limit)
{
    *value = Min(*value, limit);
}

static inline int IsOutside(int column, int line)
{
    return (column < 0 || column >= 16) | (line < 0) | (line >= 8);
}

static inline void SetEntry(GridEntry *entry, const VEC3 *pos, float radius, void *collider, int mask)
{
    entry->position = *pos;
    entry->radius = radius;
    entry->mask = mask;
    entry->collider = collider;
}

/* Enters a sphere in the cell of the collision grid that holds its centre. */
static inline void AddToGrid(const VEC3 *pos, float radius, void *collider, int mask)
{
    float x = DotAxis(pos->x, pos->y, pos->z, &D_L24_003A30A8.camera.row[0]);
    float y = DotAxis(pos->x, pos->y, pos->z, &D_L24_003A30A8.camera.row[1]);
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

/* Enters a sphere in the list of colliders bigger than a cell. */
static inline void AddLarge(World *world, const VEC3 *pos, float radius, void *collider, int mask)
{
    if (world->large.count < 256) {
        SetEntry(&world->large.entries[world->large.count], pos, radius, collider, mask);
        world->large.count++;
    }
}

static inline int FitsInGrid(float radius)
{
    return radius < 6.0f;
}

static inline float GetRadius(const ShieldModel *model)
{
    return model->radius;
}

/* One frame of a critically damped spring; decay is still the exponential of minus 0.5,
 * the rate at 30 frames a second. */
static inline void Spring(float *value, float *speed, float target, float rate, float decay)
{
    float offset = *value - target;
    float pull = (*speed + offset * rate) * decay;
    float moved = pull + offset * decay;

    *value = moved + target;
    *speed = pull - moved * rate;
}

static inline void UpdateThrottle(Throttle *throttle, float rate, float decay)
{
    Spring(&throttle->value, &throttle->speed, throttle->target, rate, decay);
}

static inline void UpdateState(GCSLANCER_Actor *actor)
{
    const StateEntry *entry = D_L24_0025B778.states + actor->state;

    if (entry->update != 0)
        entry->update(actor);
}

static inline void PostAnimateState(GCSLANCER_Actor *actor)
{
    const StateEntry *entry = D_L24_0025B778.states + actor->state;

    if (entry->postAnimate != 0)
        entry->postAnimate(actor);
}

static inline void PostCollideState(GCSLANCER_Actor *actor)
{
    const StateEntry *entry = D_L24_0025B778.states + actor->state;

    if (entry->postCollide != 0)
        entry->postCollide(actor);
}

static inline void StoreJetHistory(JET_Effect *jet)
{
    VEC_Copy(&jet->previousPosition, &jet->position);
    VEC_Copy(&jet->previousDirection, &jet->direction);
}

/* Moves the jet along with the actor. */
static inline void MoveJet(JET_Effect *jet, const MATRIX43 *matrix, const VEC3 *offset, const VEC3 *forward)
{
    StoreJetHistory(jet);
    VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&jet->position, matrix, offset);
    VEC_Negate(&jet->direction, forward);
}

/* Makes the shield slide by a distance, whatever its sign. */
static inline void SetSlide(GCSLANCER_Actor *actor, const VEC3 *slide)
{
    actor->shieldEffect.slideX = __builtin_fabsf(slide->x) * 2.0f;
    actor->shieldEffect.slideY = __builtin_fabsf(slide->y) * 2.0f;
}

/* The sliding of the shield as a vector. */
static inline VEC3 GetSlide(const GCSLANCER_Actor *actor)
{
    VEC3 slide = { { { actor->shieldEffect.slideX, actor->shieldEffect.slideY } } };

    return slide;
}

/* Draws the jets of the lancers. */
static inline void DrawJets(ACTOR_Troupe *troupe)
{
    ActorGroup *group;
    GCSLANCER_Actor *actor;

    for (group = troupe->groups; group != 0; group = group->next) {
        for (actor = group->actors->head; actor != 0; actor = actor->next) {
            const JET_EffectConfig *config = &D_L24_0035AA28;

            JET_EffectUpdate__FP10JET_EffectPC16JET_EffectConfigf(&actor->jet, config, actor->throttle.value);
            FLARE_Draw__FP22DRAW_VertexUVColorPosFPC13FLARE_ClusterPC19FLARE_ClusterConfigifPC4VEC3N35Ui(
                0, &actor->jet, &config->cluster, 2,
                config->sizeBase + config->sizeScale * actor->throttle.value,
                &actor->world.row[0], &actor->world.row[1], &actor->world.row[2],
                &actor->jet.position, config->material);
        }
    }
}

/* Draws the shields of the lancers. */
static inline void DrawShields(ACTOR_Troupe *troupe)
{
    ActorGroup *group;
    GCSLANCER_Actor *actor;

    for (group = troupe->groups; group != 0; group = group->next) {
        for (actor = group->actors->head; actor != 0; actor = actor->next) {
            VEC3 slide = GetSlide(actor);

            GCSSHIELD_Draw__FP16GCSSHIELD_EffectPC20GCSSHIELD_EffectTypePC8MATRIX43PC4VEC3(&actor->shieldEffect,
                &g_gcslancer_shield_type, &actor->world, &slide);
        }
    }
}

void GCSLANCER_Update__FP12ACTOR_Troupe(ACTOR_Troupe *troupe)
{
    ActorGroup *group;
    int total = 0;

    for (group = troupe->groups; group != 0; group = group->next) {
        ActorList *list = group->actors;
        int count = group->count;
        GCSLANCER_Actor *previous = (GCSLANCER_Actor *)list;
        GCSLANCER_Actor *actor;
        GCSLANCER_Actor *next;

        for (actor = list->head; actor != 0; actor = next) {
            VEC3 before;
            MATRIX43 unscaled;
            float radius;
            float scale;

            next = actor->next;
            actor->timer -= 1.0f;
            before = actor->world.pos;
            UpdateState(actor);
            GCSENEMY_MotorUpdate__FP8MATRIX43P14GCSENEMY_Motor(&actor->local, &actor->motor);
            scale = actor->scale;
            {
                MATRIX43 body;

                Quat_ConvertToMatrix__FP7MATRIX3PC4QUAT(&body, &actor->rotation);
                body.pos = actor->pos;
                Mul(&unscaled, &actor->local, &body);
            }
            MatrixScale(&actor->world, &unscaled, actor->scale);
            if (actor->shield > 0.0f)
                radius = GetRadius(&D_L24_0035ABC8);
            else
                radius = 3.0f;
            radius *= scale;
            if (actor->health <= 0.0f) {
                if (actor->flags_C4 & 1)
                    goto retire;
                goto kill;
            }
            PostAnimateState(actor);
            {
                unsigned char small = FitsInGrid(radius);

                if (small)
                    AddToGrid(&actor->world.pos, radius, &actor->collider, 0x1F);
                else
                    AddLarge(&g_gcs_world, &actor->world.pos, radius, &actor->collider, 0x1F);
            }
            PostCollideState(actor);
            {
                VEC3 moved;
                VEC3 slide;

                VEC_Sub(&moved, &before, &actor->world.pos);
                ToLocal(&slide, &actor->world, &moved);
                SetSlide(actor, &slide);
            }
            GCSSHIELD_Update__FP16GCSSHIELD_EffectPC20GCSSHIELD_EffectType(&actor->shieldEffect, &g_gcslancer_shield_type);
            UpdateThrottle(&actor->throttle, 15.0f * (1.0f / 25.0f), 0.60653067f);
            MoveJet(&actor->jet, &actor->world, &D_L24_0025B738, &unscaled.row[2]);
            {
                float flash = actor->flash + 6.0f * (1.0f / 25.0f);

                ClampMax(&flash, 1.0f);
                actor->flash = flash;
            }
            previous = actor;
            continue;
        kill:
            GCS_GrantReward__F12GCS_RewardIDiPC4VEC3f(5, actor->reward, &actor->world.pos, radius);
            GCSLANCER_Explode__FP15GCSLANCER_Actor(actor);
        retire:
            GCSLANCER_DestroyActor__FP15GCSLANCER_Actor(actor);
            count--;
            previous->next = next;
            actor->next = list->free;
            list->free = actor;
        }
        group->count = count;
        total += count;
    }

    if (total > 0)
        DrawJets(troupe);
    DrawShields(troupe);
}
