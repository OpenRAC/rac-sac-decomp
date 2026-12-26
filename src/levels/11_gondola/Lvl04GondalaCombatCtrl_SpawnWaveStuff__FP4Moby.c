/* Lvl04GondalaCombatCtrl_SpawnWaveStuff__FP4Moby -- 1212 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Launches the carrier of the current wave: builds upright axes along the first stretch of the
 * path, takes the carrier of the gondola, puts the henchbots, elite henchbots and expats of the
 * wave on it and starts it. An enemy the carrier has no room for is destroyed at once.
 *
 * The retail code computes the axes and their origin without using them; it stores the height
 * of the forward axis before it clears it, and clears the fourth components of the left and up
 * axes twice.
 */

typedef unsigned int u32;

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

typedef struct MobyForm {
    int f00;                                /* 0x00 */
    int hasBounds;                          /* 0x04 */
    int f08;                                /* 0x08 */
    int solidMesh;                          /* 0x0C */
    int blocksPlayer;                       /* 0x10 */
    int blocksCamera;                       /* 0x14 */
    struct MobyModel *model;                /* 0x18 */
    char pad_1C[4];
    u32 animLibrary;                        /* 0x20 */
    char pad_24[0x10];
} MobyForm;

struct Moby;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                        /* 0x04 */
    char pad_08[8];
    int numMobies;                          /* 0x10 */
    char pad_14[0xC];
    struct Moby *mobies;                    /* 0x20 */
    char pad_24[0xC];
    u32 id;                                 /* 0x30 */
    char pad_34[0x14];
    unsigned char numForms;                 /* 0x48 */
    char pad_49[2];
    unsigned char category;                 /* 0x4B */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    MobyType *type;                         /* 0x40 */
    unsigned char form;                     /* 0x44 */
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    unsigned char b47;                      /* 0x47 */
    struct AnimPose *pose;                  /* 0x48 */
    void *object;                           /* 0x4C */
    char pad_50[4];
    void *params;                           /* 0x54 */
    void *state;                            /* 0x58 */
    u32 door;                               /* 0x5C */
    char pad_60[4];
    u32 flags;                              /* 0x64 */
    char pad_68[4];
    u32 color;                              /* 0x6C */
    float timer;                            /* 0x70 */
    unsigned short drawFlags;               /* 0x74 */
    unsigned char drawDistance;             /* 0x76 */
    unsigned char updateDistance;           /* 0x77 */
    unsigned int classFlags;                /* 0x78: the top byte is the draw group */
} Moby;

extern float sqrtf(float x);

static __inline__ void Copy3(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Sub3(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Cross3(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ float LengthSq3(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

typedef struct Trigger Trigger;

typedef struct Curve {
    int numPoints;                          /* 0x00 */
    VEC4 *points;                           /* 0x04 */
} Curve;

typedef struct HellaCarrierRef {
    char pad_00[0x18];
    Moby *carrier;                          /* 0x18 */
} HellaCarrierRef;

typedef struct CombatCtrlState {
    Moby *carrier;                          /* 0x00 */
    Moby *gondola;                          /* 0x04 */
    u32 wave;                               /* 0x08 */
    unsigned char unk_0C;                   /* 0x0C */
} CombatCtrlState;

typedef struct CombatCtrlParams {
    Curve *path;                            /* 0x00 */
    char pad_04[0xC];
    Trigger *trigger;                       /* 0x10 */
    Moby *target;                           /* 0x14 */
    unsigned char numWaves;                 /* 0x18 */
    unsigned char delays[4];                /* 0x19 */
    unsigned char henchbots[4];             /* 0x1D */
    unsigned char eliteHenchbots[4];        /* 0x21 */
    unsigned char expats[4];                /* 0x25 */
} CombatCtrlParams;

extern const VEC4 G_UpVector;
extern void HellaCarrier_GetNextEnemyOffset__FP4MobyP4VEC3Pf(Moby *carrier, VEC3 *offset, float *angle);
extern Moby *HenchbotGondola_SpawnCarrier__FP4MobyP4VEC3fT0T0P7Triggerb(Moby *carrier, VEC3 *offset, float angle, Moby *controller, Moby *target, Trigger *trigger, int elite);
extern Moby *ExpatGondola_SpawnCarrier__FP4MobyP4VEC3fT0T0P7Triggerb(Moby *carrier, VEC3 *offset, float angle, Moby *controller, Moby *target, Trigger *trigger, int elite);
extern int HellaCarrier_AddEnemy__FP4MobyT0(Moby *carrier, Moby *enemy);
extern void HellaCarrier_Start__FP4Moby(Moby *carrier);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);

static __inline__ void Clear(float *value)
{
    *value = 0.0f;
}

static __inline__ void Normalize(VEC3 *v)
{
    float lengthSq = LengthSq3(v);

    if (!(lengthSq < 9.5367432e-07f)) {
        float scale = 1.0f / sqrtf(lengthSq);
        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static __inline__ void LookAlong(MATRIX4 *m, const VEC3 *up)
{
    Cross3((VEC3 *)&m->left, up, (VEC3 *)&m->forward);
    m->left.w = 0.0f;
    Normalize((VEC3 *)&m->left);
    Cross3((VEC3 *)&m->up, (VEC3 *)&m->forward, (VEC3 *)&m->left);
    m->up.w = 0.0f;
}

void Lvl04GondalaCombatCtrl_SpawnWaveStuff__FP4Moby(Moby *self)
{
    CombatCtrlParams *params = self->params;
    CombatCtrlState *state = self->state;
    MATRIX4 matrix;
    VEC4 offset;
    u32 i;

    Sub3((VEC3 *)&matrix.forward, (VEC3 *)&params->path->points[1], (VEC3 *)&params->path->points[0]);
    matrix.forward.y = 0.0f;
    Normalize((VEC3 *)&matrix.forward);
    LookAlong(&matrix, (const VEC3 *)&G_UpVector);
    Copy3((VEC3 *)&matrix.pos, (VEC3 *)&params->path->points[0]);
    matrix.left.w = 0.0f;
    matrix.up.w = 0.0f;
    matrix.forward.w = 0.0f;
    matrix.pos.w = 1.0f;

    state->carrier = ((HellaCarrierRef *)state->gondola->params)->carrier;
    if (state->carrier != 0) {
        u32 wave = state->wave;
        u32 j = 0;

        if (params->henchbots[wave] != 0) {
            do {
                Moby *enemy;
                float angle;

                Clear(&angle);
                HellaCarrier_GetNextEnemyOffset__FP4MobyP4VEC3Pf(state->carrier, (VEC3 *)&offset, &angle);
                enemy = HenchbotGondola_SpawnCarrier__FP4MobyP4VEC3fT0T0P7Triggerb(state->carrier, (VEC3 *)&offset, angle, self, params->target,
                    params->trigger, 0);
                if (enemy != 0 && !HellaCarrier_AddEnemy__FP4MobyT0(state->carrier, enemy))
                    MOBY_DestroyMoby__FP4MobybN21(enemy, 1, 1, 1);
                j++;
            } while (j < params->henchbots[wave]);
        }
        for (i = 0; i < params->eliteHenchbots[wave]; i++) {
            Moby *enemy;
            float angle;

            Clear(&angle);
            HellaCarrier_GetNextEnemyOffset__FP4MobyP4VEC3Pf(state->carrier, (VEC3 *)&offset, &angle);
            enemy = HenchbotGondola_SpawnCarrier__FP4MobyP4VEC3fT0T0P7Triggerb(state->carrier, (VEC3 *)&offset, angle, self, params->target,
                params->trigger, 1);
            if (enemy != 0 && !HellaCarrier_AddEnemy__FP4MobyT0(state->carrier, enemy))
                MOBY_DestroyMoby__FP4MobybN21(enemy, 1, 1, 1);
        }
        for (i = 0; i < params->expats[wave]; i++) {
            Moby *enemy;
            float angle;

            Clear(&angle);
            HellaCarrier_GetNextEnemyOffset__FP4MobyP4VEC3Pf(state->carrier, (VEC3 *)&offset, &angle);
            enemy = ExpatGondola_SpawnCarrier__FP4MobyP4VEC3fT0T0P7Triggerb(state->carrier, (VEC3 *)&offset, angle, self, params->target,
                params->trigger, 0);
            if (enemy != 0 && !HellaCarrier_AddEnemy__FP4MobyT0(state->carrier, enemy))
                MOBY_DestroyMoby__FP4MobybN21(enemy, 1, 1, 1);
        }
        HellaCarrier_Start__FP4Moby(state->carrier);
        state->wave++;
    }
}
