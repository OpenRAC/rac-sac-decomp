/* GCSASTEROID_ActorUpdate__FP12ACTOR_Troupe -- 2020 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves and spins every asteroid of the troupe along its course and enters it in the
 * collision grid, or in the list of large colliders. An asteroid without health
 * rewards the player and breaks up into fragments; one past its stretch of the
 * course is removed.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX43 {
    VEC3 row[4];
} MATRIX43;

typedef struct GCS_Curve GCS_Curve;
typedef struct GCS_CurveInterpolator GCS_CurveInterpolator;
typedef struct ApeObj ApeObj;

typedef struct GCS_AsteroidPayload {
    char pad_00[0x0C];
    MATRIX43 matrix;                        /* 0x0C */
    float health;                           /* 0x3C */
    float speed;                            /* 0x40 */
    float spinSpeed;                        /* 0x44 */
    float spinStart;                        /* 0x48 */
    float scale;                            /* 0x4C */
    VEC3 spinAxis;                          /* 0x50 */
    char pad_5C[4];
    int firstPoint;                         /* 0x60 */
    int lastPoint;                          /* 0x64 */
    float startTime;                        /* 0x68 */
    char pad_6C[4];
    int reward;                             /* 0x70 */
} GCS_AsteroidPayload;

typedef struct GCSASTEROID_Actor {
    MATRIX43 matrix;                        /* 0x00 */
    VEC3 origin;                            /* 0x30 */
    const GCS_AsteroidPayload *payload;     /* 0x3C */
    float hitTime;                          /* 0x40 */
    float health;                           /* 0x44 */
    float radius;                           /* 0x48 */
    int unk_4C;
    void *collider;                         /* 0x50 */
    ApeObj *object;                         /* 0x54 */
} GCSASTEROID_Actor;

typedef struct Block {
    struct Block *next;                     /* 0x00 */
    char pad_04[8];
    GCSASTEROID_Actor *actors;              /* 0x0C */
    int count;                              /* 0x10 */
} Block;

typedef struct Frag {
    char pad_00[0x68];
} Frag;

typedef struct Troupe {
    char pad_00[8];
    Block *blocks;                          /* 0x08 */
    char pad_0C[0x10];
    unsigned int form;                      /* 0x1C */
    char pad_20[0x20];
    Frag *fragments;                        /* 0x40 */
    int fragmentCount;                      /* 0x44 */
} Troupe;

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
    char pad_00[0x78];
    MATRIX43 camera;                        /* 0x78 */
    char pad_A8[0x24];
    VEC3 scroll;                            /* 0xCC */
    char pad_D8[0x98];
    GridCell *cells;                        /* 0x170 */
    GridCell large;                         /* 0x174 */
} World;

typedef struct GcsGlobals {
    int unk_00;
    int curve[3];                           /* 0x04 */
    int point;                              /* 0x10 */
} GcsGlobals;

typedef struct GCS_FIRESMOKE_SphereEmitter {
    VEC3 center;                            /* 0x00 */
    float radiusMin;                        /* 0x0C */
    float radiusMax;                        /* 0x10 */
    const void *config;                     /* 0x14 */
    const void *motion;                     /* 0x18 */
} GCS_FIRESMOKE_SphereEmitter;

extern GcsGlobals g_gcs;
extern World g_gcs_world;
extern GCS_FIRESMOKE_SphereEmitter g_kudzuFlameEmitter;
extern int D_L24_00223D1C;

extern float floorf(float x);
extern float cosf(float x);
extern float sqrtf(float x);
extern int rand(void);
extern float GCSUTIL_GetTime__FPC9GCS_CurvePC21GCS_CurveInterpolator(const GCS_Curve *curve,
    const GCS_CurveInterpolator *interpolator);
extern void LeftMulRotateAxisInternal__FP4VEC3N20PC4VEC3N23fffff(VEC3 *outX, VEC3 *outY,
    VEC3 *outZ, const VEC3 *x, const VEC3 *y, const VEC3 *z, float axisX, float axisY,
    float axisZ, float sine, float cosine);
extern void MatrixMul__FP8MATRIX4317MatrixOpScaleEnumPC8MATRIX43fff(MATRIX43 *out, int op,
    const MATRIX43 *in, float x, float y, float z);
extern int GCS_GetAsteroidRewardIndex__Fi(int reward);
extern void GCS_GrantReward__F12GCS_RewardIDiPC4VEC3f(int id, int amount, const VEC3 *pos,
    float radius);
extern void SetVisible__6ApeObjbT1(ApeObj *self, int visible, int recurse);
extern void GCS_FIRESMOKE_EmitParticlesInSphere__FiPC27GCS_FIRESMOKE_SphereEmitteriff(int system,
    const GCS_FIRESMOKE_SphereEmitter *emitter, int count, float time, float timeStep);
extern void GCSSOUND_Play__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_HandlebT3(int source,
    const VEC3 *pos, void *sound, unsigned char loop, unsigned char force);
extern void GCS_FIRECRACKER_Emit__F31GCS_FIRECRACKER_SortedBuiltinIDPC4VEC3(int id,
    const VEC3 *pos);
extern void *GCSFRAG_Emit__FP14GCSFRAG_TroupePC8MATRIX43f36GCS_FIRECRACKER_SortedTrailBuiltinID(
    Frag *troupe, const MATRIX43 *m, float scale, int trail);
extern void GCS_AsteroidDestroy__FP17GCSASTEROID_Actor(GCSASTEROID_Actor *actor);

static __inline__ void VEC_Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void VEC_Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void VEC_AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ float VEC_Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void SinCos(float angle, float *sine, float *cosine)
{
    float c = cosf(angle);
    float s = sqrtf(1.0f - c * c);

    if (angle < 0.0f) {
        s = -s;
    }
    *sine = s;
    *cosine = c;
}

/* A random direction, evenly spread over the unit sphere. */
static __inline__ void RandomDirection(VEC3 *out)
{
    float angle, sine, cosine, ring;

    out->z = rand() * (2.0f * (1.0f / 2147483648.0f)) - 1.0f;
    angle = rand() * (6.2831855f * (1.0f / 2147483648.0f)) - 3.1415927f;
    SinCos(angle, &sine, &cosine);
    ring = sqrtf(1.0f - out->z * out->z);
    out->x = cosine * ring;
    out->y = sine * ring;
}

/* Turns a matrix around an axis and leaves its position alone. */
static __inline__ void RotateAxis(MATRIX43 *out, const MATRIX43 *in, const VEC3 *axis, float angle)
{
    float sine, cosine;

    SinCos(angle, &sine, &cosine);
    LeftMulRotateAxisInternal__FP4VEC3N20PC4VEC3N23fffff(&out->row[0], &out->row[1], &out->row[2],
        &in->row[0], &in->row[1], &in->row[2], axis->x, axis->y, axis->z, sine, cosine);
    VEC_Copy(&out->row[3], &in->row[3]);
}

/* Fills an entry of the collision grid. */
static __inline__ void SetEntry(GridEntry *entry, const VEC3 *pos, float radius, void *collider,
    int mask)
{
    entry->position = *pos;
    entry->radius = radius;
    entry->mask = mask;
    entry->collider = collider;
}

static __inline__ int FitsInGrid(float radius)
{
    return radius < 6.0f;
}

/* Enters a sphere in the cell of the collision grid that holds its centre. */
static __inline__ void AddToGrid(const VEC3 *pos, float radius, void *collider, int mask)
{
    float x = VEC_Dot(pos, &g_gcs_world.camera.row[0]);
    float y = VEC_Dot(pos, &g_gcs_world.camera.row[1]);
    int column = (int)((x - -96.0f) * 0.083333336f);
    int line = (int)((y - -48.0f) * 0.083333336f);
    int outside = (column < 0 || column >= 16) | (line < 0) | (line >= 8);

    if (!outside) {
        GridCell *cell = &g_gcs_world.cells[line * 16 + column];

        if (cell->count < 64) {
            SetEntry(&cell->entries[cell->count], pos, radius, collider, mask);
            cell->count++;
        }
    }
}

/* Enters a sphere in the list of colliders bigger than a cell. */
static __inline__ void AddLarge(const VEC3 *pos, float radius, void *collider, int mask)
{
    if (g_gcs_world.large.count < 256) {
        SetEntry(&g_gcs_world.large.entries[g_gcs_world.large.count], pos, radius, collider, mask);
        g_gcs_world.large.count++;
    }
}

void GCSASTEROID_ActorUpdate__FP12ACTOR_Troupe(Troupe *troupe)
{
    int point = g_gcs.point;
    float time = GCSUTIL_GetTime__FPC9GCS_CurvePC21GCS_CurveInterpolator(
        (const GCS_Curve *)g_gcs.curve, (const GCS_CurveInterpolator *)&g_gcs.point);
    Block *block;

    for (block = troupe->blocks; block != 0; block = block->next) {
        GCSASTEROID_Actor *actor = block->actors;
        GCSASTEROID_Actor *end = actor + block->count;

        do {
            const GCS_AsteroidPayload *payload = actor->payload;

            if (point >= payload->firstPoint && point <= payload->lastPoint) {
                float age = time - payload->startTime;

                if (!(age >= 0.0f && time - actor->hitTime > 50.0f)) {
                    float distance = payload->speed * age;
                    float angle = payload->spinStart;
                    const VEC3 *scroll = &g_gcs_world.scroll;
                    VEC3 *pos = &actor->matrix.row[3];
                    float scale;
                    MATRIX43 matrix;
                    Frag *frag;
                    Frag *last;

                    angle += payload->spinSpeed * age;
                    angle -= floorf(angle * 0.15915494f + 0.5f) * 6.2831855f;
                    scale = payload->scale;
                    VEC_Add(&actor->origin, &actor->origin, scroll);
                    RotateAxis(&matrix, &payload->matrix, &payload->spinAxis, angle);
                    VEC_AddScaled(&matrix.row[3], &actor->origin, &payload->matrix.row[2], distance);
                    MatrixMul__FP8MATRIX4317MatrixOpScaleEnumPC8MATRIX43fff(&actor->matrix, 0,
                        &matrix, scale, scale, scale);
                    if (actor->health <= 0.0f) {
                        if (actor->health == 0.0f) {
                            GCS_GrantReward__F12GCS_RewardIDiPC4VEC3f(0xB,
                                GCS_GetAsteroidRewardIndex__Fi(payload->reward),
                                pos, actor->radius);
                        }
                    } else {
                        float radius = actor->radius;
                        unsigned char small = FitsInGrid(radius);

                        if (small) {
                            AddToGrid(pos, radius, &actor->collider, 0x12);
                        } else {
                            AddLarge(pos, radius, &actor->collider, 0x12);
                        }
                        actor++;
                        continue;
                    }
                    if (actor->object != 0) {
                        SetVisible__6ApeObjbT1(actor->object, 0, 0);
                    }
                    if (troupe->form == 0x89B355F7) {
                        RandomDirection(&g_kudzuFlameEmitter.center);
                        VEC_Add(&g_kudzuFlameEmitter.center, &g_kudzuFlameEmitter.center,
                            &matrix.row[3]);
                        GCS_FIRESMOKE_EmitParticlesInSphere__FiPC27GCS_FIRESMOKE_SphereEmitteriff(
                            D_L24_00223D1C, &g_kudzuFlameEmitter, 30, 0.0f, 1.0f / 30.0f);
                        GCSSOUND_Play__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_HandlebT3(0x16,
                            &matrix.row[3], 0, 0, 0);
                    } else {
                        GCSSOUND_Play__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_HandlebT3(0x15,
                            &matrix.row[3], 0, 0, 0);
                        GCS_FIRECRACKER_Emit__F31GCS_FIRECRACKER_SortedBuiltinIDPC4VEC3(3,
                            &matrix.row[3]);
                    }
                    frag = troupe->fragments;
                    last = frag + troupe->fragmentCount;
                    for (; frag != last; frag++) {
                        GCSFRAG_Emit__FP14GCSFRAG_TroupePC8MATRIX43f36GCS_FIRECRACKER_SortedTrailBuiltinID(
                            frag, &matrix, scale, 3);
                    }
                }
            }
            GCS_AsteroidDestroy__FP17GCSASTEROID_Actor(actor);
            end--;
            if (actor != end) {
                *actor = *end;
            }
        } while (actor != end);
        block->count = end - block->actors;
    }
}
