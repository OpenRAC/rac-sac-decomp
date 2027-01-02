/* GCSLETTER_FleeStateUpdate__FPv -- 640 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves a letter of the space shooter that flies away for one frame: turns it towards a point in the
 * direction of its screen position, moves it forward and builds and scales the world transform. When the
 * timer runs out or an event bit is missing it clears the active word and sets bit 0 of the flag byte.
 *
 * SetAxes copies the forward vector into the frame. Here it is the one of the frame itself, so the copy
 * does nothing and the compiler removes it; the retail code shows it only in the choice of the registers.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_1133E8.c.
 */

typedef struct { float x; float y; float z; } Vec3;
typedef struct { Vec3 row0; Vec3 row1; Vec3 row2; Vec3 position; } Frame;
typedef struct { char pad_00[0x18]; float limit; float gain; char pad_20[0x10]; float acceleration; } Config;

typedef struct {
    char pad_00[8];
    Vec3 direction;
    float speed;
    float spin;
    float timer;
    char pad_20[0x4C];
    Frame frame;
    Vec3 local[4];
    Vec3 world[4];
    unsigned char flags;
    unsigned char events;
    char pad_FE[0x12A];
    Vec3 heading;
    float scale;
    char pad_238[4];
    int active;
    float turn;
    Config *config;
} Obj;

extern char D_L24_003A30A8[];
extern float sqrtf(float x);
extern float fabsf(float x);
extern void VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(float *out, float *m, float *v);
extern void MU_DampedSpringSlerp3D__FP4VEC3PfPC4VEC3ff(Vec3 *current, float *state, Vec3 *target, float step, float scale);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(Vec3 *right, Vec3 *up, Vec3 *forward, Vec3 *reference, Vec3 *alternate);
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

void GCSLETTER_FleeStateUpdate__FPv(Obj *o)
{
    Config *c = o->config;
    char *basis = D_L24_003A30A8;

    Steer4(o, &o->heading, basis);
    MU_DampedSpringSlerp3D__FP4VEC3PfPC4VEC3ff(&o->frame.row2, &o->turn, &o->heading, 5.0f * (1.0f / 25.0f), 0.8464816808700562f);
    SetAxes(&o->frame, &o->frame.row2, (Vec3 *)(basis + 0xC));
    o->spin = Min(o->spin + c->gain, c->limit);
    AddScaled(&o->frame.position, &o->frame.position, &o->frame.row2, o->spin);
    MatrixMul__FP8MATRIX43PC8MATRIX43T1(&o->world[0].x, &o->local[0].x, &o->frame.row0.x);
    MatrixMulAssign__F17MatrixOpScaleEnumP8MATRIX43fff(0, &o->world[0].x, o->scale, o->scale, o->scale);
    o->timer -= 1.0f;
    if (!(o->events & 2) || o->timer < 0.0f) {
        o->active = 0;
        o->flags |= 1;
    }
}
