/* FountainPenInk_Spawn__FP4MobyPC4VEC3 -- 704 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Spawns the ink drop that the fountain pen shoots at a target: it starts at the
 * pen, is aimed at the point the target asks for (or at its position), gets the
 * launch speed that lets it fall there under gravity, and leaves a row of ink
 * blobs and a cone of blobs at the pen.
 *
 * The step between two blobs is checked against the range 0..1, but nothing
 * reads the result. The compiler removes the check, and the retail code shows
 * it only in the choice of the registers.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct Moby Moby;

typedef struct FountainPenInkState {
    Moby *target;                       /* 0x00 */
} FountainPenInkState;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                           /* 0x30 */
    char pad_3C[0x1C];
    FountainPenInkState *state;         /* 0x58 */
    char pad_5C[0x14];
    float timer;                        /* 0x70 */
};

typedef struct FountainPenTargetVTable {
    int (*isValid)(Moby *moby);         /* 0x00 */
    void (*onHit)(Moby *moby);          /* 0x04 */
    void (*getPos)(Moby *moby, VEC3 *out, const VEC3 *from, float speed);   /* 0x08 */
} FountainPenTargetVTable;

typedef struct InkBlobConfig {
    char pad_00[0x1C];
    float gravity;                      /* 0x1C */
} InkBlobConfig;

typedef struct InkBlobEmitter {
    VEC3 pos;                           /* 0x00 */
    VEC3 velocity;                      /* 0x0C */
    VEC3 side;                          /* 0x18 */
    const InkBlobConfig *config;        /* 0x24 */
} InkBlobEmitter;

extern const InkBlobConfig D_L01_002AC018;
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const void *matrix, unsigned char flags);
extern const FountainPenTargetVTable *FoutainPenTarget_GetVTable__FP4Moby(Moby *moby);
extern void InkBlob_Emit__FPC14InkBlobEmitterif(const InkBlobEmitter *emitter, int wanted, float step);
extern void FoutainPenInk_ConeBlobs__FPC4VEC3(const VEC3 *pos);
extern float sqrtf(float x);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

/* Gives the flat part of a vector a new length and returns the old one. */
static __inline__ float SetFlatLength(VEC3 *v, float newLength)
{
    float scale = v->x * v->x + v->z * v->z;
    float length;

    if (scale < 9.53674316e-07f)
        return 0.0f;
    length = Sqrt(scale);
    scale = newLength / length;
    v->x = scale * v->x;
    v->z = scale * v->z;
    return length;
}

/* The flat vector at a right angle to v. */
static __inline__ VEC3 GetSide(const VEC3 *v)
{
    VEC3 side = { 0.0f };

    side.x = v->z;
    side.z = -v->x;
    return side;
}

static __inline__ const float *MaxOf(const float *a, const float *b)
{
    return *b < *a ? a : b;
}

static __inline__ float Max(float a, float b)
{
    return *MaxOf(&a, &b);
}

void FountainPenInk_Spawn__FP4MobyPC4VEC3(Moby *target, const VEC3 *pos)
{
    Moby *self = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x9EC2C463, 0x9EC2C463, 0, 0);

    if (self != 0) {
        VEC3 targetPos;
        VEC3 velocity;
        VEC3 side;
        const FountainPenTargetVTable *vtable;
        float time;

        Copy(&self->pos, pos);
        self->state->target = target;
        vtable = FoutainPenTarget_GetVTable__FP4Moby(target);
        if (vtable->getPos != 0)
            vtable->getPos(target, &targetPos, pos, 9.0f * (1.0f / 25.0f));
        else
            Copy(&targetPos, &target->pos);
        Subtract(&velocity, &targetPos, pos);
        time = SetFlatLength(&velocity, 1.0f) / (9.0f * (1.0f / 25.0f));
        side = GetSide(&velocity);
        velocity.y = velocity.y / time - D_L01_002AC018.gravity * 0.5f * time;
        velocity.x *= 9.0f * (1.0f / 25.0f);
        velocity.z *= 9.0f * (1.0f / 25.0f);
        {
            InkBlobEmitter emitter;
            float step = 2.0f / 9.0f;
            int valid;

            time -= 2.0f;
            self->timer = Max(0.0f, time);
            Copy(&emitter.pos, pos);
            Copy(&emitter.velocity, &velocity);
            Copy(&emitter.side, &side);
            emitter.config = &D_L01_002AC018;
            valid = step >= 0.0f && step <= 1.0f;
            InkBlob_Emit__FPC14InkBlobEmitterif(&emitter, 10, step);
        }
        FoutainPenInk_ConeBlobs__FPC4VEC3(pos);
    }
}
