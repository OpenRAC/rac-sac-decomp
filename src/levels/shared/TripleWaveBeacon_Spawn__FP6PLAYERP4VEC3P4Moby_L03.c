/* TripleWaveBeacon_Spawn__FP6PLAYERP4VEC3P4Moby -- 908 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a triple wave beacon that faces a random direction. When it lands on a moby that moves things,
 * and whose matrix is not scaled, the beacon is attached to that moby.
 *
 * The retail code clears the fourth components of the right and up axes twice. That of the position is set
 * twice here, by the helper that sets a point and by the one that sets the last column; the compiler keeps
 * one of the two stores. The retail code shows it only in the place of that store, in front of the three
 * others.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 right, up, at, pos; } MATRIX4;
typedef struct MATRIX43 { VEC3 row[4]; } MATRIX43;
typedef struct PLAYER PLAYER;
struct Moby;

typedef struct BeaconState {
    PLAYER *owner;                  /* 0x00 */
    char pad_04[0x20];
    struct Moby *carrier;           /* 0x24 */
    MATRIX43 carrierMatrix;         /* 0x28 */
    MATRIX43 localMatrix;           /* 0x58 */
} BeaconState;

typedef struct MobyHandlers {
    char pad_00[0x3C];
    unsigned int flags;             /* 0x3C */
} MobyHandlers;

typedef struct MobyModel {
    char pad_00[0x10];
    MobyHandlers *handlers;         /* 0x10 */
} MobyModel;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyModel *model;               /* 0x40 */
    char pad_44[0x14];
    BeaconState *state;             /* 0x58 */
} Moby;

extern const VEC3 G_UpVector;
extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern float sqrtf(float x);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int a, unsigned int b, const MATRIX4 *matrix, unsigned char flags);
extern void VEC_CopyMat__FP8MATRIX43PC7MATRIX4(MATRIX43 *out, const MATRIX4 *in);
extern void VEC_InvertMat4x3__FP7MATRIX4PC7MATRIX419HintOrthonormalEnum(MATRIX4 *out, const MATRIX4 *in, int hint);
extern void MatrixMul__FP8MATRIX43PC7MATRIX4T1(MATRIX43 *out, const MATRIX4 *a, const MATRIX4 *b);

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC3 *v)
{
    float lengthSquared = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lengthSquared < 1.0f / 1048576.0f)) {
        float scale = 1.0f / sqrtf(lengthSquared);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    Set(out, in->x, in->y, in->z);
}

static __inline__ float RandomAngle(void)
{
    return 2.0f * (rand() * (1.0f / 2147483648.0f)) * 3.14159274f;
}

static __inline__ void SetAngle(VEC3 *out, float angle)
{
    out->x = cosf(angle);
    out->z = sinf(angle);
    out->y = 0.0f;
}

static __inline__ float LengthSquared(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

/* A byte-sized truth value, like the C++ bool. */
typedef struct Bool { unsigned char value; } Bool;

static __inline__ Bool IsUnit(const VEC3 *v)
{
    Bool unit;

    unit.value = __builtin_fabsf(LengthSquared(v) - 1.0f) <= 0.00001f;
    return unit;
}

static __inline__ void LookUp(MATRIX4 *matrix, const VEC3 *up)
{
    Cross((VEC3 *)&matrix->right, up, (VEC3 *)&matrix->at);
    matrix->right.w = 0.0f;
    Normalize((VEC3 *)&matrix->right);
    Cross((VEC3 *)&matrix->up, (VEC3 *)&matrix->at, (VEC3 *)&matrix->right);
    matrix->up.w = 0.0f;
}

/* Sets a position; its fourth component is one. */
static __inline__ void SetPoint(VEC4 *out, const VEC3 *in)
{
    Copy((VEC3 *)out, in);
    out->w = 1.0f;
}

/* Sets the fourth components of the rows of a matrix. */
static __inline__ void SetLastColumn(MATRIX4 *matrix)
{
    matrix->right.w = 0.0f;
    matrix->up.w = 0.0f;
    matrix->at.w = 0.0f;
    matrix->pos.w = 1.0f;
}

Moby *TripleWaveBeacon_Spawn__FP6PLAYERP4VEC3P4Moby(PLAYER *owner, VEC3 *position, Moby *carrier)
{
    MATRIX4 matrix;
    Moby *beacon;

    SetAngle((VEC3 *)&matrix.at, RandomAngle());
    LookUp(&matrix, &G_UpVector);
    SetPoint(&matrix.pos, position);
    SetLastColumn(&matrix);
    beacon = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xD0F68F21, 0xD0F68F21, &matrix, 0);
    if (beacon) {
        BeaconState *state = beacon->state;

        state->owner = owner;
        if (carrier && (carrier->model->handlers->flags & 8) && IsUnit((const VEC3 *)&carrier->matrix.right).value &&
            IsUnit((const VEC3 *)&carrier->matrix.up).value && IsUnit((const VEC3 *)&carrier->matrix.at).value) {
            MATRIX4 inverse;

            state->carrier = carrier;
            VEC_CopyMat__FP8MATRIX43PC7MATRIX4(&state->carrierMatrix, &carrier->matrix);
            VEC_InvertMat4x3__FP7MATRIX4PC7MATRIX419HintOrthonormalEnum(&inverse, &state->carrier->matrix, 0);
            MatrixMul__FP8MATRIX43PC7MATRIX4T1(&state->localMatrix, &beacon->matrix, &inverse);
        } else {
            state->carrier = 0;
        }
    }
    return beacon;
}
