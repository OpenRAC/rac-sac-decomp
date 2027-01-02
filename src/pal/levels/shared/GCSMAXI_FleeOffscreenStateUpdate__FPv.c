/* GCSMAXI_FleeOffscreenStateUpdate__FPv -- 756 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Update of the flee-offscreen state: turns the actor smoothly toward a point
 * that runs ahead along its flee direction, accelerates it up to its limit,
 * rebuilds its transforms and ends the actor when its time is over or it has
 * left the screen.
 *
 * The look-at helper is called in place on the actor's own forward axis, so its
 * closing copy changes nothing there and leaves no instruction in the retail code.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_10F728.c.
 */

typedef struct { float x; float y; float z; } Vec3;
typedef struct { Vec3 row0; Vec3 row1; Vec3 row2; Vec3 position; } Frame;
typedef struct { char pad_00[0x14]; float limit; float gain; char pad_1C[0xC]; float acceleration; char pad_2C[4]; float ratio; } Config;
typedef struct {
    char pad_00[8];
    unsigned char state;
    char pad_09;
    unsigned char events;
    char pad_0B;
    Vec3 direction;
    float speed;
    float spin;
    float timer;
    char pad_24[0x18];
    Frame frame;
    Vec3 local[4];
    Vec3 world[4];
    Vec3 model[4];
    char pad_FC[0x128];
    Vec3 heading;
    float scale;
    char pad_234[4];
    float health;
    float turn;
    char pad_240[0x94];
    Config *config;
    char pad_2D8[0x130];
    float output;
} Obj;
extern Vec3 D_L24_0025B870;
extern char D_L24_003A4890[];
extern float LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(void *model, int i);
extern void MatrixMul__FP8MATRIX4321MatrixOpTranslateEnumPC8MATRIX43fff(float *out, int flag, float *m, float x, float y, float z);

extern char D_L24_003A30A8[];
extern float sqrtf(float x);
extern float fabsf(float x);
extern void VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(float *out, float *m, float *v);
extern void MU_DampedSpringSlerp3D__FP4VEC3PfPC4VEC3ff(Vec3 *current, float *state, Vec3 *target, float step, float scale);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(Vec3 *right, Vec3 *up, Vec3 *forward, Vec3 *reference, Vec3 *fallback);
extern void MatrixMul__FP8MATRIX43PC8MATRIX43T1(float *out, float *parent, float *local);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP8MATRIX43fff(int flag, float *v, float m0, float m1, float m2);

static __inline__ void Sub3(Vec3 *r, Vec3 *a, Vec3 *b)
{
    r->x = a->x - b->x;
    r->y = a->y - b->y;
    r->z = a->z - b->z;
}

static __inline__ float Dot(Vec3 *a, Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Scale3(Vec3 *r, float k, Vec3 *a)
{
    r->x = k * a->x;
    r->y = k * a->y;
    r->z = k * a->z;
}

static __inline__ void Steer4(Obj *o, Vec3 *heading, char *basis)
{
    Vec3 v;
    Vec3 t;
    Vec3 d;
    float square;
    float inverse;

    o->speed += o->config->acceleration;
    Scale3(&v, o->speed, &o->direction);
    VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&t.x, (float *)basis, &v.x);
    Sub3(&d, &t, &o->world[3]);
    square = Dot(&d, &d);
    if (!(square < 9.5367431640625e-07f)) {
        inverse = 1.0f / sqrtf(square);
        Scale3(heading, inverse, &d);
    }
}

static __inline__ void Copy(Vec3 *r, const Vec3 *a)
{
    r->x = a->x;
    r->y = a->y;
    r->z = a->z;
}

static __inline__ float Min(float a, float b)
{
    return (a + b - fabsf(b - a)) * 0.5f;
}

static __inline__ void AddScaled(Vec3 *r, const Vec3 *a, const Vec3 *b, float k)
{
    r->x = a->x + b->x * k;
    r->y = a->y + b->y * k;
    r->z = a->z + b->z * k;
}

/* Completes a frame from its forward and up vectors. */
static __inline__ void SetAxes(Frame *frame, Vec3 *forward, Vec3 *up)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(&frame->row0, &frame->row1, forward, up, &frame->row0);
    Copy(&frame->row2, forward);
}

void GCSMAXI_FleeOffscreenStateUpdate__FPv(Obj *o)
{
    float size;
    Config *c = o->config;
    char *basis = D_L24_003A30A8;

    Steer4(o, &o->heading, basis);
    MU_DampedSpringSlerp3D__FP4VEC3PfPC4VEC3ff(&o->frame.row2, &o->turn, &o->heading, 5.0f * (1.0f / 25.0f), 0.8464816808700562f);
    SetAxes(&o->frame, &o->frame.row2, (Vec3 *)(basis + 0xC));
    o->spin = Min(o->spin + c->gain, c->limit);
    AddScaled(&o->frame.position, &o->frame.position, &o->frame.row2, o->spin);
    o->output = o->spin * c->ratio * 0.5f;
    MatrixMul__FP8MATRIX43PC8MATRIX43T1(&o->world[0].x, &o->local[0].x, &o->frame.row0.x);
    MatrixMulAssign__F17MatrixOpScaleEnumP8MATRIX43fff(0, &o->world[0].x, o->scale, o->scale, o->scale);
    size = LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(D_L24_003A4890, 0);
    MatrixMul__FP8MATRIX4321MatrixOpTranslateEnumPC8MATRIX43fff(&o->model[0].x, 0, &o->world[0].x, D_L24_0025B870.x, D_L24_0025B870.y, D_L24_0025B870.z);
    MatrixMulAssign__F17MatrixOpScaleEnumP8MATRIX43fff(0, &o->model[0].x, size, size, size);
    o->timer -= 1.0f;
    if (!(o->events & 2) || o->timer < 0.0f) {
        o->health = 0.0f;
        o->state = 1;
    }
}
