/* PlasmaWhipOscillator_Reset__FP20PlasmaWhipOscillator -- 660 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a new oscillation of the whip with a random period, strength and axis.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct PlasmaWhipOscillator {
    float cosine;                   /* 0x00 */
    float sine;                     /* 0x04 */
    float stepCosine;               /* 0x08 */
    float stepSine;                 /* 0x0C */
    VEC3 up;                        /* 0x10 */
    int time;                       /* 0x1C */
} PlasmaWhipOscillator;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);

static __inline__ float RandRange(float min, float max)
{
    float range = max - min;

    return rand() * 4.656613e-10f * range + min;
}

/* The sine of an angle of [-pi, pi] whose cosine is known. */
static __inline__ float SinFromCos(float angle, float c)
{
    float s = sqrtf(1.0f - c * c);

    if (angle < 0.0f) {
        s = -s;
    }
    return s;
}

static __inline__ void SinCos(float angle, float *s, float *c)
{
    *c = cosf(angle);
    *s = SinFromCos(angle, *c);
}

/* A random unit vector. */
static __inline__ void RandomDirection(VEC3 *out)
{
    float angle;
    float c;
    float s;
    float radius;

    out->z = rand() * 9.31322575e-10f - 1.0f;
    angle = rand() * 2.92583624e-09f - 3.14159274f;
    c = cosf(angle);
    s = SinFromCos(angle, c);
    radius = sqrtf(1.0f - out->z * out->z);
    out->x = c * radius;
    out->y = s * radius;
}

void PlasmaWhipOscillator_Reset__FP20PlasmaWhipOscillator(PlasmaWhipOscillator *self)
{
    float speed = RandRange(1.0f / 120.0f, 1.0f / 30.0f);
    float strength = RandRange(0.1f, 0.5f);
    float step;
    float c;
    float s;
    float stepC;
    float stepS;

    RandomDirection(&self->up);
    step = speed * 6.28318548f;
    SinCos(0.0f, &s, &c);
    SinCos(step, &stepS, &stepC);
    self->cosine = c * strength;
    self->sine = s * strength;
    self->stepCosine = stepC;
    self->stepSine = stepS;
    self->time = (int)(1.0f / speed);
}
