/* GCS_EmitActors__FP29GCS_FlyingAnimatedActorTroupePC30GCS_FlyingAnimatedActorEmitteriff -- 848 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits animated actors in a sphere, each one flying away from the centre with a random size,
 * life and speed and with its animation at a random place.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX3 {
    VEC3 row[3];                            /* 0x00 */
} MATRIX3;

typedef struct LWANIM_Context {
    char pad_00[0x54];
} LWANIM_Context;

typedef struct LWANIM_Table {
    struct LWANIM_State *states;            /* 0x00 */
    int count;                              /* 0x04 */
} LWANIM_Table;

typedef struct GCS_FlyingAnimatedActor {
    MATRIX3 frame;                          /* 0x00 */
    VEC3 position;                          /* 0x24 */
    VEC3 velocity;                          /* 0x30 */
    float age;                              /* 0x3C */
    float ageRate;                          /* 0x40 */
    LWANIM_Context context;                 /* 0x44 */
} GCS_FlyingAnimatedActor;

typedef struct GCS_FlyingAnimatedActorTroupe {
    char pad_00[0x1C];
    const struct LWMODEL_File *model;       /* 0x1C */
    char pad_20[8];
    LWANIM_Table table;                     /* 0x28 */
} GCS_FlyingAnimatedActorTroupe;

typedef struct GCS_FlyingAnimatedActorEmitter {
    VEC3 center;                            /* 0x00 */
    float radius;                           /* 0x0C */
    float scaleMin, scaleMax;               /* 0x10 */
    float lifeMin, lifeMax;                 /* 0x18 */
    float speedMin, speedMax;               /* 0x20 */
} GCS_FlyingAnimatedActorEmitter;

extern int rand(void);
extern GCS_FlyingAnimatedActor *ACTOR_Emit__FPiP12ACTOR_Troupei(int *count, GCS_FlyingAnimatedActorTroupe *troupe, int wanted);
extern void MU_RandSeedDirectionVec3__FP4VEC3ff(VEC3 *out, float random0, float random1);
extern float LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(const struct LWMODEL_File *model, int index);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *up, VEC3 *left, const VEC3 *forward);
extern void LWANIM_ContextCreate__FP14LWANIM_Context(LWANIM_Context *context);
extern float LWANIM_GetDuration__FP12LWANIM_State(struct LWANIM_State *state);
extern void LWANIM_SetActiveShared__FP12LWANIM_TableP14LWANIM_ContextP12LWANIM_Stateff(LWANIM_Table *table, LWANIM_Context *context,
    struct LWANIM_State *state, float time, float speed);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

/* A random number from 0 to 1. */
static __inline__ float Random(void)
{
    return (float)rand() * 4.6566128730773926e-10f;
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * Random();
}

static __inline__ void Scale(VEC3 *out, const VEC3 *in, float scale)
{
    out->x = in->x * scale;
    out->y = in->y * scale;
    out->z = in->z * scale;
}

static __inline__ void Multiply(VEC3 *out, float scale, const VEC3 *in)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

/* out = a + b * scale */
static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void ScaleMatrix(MATRIX3 *m, float scale)
{
    int i;

    for (i = 0; i < 3; i++) {
        Scale(&m->row[i], &m->row[i], scale);
    }
}

/* Builds a frame around a forward axis. */
static __inline__ void MakeLookAt(MATRIX3 *out, const VEC3 *forward)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(&out->row[0], &out->row[1], forward);
    Copy(&out->row[2], forward);
}

static __inline__ void RandomDirection(VEC3 *out)
{
    float random0 = rand();
    float random1 = rand();

    MU_RandSeedDirectionVec3__FP4VEC3ff(out, random0, random1);
}

void GCS_EmitActors__FP29GCS_FlyingAnimatedActorTroupePC30GCS_FlyingAnimatedActorEmitteriff(GCS_FlyingAnimatedActorTroupe *troupe,
    const GCS_FlyingAnimatedActorEmitter *emitter, int wanted, float age, float step)
{
    VEC3 direction;
    int count;

    while (wanted > 0) {
        GCS_FlyingAnimatedActor *actors = ACTOR_Emit__FPiP12ACTOR_Troupei(&count, troupe, wanted);
        GCS_FlyingAnimatedActor *actor;
        GCS_FlyingAnimatedActor *last;

        if (count == 0) {
            break;
        }
        last = actors + count;
        for (actor = actors; actor != last; actor++) {
            float speed = RandomRange(emitter->speedMin, emitter->speedMax);
            float life = RandomRange(emitter->lifeMin, emitter->lifeMax);
            float scale = RandomRange(emitter->scaleMin, emitter->scaleMax);
            float radius = Random() * emitter->radius;
            struct LWANIM_State *state;
            int index;
            float phase, rate, size;

            RandomDirection(&direction);
            size = scale * LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(troupe->model, 0);
            actor->age = 0.0f;
            actor->ageRate = 1.0f / life;
            MakeLookAt(&actor->frame, &direction);
            ScaleMatrix(&actor->frame, size);
            AddScaled(&actor->position, &emitter->center, &direction, radius);
            Multiply(&actor->velocity, speed, &direction);
            LWANIM_ContextCreate__FP14LWANIM_Context(&actor->context);
            state = troupe->table.states;
            index = (rand() >> 17) % 8;
            phase = index * 0.125f;
            rate = rand() * ((1.3f - 0.7f) * (1.0f / 2147483648.0f)) + 0.7f;
            LWANIM_SetActiveShared__FP12LWANIM_TableP14LWANIM_ContextP12LWANIM_Stateff(&troupe->table, &actor->context, state,
                phase * LWANIM_GetDuration__FP12LWANIM_State(state), rate);
        }
        wanted -= count;
    }
}
