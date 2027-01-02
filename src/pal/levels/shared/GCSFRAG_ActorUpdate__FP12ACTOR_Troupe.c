/* GCSFRAG_ActorUpdate__FP12ACTOR_Troupe -- 824 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Spins and moves every fragment of a troupe, feeds the trails they leave
 * behind, and removes those whose life has run out by moving the last fragment
 * of the block into their place.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    VEC3 row[3];
} MATRIX3;

typedef struct {
    MATRIX3 rotation;       /* 0x00 */
    VEC3 pos;               /* 0x24 */
} MATRIX43;

typedef struct GCS_FIRECRACKER_SortedTrailActor GCS_FIRECRACKER_SortedTrailActor;

typedef struct {
    MATRIX43 matrix;        /* 0x00 */
    MATRIX3 spin;           /* 0x30 */
    VEC3 velocity;          /* 0x54 */
    float life;             /* 0x60 */
    char pad_64[4];
    float startTime;        /* 0x68 */
    int trailId;            /* 0x6C */
    GCS_FIRECRACKER_SortedTrailActor *trail;    /* 0x70 */
    float trailScale;       /* 0x74 */
    VEC3 trailPos;          /* 0x78 */
} GCSFRAG_Actor;

typedef struct ActorBlock {
    struct ActorBlock *next;        /* 0x00 */
    char pad_04[8];
    GCSFRAG_Actor *actors;          /* 0x0C */
    int count;                      /* 0x10 */
} ActorBlock;

typedef struct {
    char pad_00[0x1C];
    float acceleration;     /* 0x1C */
    float drift;            /* 0x20 */
} GCSFRAG_Config;

typedef struct {
    char pad_00[8];
    ActorBlock *blocks;     /* 0x08 */
    char pad_0C[0x28];
    const GCSFRAG_Config *config;   /* 0x34 */
    char pad_38[4];
    VEC3 trailOffset;       /* 0x3C */
} GCSFRAG_Troupe;

typedef struct {
    char curve[0xC];        /* 0x00 */
    char interpolator[4];   /* 0x0C */
} GCS_Clock;

extern GCS_Clock D_L24_0035EE7C;
extern VEC3 D_L24_003A30FC;

extern float GCSUTIL_GetTime__FPC9GCS_CurvePC21GCS_CurveInterpolator(const void *curve, const void *interpolator);
extern void VEC_MultiplyMatrix3__FP7MATRIX3PC7MATRIX3T1(MATRIX3 *out, const MATRIX3 *a, const MATRIX3 *b);
extern void VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(VEC3 *out, const MATRIX43 *m, const VEC3 *v);
extern GCS_FIRECRACKER_SortedTrailActor *GCS_FIRECRACKER_Emit__F36GCS_FIRECRACKER_SortedTrailBuiltinIDPC4VEC3T1PC7MATRIX3P32GCS_FIRECRACKER_SortedTrailActor(
    int id, const VEC3 *from, const VEC3 *to, const MATRIX3 *rotation,
    GCS_FIRECRACKER_SortedTrailActor *trail);
extern void GCSFRAG_Destroy__FP13GCSFRAG_Actor(GCSFRAG_Actor *actor);

static __inline__ void AddScaled(VEC3 *v, const VEC3 *direction, float scale)
{
    v->x += direction->x * scale;
    v->y += direction->y * scale;
    v->z += direction->z * scale;
}

static __inline__ void Scale(VEC3 *out, float scale, const VEC3 *v)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static __inline__ void Add(VEC3 *v, const VEC3 *other)
{
    v->x += other->x;
    v->y += other->y;
    v->z += other->z;
}

static __inline__ int IsTrailValid(int id)
{
    return id != -1;
}

void GCSFRAG_ActorUpdate__FP12ACTOR_Troupe(GCSFRAG_Troupe *troupe)
{
    float time = GCSUTIL_GetTime__FPC9GCS_CurvePC21GCS_CurveInterpolator(
        D_L24_0035EE7C.curve, D_L24_0035EE7C.interpolator);
    float acceleration = troupe->config->acceleration;
    float drift = troupe->config->drift;
    ActorBlock *block;

    for (block = troupe->blocks; block != 0; block = block->next) {
        GCSFRAG_Actor *actor = block->actors;
        GCSFRAG_Actor *end = actor + block->count;

        do {
            if (!(actor->life < 0.0f)) {
                actor->life -= 1.0f;
                if (!(time - actor->startTime > 12.5f)) {
                    VEC3 move;

                    VEC_MultiplyMatrix3__FP7MATRIX3PC7MATRIX3T1(&actor->matrix.rotation, &actor->spin,
                                                                &actor->matrix.rotation);
                    AddScaled(&actor->velocity, &D_L24_003A30FC, acceleration);
                    Scale(&move, drift, &D_L24_003A30FC);
                    Add(&move, &actor->velocity);
                    Add(&actor->matrix.pos, &move);
                    if (IsTrailValid(actor->trailId)) {
                        VEC3 offset;
                        VEC3 trailPos;

                        Scale(&offset, actor->trailScale, &troupe->trailOffset);
                        VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&trailPos, &actor->matrix, &offset);
                        actor->trail = GCS_FIRECRACKER_Emit__F36GCS_FIRECRACKER_SortedTrailBuiltinIDPC4VEC3T1PC7MATRIX3P32GCS_FIRECRACKER_SortedTrailActor(
                            actor->trailId, &actor->trailPos, &trailPos, &actor->matrix.rotation,
                            actor->trail);
                        actor->trailPos = trailPos;
                    }
                    actor++;
                    continue;
                }
            }
            GCSFRAG_Destroy__FP13GCSFRAG_Actor(actor);
            end--;
            *actor = *end;
        } while (actor != end);
        block->count = end - block->actors;
    }
}
