/* GCSFRAG_Emit__FP14GCSFRAG_TroupePC8MATRIX43f36GCS_FIRECRACKER_SortedTrailBuiltinID -- 1132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits one fragment of an exploding object. It flies off in a random direction around the
 * troupe's own, turned aside when it would fly too straight at the camera or away from it,
 * spins about a random axis and may drag a trail behind it. Returns the fragment, or zero
 * when the troupe is full. The basis that turns the direction gets a copy of the view
 * direction whose stored values are never loaded, and the trail's random scale has its
 * lower limit, zero, added to it.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct MATRIX3 { VEC3 up, left, forward; } MATRIX3;
typedef struct MATRIX43 { VEC3 right, up, forward, pos; } MATRIX43;

typedef struct GCSFRAG_Config {
    float life;                             /* 0x00 */
    char pad_04[4];
    float minSpeed;                         /* 0x08 */
    float maxSpeed;                         /* 0x0C */
    float cone;                             /* 0x10 */
    float minSpin;                          /* 0x14 */
    float maxSpin;                          /* 0x18 */
} GCSFRAG_Config;

typedef struct GCSFRAG_Troupe {
    char pad_00[0x34];
    const GCSFRAG_Config *config;           /* 0x34 */
    char pad_38[4];
    VEC3 trailOffset;                       /* 0x3C */
    char pad_48[4];
    VEC3 center;                            /* 0x4C */
    VEC3 direction;                         /* 0x58 */
} GCSFRAG_Troupe;

typedef struct GCSFRAG_Actor {
    MATRIX43 matrix;                        /* 0x00 */
    MATRIX3 spin;                           /* 0x30 */
    VEC3 velocity;                          /* 0x54 */
    float life;                             /* 0x60 */
    float scale;                            /* 0x64 */
    float hitTime;                          /* 0x68 */
    int trailId;                            /* 0x6C */
    void *trail;                            /* 0x70 */
    float trailScale;                       /* 0x74 */
    VEC3 trailPos;                          /* 0x78 */
} GCSFRAG_Actor;

typedef struct GCSWORLD {
    char pad_000[0x78];
    MATRIX43 camera;                        /* 0x078 */
} GCSWORLD;

extern GCSWORLD g_gcs_world;
extern GCSFRAG_Actor *ACTOR_Emit__FPiP12ACTOR_Troupei(int *emitted, GCSFRAG_Troupe *troupe, int count);
extern int rand(void);
extern float sqrtf(float x);
extern void MU_RotateDirectionVec3__FP4VEC3PC4VEC3ff(VEC3 *out, const VEC3 *axis, float cosine, float turn);
extern void MU_RandSeedDirectionVec3__FP4VEC3ff(VEC3 *out, float a, float b);
extern void VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(VEC3 *out, const MATRIX3 *m, const VEC3 *v);
extern void VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(VEC3 *out, const MATRIX43 *m, const VEC3 *v);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3T2(VEC3 *up, VEC3 *left, const VEC3 *forward, const VEC3 *hint);
extern void VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(MATRIX3 *out, const VEC3 *axis, float angle);
extern void MatrixMul__FP8MATRIX4321MatrixOpTranslateEnumPC8MATRIX43fff(MATRIX43 *out, int op, const MATRIX43 *m, float x, float y, float z);

/* A value between two limits, from a random seed. */
static __inline__ float Between(float seed, float low, float high)
{
    return low + (high - low) * (seed * (1.0f / 2147483648.0f));
}

/* A random direction around an axis; the limits are cosines. */
static __inline__ void RandomAround(VEC3 *out, const VEC3 *axis, float low, float high)
{
    float coneSeed = (float)rand();
    float turnSeed = (float)rand();

    MU_RotateDirectionVec3__FP4VEC3PC4VEC3ff(out, axis, Between(coneSeed, low, high),
                                             turnSeed * (6.2831855f * (1.0f / 2147483648.0f)) - 3.1415927f);
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

/* The way from one matrix's position to another's. */
static __inline__ void GetOffset(VEC3 *out, const MATRIX43 *to, const MATRIX43 *from)
{
    Subtract(out, &to->pos, &from->pos);
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float scale)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ unsigned char Normalize(VEC3 *out, const VEC3 *v)
{
    float length2 = Dot(v, v);
    float scale;

    if (length2 < 9.5367432e-07f) {
        return 0;
    }
    scale = 1.0f / sqrtf(length2);
    Scale(out, v, scale);
    return 1;
}

/* Turns a direction to the given cosine from an axis, in the plane of both. */
static __inline__ void TurnFrom(VEC3 *direction, const VEC3 *axis, float cosine)
{
    MATRIX3 basis;

    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3T2(&basis.up, &basis.left, axis, direction);
    Copy(&basis.forward, axis);
    direction->x = basis.forward.x * cosine + basis.left.x * 0.8660254f;
    direction->y = basis.forward.y * cosine + basis.left.y * 0.8660254f;
    direction->z = basis.forward.z * cosine + basis.left.z * 0.8660254f;
}

static __inline__ int HasTrail(int id)
{
    return id != -1;
}

static __inline__ void RandomDirection(VEC3 *out)
{
    MU_RandSeedDirectionVec3__FP4VEC3ff(out, (float)rand(), (float)rand());
}

GCSFRAG_Actor *GCSFRAG_Emit__FP14GCSFRAG_TroupePC8MATRIX43f36GCS_FIRECRACKER_SortedTrailBuiltinID(GCSFRAG_Troupe *self, const MATRIX43 *matrix, float scale, int trailId)
{
    const GCSFRAG_Config *config = self->config;
    int emitted;
    GCSFRAG_Actor *actor = ACTOR_Emit__FPiP12ACTOR_Troupei(&emitted, self, 1);
    float speedSeed;
    float spinSeed;
    VEC3 local;
    VEC3 direction;
    VEC3 offset;
    VEC3 view;

    if (!emitted) {
        return 0;
    }
    speedSeed = (float)rand();
    spinSeed = (float)rand();
    RandomAround(&local, &self->direction, config->cone, 1.0f);
    VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(&direction, (const MATRIX3 *)matrix, &local);
    GetOffset(&offset, matrix, &g_gcs_world.camera);
    if (Normalize(&view, &offset)) {
        float cosine = Dot(&direction, &view);

        if (cosine < -0.5f) {
            TurnFrom(&direction, &view, -0.5f);
        } else if (cosine > 0.5f) {
            TurnFrom(&direction, &view, 0.5f);
        }
    }
    Scale(&actor->velocity, &direction, Between(speedSeed, config->minSpeed, config->maxSpeed));
    actor->life = config->life;
    {
        VEC3 center;
        VEC3 v;

        Scale(&center, &self->center, scale);
        MatrixMul__FP8MATRIX4321MatrixOpTranslateEnumPC8MATRIX43fff(&actor->matrix, 0, matrix, center.x, center.y, center.z);
        actor->scale = scale;
        actor->hitTime = 1.0e30f;
        actor->trailId = trailId;
        actor->trail = 0;
        if (HasTrail(trailId)) {
            actor->trailScale = scale * ((float)rand() * (0.5f * (1.0f / 2147483648.0f)) + 0.0f);
            Scale(&v, &self->trailOffset, actor->trailScale);
            VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&actor->trailPos, &actor->matrix, &v);
        }
        RandomDirection(&v);
        VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(&actor->spin, &v, Between(spinSeed, config->minSpin, config->maxSpin));
    }
    return actor;
}
