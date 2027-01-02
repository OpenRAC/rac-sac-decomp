/* func_L04_0FC600 -- 564 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits the green sparks a moby owes this frame, each from a random point of a small disc
 * and drifting upwards.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;


typedef struct SparkState {
    char pad_00[8];
    float pending;                  /* 0x08 */
} SparkState;

typedef struct Moby {
    char pad_00[0x58];
    SparkState *state;              /* 0x58 */
} Moby;

extern const VEC3 D_L04_002CD4A8;
extern int D_L04_003D2964;
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const Moby *matrix, const VEC3 *v);
extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern void SparkSprite_EmitFast__FiPC4VEC3T1fffffUifii(
    int index, const VEC3 *position, const VEC3 *velocity, float sizeStart, float sizeEnd,
    float gravity, float duration, float fade, unsigned int color, float stretch, int flipU,
    int flipV);

static __inline__ float Random(void)
{
    return rand() * (1.0f / 2147483648.0f);
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * Random();
}

static __inline__ float RandomUpTo(float limit)
{
    return Random() * limit;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

void func_L04_0FC600(Moby *moby)
{
    SparkState *state = moby->state;

    state->pending += 20.0f;
    if (state->pending > 1.0f) {
        VEC3 center;
        VEC3 direction;

        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&center, moby, &D_L04_002CD4A8);
        direction.y = 0.0f;
        while (state->pending > 1.0f) {
            VEC3 position;
            VEC3 velocity;
            float angle = Random() * 2.0f * 3.14159274f;

            direction.x = cosf(angle);
            direction.z = sinf(angle);
            AddScaled(&position, &center, &direction, RandomUpTo(0.4f));
            velocity = (VEC3) { 0.0f, RandomRange(6.0f * (1.0f / 50.0f), 9.0f * (1.0f / 50.0f)), 0.0f };
            SparkSprite_EmitFast__FiPC4VEC3T1fffffUifii(D_L04_003D2964, &position, &velocity, 0.1f,
                0.05f, 0.0f, 0.3334f * 25.0f, 5.0f, 0xFF00FF00, 1.0f, 0, 0);
            state->pending -= 1.0f;
        }
    }
}
