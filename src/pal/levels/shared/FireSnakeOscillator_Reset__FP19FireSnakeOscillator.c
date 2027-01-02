/* FireSnakeOscillator_Reset__FP19FireSnakeOscillator -- 660 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Restarts an oscillator with a random period, amplitude and axis: stores the
 * starting point on its circle, the rotation of one frame and the frame count.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct FireSnakeOscillator {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float stepCos;                  /* 0x08 */
    float stepSin;                  /* 0x0C */
    VEC3 axis;                      /* 0x10 */
    int frames;                     /* 0x1C */
} FireSnakeOscillator;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);

static __inline__ float RandomRange(float low, float high)
{
    float span = high - low;

    return (float)rand() * 4.656612873077393e-10f * span + low;
}

static __inline__ void SinCos(float angle, float *s, float *c)
{
    *c = cosf(angle);
    *s = sqrtf(1.0f - *c * *c);
    if (angle < 0.0f)
        *s = -*s;
}

static __inline__ void RandomDirection(VEC3 *out)
{
    float angle;
    float s;
    float c;
    float radius;

    out->z = (float)rand() * 9.313225746154785e-10f - 1.0f;
    angle = (float)rand() * 2.925836239953128e-09f - 3.1415927410125732f;
    SinCos(angle, &s, &c);
    radius = sqrtf(1.0f - out->z * out->z);
    out->x = c * radius;
    out->y = s * radius;
}

void FireSnakeOscillator_Reset__FP19FireSnakeOscillator(FireSnakeOscillator *self)
{
    float rate = RandomRange(0.25f * (1.0f / 25.0f), 1.0f / 25.0f);
    float amplitude = RandomRange(0.1f, 0.5f);
    float s;
    float c;
    float step;
    float stepSin;
    float stepCos;

    RandomDirection(&self->axis);
    step = rate * 6.2831854820251465f;
    SinCos(0.0f, &s, &c);
    SinCos(step, &stepSin, &stepCos);
    self->x = c * amplitude;
    self->y = s * amplitude;
    self->stepCos = stepCos;
    self->stepSin = stepSin;
    self->frames = (int)(1.0f / rate);
}
