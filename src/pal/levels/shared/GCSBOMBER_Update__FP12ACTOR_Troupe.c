/* GCSBOMBER_Update__FP12ACTOR_Troupe -- 1208 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the state callbacks and motors of every bomber in the troupe, retires
 * the dead ones, and updates and draws the jet flames of those that remain.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    VEC3 row[4];
} MATRIX43;

typedef struct {
    char pad_00[0x30];
    VEC3 previousPosition;              /* 0x30 */
    VEC3 previousDirection;             /* 0x3C */
    VEC3 position;                      /* 0x48 */
    VEC3 direction;                     /* 0x54 */
    char pad_60[0x68 - 0x60];
} JetInstance;                          /* size 0x68 */

typedef struct GCSBOMBER_Actor {
    struct GCSBOMBER_Actor *next;       /* 0x000 */
    int state;                          /* 0x004 */
    char pad_08[0x60 - 0x08];
    MATRIX43 local;                     /* 0x060 */
    MATRIX43 body;                      /* 0x090 */
    MATRIX43 mtx;                       /* 0x0C0 */
    unsigned char flags;                /* 0x0F0 */
    char visible;                       /* 0x0F1 */
    short rewardId;                     /* 0x0F2 */
    char motor[0x228 - 0xF4];           /* 0x0F4 */
    float scale;                        /* 0x228 */
    float timer;                        /* 0x22C */
    float health;                       /* 0x230 */
    float flash;                        /* 0x234 */
    char pad_238[0x240 - 0x238];
    char collider[4];                   /* 0x240 */
    JetInstance jets[5];                /* 0x244 */
    float thrust;                       /* 0x44C */
    float thrustSpeed;                  /* 0x450 */
    float thrustTarget;                 /* 0x454 */
    char recoil[0x47C - 0x458];         /* 0x458 */
    char knock[4];                      /* 0x47C */
} GCSBOMBER_Actor;

typedef struct {
    GCSBOMBER_Actor *head;              /* 0x00 */
    GCSBOMBER_Actor *free;              /* 0x04 */
} ActorList;

typedef struct ActorGroup {
    struct ActorGroup *next;            /* 0x00 */
    char pad_04[0x0C - 0x04];
    ActorList *actors;                  /* 0x0C */
    int count;                          /* 0x10 */
} ActorGroup;

typedef struct {
    char pad_00[0x08];
    ActorGroup *groups;                 /* 0x08 */
} ACTOR_Troupe;

typedef void (*StateCallback)(GCSBOMBER_Actor *actor);

typedef struct {
    char pad_00[0x10];
    StateCallback update;               /* 0x10 */
    StateCallback preAnimate;           /* 0x14 */
    StateCallback postAnimate;          /* 0x18 */
} StateEntry;                           /* size 0x1C */

typedef struct {
    StateEntry *states;                 /* 0x00 */
    int count;                          /* 0x04 */
} StateTable;

typedef struct {
    VEC3 position;                      /* 0x00 */
    float radius;                       /* 0x0C */
    int mask;                           /* 0x10 */
    void *collider;                     /* 0x14 */
} ColliderEntry;                        /* size 0x18 */

typedef struct {
    char pad_00[0x174];
    ColliderEntry *entries;             /* 0x174 */
    int count;                          /* 0x178 */
} GCSWORLD;

typedef struct {
    int field_00;                       /* 0x00 */
    unsigned int color;                 /* 0x04 */
    float flareBase;                    /* 0x08 */
    float flareScale;                   /* 0x0C */
    char flare[4];                      /* 0x10 */
} JetConfig;

extern StateTable D_L24_0025AF28;
extern VEC3 D_L24_0025AEE8[5];
extern const JetConfig *D_L24_00224118[5];
extern GCSWORLD g_gcs_world;

extern float fabsf(float x);
extern void GCSENEMY_MotorUpdate__FP8MATRIX43P14GCSENEMY_Motor(MATRIX43 *out, void *motor);
extern void GCSENEMY_RecoilMotorUpdate__FP8MATRIX43P32GCSENEMY_RecoilMotorInstanceDataf(MATRIX43 *out, void *motor, float dt);
extern void GCSENEMY_KnockMotorUpdate__FP7MATRIX3P31GCSENEMY_KnockMotorInstanceData(MATRIX43 *out, void *motor);
extern void MatrixMul__FP8MATRIX43PC8MATRIX43T1(MATRIX43 *out, const MATRIX43 *a, const MATRIX43 *b);
extern void MatrixMul__FP8MATRIX43PC8MATRIX43PC7MATRIX3(MATRIX43 *out, const MATRIX43 *a, const MATRIX43 *b);
extern void MatrixMul__FP8MATRIX4317MatrixOpScaleEnumPC8MATRIX43fff(MATRIX43 *out, int op, const MATRIX43 *in, float x, float y, float z);
extern void VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(VEC3 *out, const MATRIX43 *m, const VEC3 *v);
extern void GCS_GrantReward__F12GCS_RewardIDiPC4VEC3f(int reward, int amount, const VEC3 *position, float radius);
extern void GCSBOMBER_Explode__FP15GCSBOMBER_Actor(GCSBOMBER_Actor *actor);
extern void GCSBOMBER_DestroyActor__FP15GCSBOMBER_Actor(GCSBOMBER_Actor *actor);
extern void JET_EffectUpdate__FP10JET_EffectPC16JET_EffectConfigf(JetInstance *effect, const JetConfig *config, float thrust);
extern void *FLARE_Draw__FP22DRAW_VertexUVColorPosFPC13FLARE_ClusterPC19FLARE_ClusterConfigifPC4VEC3N35Ui(
    void *vertices, const void *cluster, const void *config, int count, float size, const VEC3 *right, const VEC3 *up,
    const VEC3 *forward, const VEC3 *position, unsigned int color);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void StoreJetHistory(JetInstance *jet)
{
    Copy(&jet->previousPosition, &jet->position);
    Copy(&jet->previousDirection, &jet->direction);
}

static __inline__ void Negate(VEC3 *out, const VEC3 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

/* The smaller of two values, without a branch. */
static __inline__ float Min(float a, float b)
{
    return (a + b - fabsf(b - a)) * 0.5f;
}

/* One frame of a critically damped spring. */
static __inline__ void Spring(float *position, float *speed, float target, float rate, float decay)
{
    float offset = *position - target;
    float v = (*speed + offset * rate) * decay;
    float p = v + offset * decay;

    *position = p + target;
    *speed = v - p * rate;
}

static __inline__ void Transform(MATRIX43 *m, const MATRIX43 *by)
{
    MatrixMul__FP8MATRIX43PC8MATRIX43T1(m, m, by);
}

static __inline__ void Rotate(MATRIX43 *m, const MATRIX43 *by)
{
    MatrixMul__FP8MATRIX43PC8MATRIX43PC7MATRIX3(m, m, by);
}

static __inline__ void MatrixScale(MATRIX43 *out, const MATRIX43 *in, float scale)
{
    MatrixMul__FP8MATRIX4317MatrixOpScaleEnumPC8MATRIX43fff(out, 0, in, scale, scale, scale);
}

static __inline__ void SetColliderEntry(ColliderEntry *entry, const VEC3 *position, float radius, void *collider, int mask)
{
    entry->position = *position;
    entry->radius = radius;
    entry->mask = mask;
    entry->collider = collider;
}

static __inline__ void AddCollider(GCSWORLD *world, const VEC3 *position, float radius, void *collider, int mask)
{
    if (world->count < 256) {
        SetColliderEntry(&world->entries[world->count], position, radius, collider, mask);
        world->count++;
    }
}

static __inline__ void UpdateState(GCSBOMBER_Actor *actor)
{
    const StateEntry *entry = D_L24_0025AF28.states + actor->state;

    if (entry->update != 0) {
        entry->update(actor);
    }
}

static __inline__ void PreAnimateState(GCSBOMBER_Actor *actor)
{
    const StateEntry *entry = D_L24_0025AF28.states + actor->state;

    if (entry->preAnimate != 0) {
        entry->preAnimate(actor);
    }
}

static __inline__ void PostAnimateState(GCSBOMBER_Actor *actor)
{
    const StateEntry *entry = D_L24_0025AF28.states + actor->state;

    if (entry->postAnimate != 0) {
        entry->postAnimate(actor);
    }
}

static __inline__ void MoveJet(JetInstance *jet, const MATRIX43 *mtx, const VEC3 *offset, const VEC3 *forward)
{
    StoreJetHistory(jet);
    VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&jet->position, mtx, offset);
    Negate(&jet->direction, forward);
}

void GCSBOMBER_Update__FP12ACTOR_Troupe(ACTOR_Troupe *self)
{
    ActorGroup *group;
    MATRIX43 tmp;
    int total = 0;

    for (group = self->groups; group != 0; group = group->next) {
        ActorList *list = group->actors;
        int count = group->count;
        GCSBOMBER_Actor *previous = (GCSBOMBER_Actor *)list;
        GCSBOMBER_Actor *actor;
        GCSBOMBER_Actor *next;

        for (actor = list->head; actor != 0; actor = next) {
            float radius;
            unsigned int i;

            next = actor->next;
            actor->timer -= 1.0f;
            UpdateState(actor);
            GCSENEMY_MotorUpdate__FP8MATRIX43P14GCSENEMY_Motor(&actor->body, actor->motor);
            GCSENEMY_RecoilMotorUpdate__FP8MATRIX43P32GCSENEMY_RecoilMotorInstanceDataf(&tmp, actor->recoil, 1.0f);
            Transform(&actor->body, &tmp);
            GCSENEMY_KnockMotorUpdate__FP7MATRIX3P31GCSENEMY_KnockMotorInstanceData(&tmp, actor->knock);
            Rotate(&actor->body, &tmp);
            radius = actor->scale;
            MatrixMul__FP8MATRIX43PC8MATRIX43T1(&tmp, &actor->body, &actor->local);
            MatrixScale(&actor->mtx, &tmp, actor->scale);
            radius *= 7.5f;
            if (actor->health <= 0.0f) {
                if (actor->flags & 1) {
                    goto retire;
                }
                goto kill;
            }
            PreAnimateState(actor);
            AddCollider(&g_gcs_world, &actor->mtx.row[3], radius, actor->collider, 31);
            PostAnimateState(actor);
            Spring(&actor->thrust, &actor->thrustSpeed, actor->thrustTarget, 15.0f * (1.0f / 25.0f), 0.606530666f);
            for (i = 0; i < 5; i++) {
                MoveJet(&actor->jets[i], &actor->mtx, &D_L24_0025AEE8[i], &tmp.row[2]);
            }
            actor->flash = Min(actor->flash + 4.5f * (1.0f / 25.0f), 1.0f);
            previous = actor;
            continue;
        kill:
            GCS_GrantReward__F12GCS_RewardIDiPC4VEC3f(4, actor->rewardId, &actor->mtx.row[3], radius);
            GCSBOMBER_Explode__FP15GCSBOMBER_Actor(actor);
        retire:
            GCSBOMBER_DestroyActor__FP15GCSBOMBER_Actor(actor);
            count--;
            previous->next = next;
            actor->next = list->free;
            list->free = actor;
        }
        group->count = count;
        total += count;
    }

    if (total > 0) {
        ActorGroup *group;
        GCSBOMBER_Actor *actor;

        for (group = self->groups; group != 0; group = group->next) {
            for (actor = group->actors->head; actor != 0; actor = actor->next) {
                float thrust = actor->thrust;
                unsigned int i;

                for (i = 0; i < 5; i++) {
                    JetInstance *jet = &actor->jets[i];
                    const JetConfig *config = D_L24_00224118[i];

                    JET_EffectUpdate__FP10JET_EffectPC16JET_EffectConfigf(jet, config, thrust);
                    FLARE_Draw__FP22DRAW_VertexUVColorPosFPC13FLARE_ClusterPC19FLARE_ClusterConfigifPC4VEC3N35Ui(
                        0, jet, config->flare, 2, config->flareBase + config->flareScale * thrust,
                        &actor->mtx.row[0], &actor->mtx.row[1], &actor->mtx.row[2], &jet->position, config->color);
                }
            }
        }
    }
}
