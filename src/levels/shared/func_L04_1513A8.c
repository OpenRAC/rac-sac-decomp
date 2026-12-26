/* func_L04_1513A8 -- 872 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares one piece of an effect that is attached to a matrix: gives it a random gray, a random
 * place around the axis within the configured height and spread, a random kind, and the speeds at
 * which its brightness rises and falls.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y; } VEC2;
typedef struct { float x, y, z, w; } VEC4;
typedef struct { VEC4 row[4]; } MATRIX4;

/* How the pieces of an effect are made. */
typedef struct PieceConfig {
    float heightMin, heightMax;             /* 0x00 */
    char pad_08[0x10];
    float alphaMin, alphaMax;               /* 0x18 */
    int kindMin, kindMax;                   /* 0x20 */
    float framesMin, framesMax;             /* 0x28 */
    float spread;                           /* 0x30 */
} PieceConfig;

typedef struct Piece {
    char pad_00[0x18];
    VEC3 local;                             /* 0x18 */
    char pad_24[0xC];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[4];
    const PieceConfig *config;              /* 0x40 */
    const MATRIX4 *matrix;                  /* 0x44 */
    char pad_48[4];
    int state;                              /* 0x4C */
    int kind;                               /* 0x50 */
    float riseStep;                         /* 0x54 */
    float fallStep;                         /* 0x58 */
    int level;                              /* 0x5C */
    float peak;                             /* 0x60 */
    unsigned char phase;                    /* 0x64 */
    unsigned char alpha;                    /* 0x65 */
    unsigned int color0;                    /* 0x68 */
    unsigned int color1;                    /* 0x6C */
} Piece;

extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern float fabsf(float x);
extern unsigned int MU_LerpColor__FUiUif(unsigned int a, unsigned int b, float t);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);

static __inline__ float Random01(void)
{
    return rand() * 4.656613e-10f;
}

static __inline__ float RandomFloat(float low, float high)
{
    float range = high - low;

    return low + range * Random01();
}

static __inline__ int RandomBelow(int limit)
{
    return limit != 0 ? rand() % limit : 0;
}

/* Random whole number from low up to, but without, high. */
static __inline__ int RandomInt(int low, int high)
{
    return low + RandomBelow(high - low);
}

static __inline__ int IsZero(float value, float epsilon)
{
    return fabsf(value) <= epsilon;
}

static __inline__ void SetHorizontal(VEC3 *out, const VEC2 *direction, float length)
{
    out->x = length * direction->x;
    out->z = length * direction->y;
}

void func_L04_1513A8(Piece *self)
{
    const PieceConfig *config = self->config;
    float height;
    float spread;

    self->color1 = self->color0 = MU_LerpColor__FUiUif(0xAAAAAA, 0x707070, Random01());
    height = RandomFloat(config->heightMin, config->heightMax);
    spread = config->spread;
    if ((unsigned char)IsZero(spread, 1e-5f)) {
        self->local.x = 0.0f;
        self->local.y = height;
        self->local.z = 0.0f;
    } else {
        float tilt = spread * Random01();
        float turn = Random01() * 2.0f * 3.1415927f;
        VEC2 around;
        float side;

        around.x = cosf(turn);
        around.y = sinf(turn);
        self->local.y = cosf(tilt) * height;
        side = sinf(tilt) * height;
        SetHorizontal(&self->local, &around, side);
    }
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&self->pos, self->matrix, &self->local);
    self->phase = RandomBelow(0x100);
    self->alpha = (int)(RandomFloat(config->alphaMin, config->alphaMax) * 256.0f);
    if (self->alpha == 0)
        self->alpha = 1;
    self->kind = RandomInt(config->kindMin, config->kindMax);
    self->state = 0;
    self->peak = RandomInt(0x50, 0x7F);
    self->level = 0;
    self->riseStep = self->peak / RandomInt((int)config->framesMin, (int)config->framesMax);
    self->fallStep = -self->peak / RandomInt((int)config->framesMin, (int)config->framesMax);
}
