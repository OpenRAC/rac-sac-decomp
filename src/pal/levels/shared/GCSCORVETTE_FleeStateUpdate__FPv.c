/* GCSCORVETTE_FleeStateUpdate__FPv -- 748 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves the fleeing corvette for one frame: it follows a point running along
 * its escape path, speeds up to a limit and rebuilds its matrices. When the
 * timer runs out or its flag is gone the actor is marked for removal.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_107888.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 right;
    Vec3 up;
    Vec3 forward;
    Vec3 pos;
} Matrix;

typedef struct {
    char pad00[0x18];
    float max_speed;
    float acceleration;
    char pad20[0x10];
    float path_step;
    char pad34[4];
    float spin_scale;
} Config;

typedef struct {
    char pad00[8];
    unsigned char mode;
    char pad09;
    unsigned char flags;
    char pad0B;
    Vec3 path;
    float distance;
    float speed;
    float timer;
    char pad24[0x18];
    Matrix frame;
    Matrix local;
    Matrix world;
    Matrix translated;
    Matrix scaled;
    char pad12C[0x128];
    Vec3 aim;
    float size;
    char pad264[8];
    int active;
    char pad270[4];
    float turn[3];
    char pad280[0x1B0];
    Config *config;
    char pad434[0x198];
    float spin;
} Corvette;

extern Matrix D_L24_003A30A8;
extern Vec3 D_L24_0025AF88;
typedef struct LWMODEL_File LWMODEL_File;

extern LWMODEL_File D_L24_003A43D0;

extern float sqrtf(float x);
extern float LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(const LWMODEL_File *file, int index);
extern void VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(Vec3 *out, Matrix *m, Vec3 *in);
extern void MU_DampedSpringSlerp3D__FP4VEC3PfPC4VEC3ff(Vec3 *current, float *state, Vec3 *target, float step, float scale);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(Vec3 *right, Vec3 *up, Vec3 *forward, Vec3 *reference, Vec3 *alternate);
extern void MatrixMul__FP8MATRIX43PC8MATRIX43T1(Matrix *out, Matrix *a, Matrix *b);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP8MATRIX43fff(int flag, Matrix *m, float x, float y, float z);
extern void MatrixMul__FP8MATRIX4321MatrixOpTranslateEnumPC8MATRIX43fff(Matrix *out, int op, const Matrix *in, float x, float y, float z);
extern void MatrixMul__FP8MATRIX4317MatrixOpScaleEnumPC8MATRIX43fff(Matrix *out, int op, const Matrix *in, float x, float y, float z);

static __inline__ void Scale(Vec3 *d, const Vec3 *a, float k)
{
    d->x = k * a->x;
    d->y = k * a->y;
    d->z = k * a->z;
}

static __inline__ void Sub(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void Copy(Vec3 *d, const Vec3 *a)
{
    d->x = a->x;
    d->y = a->y;
    d->z = a->z;
}

static __inline__ void AddScaled(Vec3 *d, const Vec3 *a, const Vec3 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

static __inline__ float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Min(float a, float b)
{
    return (a + b - __builtin_fabsf(b - a)) * 0.5f;
}

static __inline__ void Normalize(Vec3 *d, const Vec3 *a)
{
    float square = Dot(a, a);

    if (square < 9.5367431640625e-07f)
        return;
    Scale(d, a, 1.0f / sqrtf(square));
}

/* Completes a frame from its forward and up vectors. */
static __inline__ void SetAxes(Matrix *frame, Vec3 *forward, Vec3 *up)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(&frame->right, &frame->up, forward, up, &frame->right);
    Copy(&frame->forward, forward);
}

void GCSCORVETTE_FleeStateUpdate__FPv(Corvette *f)
{
    Config *config = f->config;
    Matrix *world = &D_L24_003A30A8;
    Vec3 path;
    Vec3 target;
    Vec3 delta;
    float distance;
    float size;

    distance = f->distance + config->path_step;
    f->distance = distance;
    Scale(&path, &f->path, distance);
    VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&target, world, &path);
    Sub(&delta, &target, &f->world.pos);
    Normalize(&f->aim, &delta);
    MU_DampedSpringSlerp3D__FP4VEC3PfPC4VEC3ff(&f->frame.forward, f->turn, &f->aim, 1.0f / 25.0f, 0.967216074f);
    SetAxes(&f->frame, &f->frame.forward, &world->up);
    f->speed = Min(f->speed + config->acceleration, config->max_speed);
    AddScaled(&f->frame.pos, &f->frame.pos, &f->frame.forward, f->speed);
    f->spin = f->speed * config->spin_scale * 0.5f;
    MatrixMul__FP8MATRIX43PC8MATRIX43T1(&f->world, &f->local, &f->frame);
    MatrixMulAssign__F17MatrixOpScaleEnumP8MATRIX43fff(0, &f->world, f->size, f->size, f->size);
    MatrixMul__FP8MATRIX4321MatrixOpTranslateEnumPC8MATRIX43fff(&f->translated, 0, &f->world, D_L24_0025AF88.x, D_L24_0025AF88.y, D_L24_0025AF88.z);
    size = LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(&D_L24_003A43D0, 0);
    MatrixMul__FP8MATRIX4317MatrixOpScaleEnumPC8MATRIX43fff(&f->scaled, 0, &f->translated, size, size, size);
    f->timer -= 1.0f;
    if (!(f->flags & 2) || f->timer < 0.0f) {
        f->active = 0;
        f->mode = 1;
    }
}
