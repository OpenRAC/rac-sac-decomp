/* GCSLANCER_FleeStateEnter__FPv -- 504 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Chooses a random flee heading within the configured angle range and builds its orientation.
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_10BB20.c.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Quat;

typedef struct {
    char pad00[0x1C];
    float lo, hi, duration;
} Config;

typedef struct {
    char pad00[8];
    Vec3 heading;
    float phase, duration;
    char pad1C[0x1E0];
    Quat orientation;
    char pad20C[0x18];
    Config *config;
    char pad228[0x74];
    float fade;
} Object;

extern int D_L24_003A3078;
extern int rand(void);
extern float floorf(float);
extern float cosf(float);
extern float sqrtf(float);
extern void VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(Vec3 *out, int *m, Vec3 *in);
extern void GCSLANCER_GetFacingMatrix__FP7MATRIX3PC4VEC3(float *m, Vec3 *v);
extern void Quat_ConvertFromMatrix__FP4QUATPC7MATRIX3(Quat *q, float *m);

static __inline__ void Normalize(Vec3 *v)
{
    float inv = 1.0f / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
    v->x = inv * v->x;
    v->y = inv * v->y;
    v->z = inv * v->z;
}

void GCSLANCER_FleeStateEnter__FPv(Object *self)
{
    int *world = &D_L24_003A3078;
    Config *config = self->config;
    Vec3 heading;
    float orientation[9];
    float lo = config->lo;
    float span = config->hi - lo;
    float angle = lo + span * ((float)rand() * 4.656612873077393e-10f);
    float cosine, sine;

    angle -= floorf(angle * 0.15915493667125702f + 0.5f) * 6.2831854820251465f;
    cosine = cosf(angle);
    sine = sqrtf(1.0f - cosine * cosine);
    if (angle < 0.0f)
        sine = -sine;
    heading.x = sine * 40.0f;
    heading.y = cosine * 40.0f;
    heading.z = 0.0f;
    VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(&self->heading, world, &heading);
    Normalize(&self->heading);
    self->phase = 0.0f;
    self->duration = config->duration;
    self->fade = 0.0f;
    GCSLANCER_GetFacingMatrix__FP7MATRIX3PC4VEC3(orientation, &self->heading);
    Quat_ConvertFromMatrix__FP4QUATPC7MATRIX3(&self->orientation, orientation);
}
