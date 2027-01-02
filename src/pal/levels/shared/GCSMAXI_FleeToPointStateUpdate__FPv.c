/* GCSMAXI_FleeToPointStateUpdate__FPv -- 688 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Update of the flee-to-point state: turns the actor smoothly toward its flee
 * point, accelerates it up to its limit, rebuilds its transforms and ends the
 * actor when its time is over or it has left the screen.
 *
 * The look-at helper is called in place on the actor's own forward axis, so its
 * closing copy changes nothing there and leaves no instruction in the retail code.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_10FBB0.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0x34];
    float maxSpeed;
    float acceleration;
    char pad_3C[0x10];
    float stretch;
} Config;

typedef struct {
    char pad_00[8];
    unsigned char done;
    char pad_09;
    unsigned char flags;
    char pad_0B[0xD];
    float speed;
    float time;
    Vec3 aim;
    char pad_2C[0x10];
    Vec3 right;
    Vec3 up;
    Vec3 forward;
    Vec3 position;
    float parent[12];
    float world[12];
    float tip[12];
    char pad_FC[0x128];
    Vec3 targetForward;
    float scale;
    char pad_234[4];
    float health;
    float smoothing;
    char pad_240[0x94];
    Config *config;
    char pad_2D8[0x130];
    float length;
} Actor;

extern Vec3 D_L24_003A30A8[];
extern Vec3 D_L24_0025B870;
extern char D_L24_003A4890[];
extern float LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(void *model, int i);

extern float sqrtf(float x);
extern float fabsf(float x);
extern void MU_DampedSpringSlerp3D__FP4VEC3PfPC4VEC3ff(Vec3 *current, float *state, Vec3 *target, float step, float damping);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(Vec3 *right, Vec3 *up, Vec3 *forward, Vec3 *reference, Vec3 *alternate);
extern void MatrixMul__FP8MATRIX43PC8MATRIX43T1(float *out, float *a, float *b);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP8MATRIX43fff(int flag, float *basis, float x, float y, float z);
extern void MatrixMul__FP8MATRIX4321MatrixOpTranslateEnumPC8MATRIX43fff(float *out, void *unused, const float *in, float x, float y, float z);

static __inline__ void Sub3(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void NormalizeTo(Vec3 *d, const Vec3 *v)
{
    float length;
    float scale;

    length = v->x * v->x + v->y * v->y + v->z * v->z;
    if (length < 9.5367431640625e-07f) {
        return;
    }
    length = sqrtf(length);
    scale = 1.0f / length;
    d->x = scale * v->x;
    d->y = scale * v->y;
    d->z = scale * v->z;
}

static __inline__ void AddScaled(Vec3 *d, const Vec3 *a, const Vec3 *b, float s)
{
    d->x = a->x + b->x * s;
    d->y = a->y + b->y * s;
    d->z = a->z + b->z * s;
}

static __inline__ float Min(float a, float b)
{
    return (a + b - fabsf(b - a)) * 0.5f;
}

static __inline__ void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

/* Completes the axes of the actor from its forward and up vectors. */
static __inline__ void SetAxes(Actor *actor, Vec3 *forward, Vec3 *up)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(&actor->right, &actor->up, forward, up, &actor->right);
    Copy(&actor->forward, forward);
}

static __inline__ void Translate(float *out, const float *in, const Vec3 *offset)
{
    MatrixMul__FP8MATRIX4321MatrixOpTranslateEnumPC8MATRIX43fff(out, 0, in, offset->x, offset->y, offset->z);
}

static __inline__ void ScaleAll(float *basis, float scale)
{
    MatrixMulAssign__F17MatrixOpScaleEnumP8MATRIX43fff(0, basis, scale, scale, scale);
}

void GCSMAXI_FleeToPointStateUpdate__FPv(Actor *actor)
{
    Vec3 *axes;
    Config *config;
    Vec3 direction;
    float scale;

    axes = D_L24_003A30A8;
    config = actor->config;
    Sub3(&direction, &actor->aim, &actor->position);
    NormalizeTo(&actor->targetForward, &direction);
    MU_DampedSpringSlerp3D__FP4VEC3PfPC4VEC3ff(&actor->forward, &actor->smoothing, &actor->targetForward, 5.0f * (1.0f / 25.0f), 0.8464816808700562f);
    SetAxes(actor, &actor->forward, &axes[1]);
    actor->speed = Min(actor->speed + config->acceleration, config->maxSpeed);
    AddScaled(&actor->position, &actor->position, &actor->forward, actor->speed);
    actor->length = actor->speed * config->stretch * 0.5f;
    MatrixMul__FP8MATRIX43PC8MATRIX43T1(actor->world, actor->parent, &actor->right.x);
    ScaleAll(actor->world, actor->scale);
    scale = LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(D_L24_003A4890, 0);
    Translate(actor->tip, actor->world, &D_L24_0025B870);
    ScaleAll(actor->tip, scale);
    actor->time -= 1.0f;
    if (!(actor->flags & 2) || actor->time < 0.0f) {
        actor->health = 0.0f;
        actor->done = 1;
    }
}
