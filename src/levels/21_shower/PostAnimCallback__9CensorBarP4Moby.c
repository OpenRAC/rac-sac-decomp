/* PostAnimCallback__9CensorBarP4Moby -- 400 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Places the censor bar of a character after its animation: the bar sits at a bone plus an
 * offset, is moved a little towards the camera and is drawn as two flat cards. As in the retail
 * code, the fourth component of the position is never set before the subtraction that uses it,
 * and the scaled direction is also stored in a temporary that is never read.
 */

/* n divided by the square root of x, in one instruction. */
static __inline__ float EeRsqrt(float n, float x)
{
    float r;

    __asm__ __volatile__("nop\n\tnop\n\trsqrt.s %0,%1,%2" : "=f"(r) : "f"(n), "f"(x));
    return r;
}

/* Dot product of two vectors through the floating-point accumulator. */
static __inline__ float EeDot3(float ax, float ay, float az, float bx, float by, float bz)
{
    float r;

    __asm__("mula.s %1,%4\n\tmadda.s %2,%5\n\tmadd.s %0,%3,%6"
            : "=f"(r) : "f"(ax), "f"(ay), "f"(az), "f"(bx), "f"(by), "f"(bz));
    return r;
}

/* Single VU0 instructions on vector registers that the compiler allocates.
   A vfreg is a 128-bit integer whose uses in these helpers put it in a vector register.
   Loads and stores are plain C. */
typedef struct AVec3 { float x, y, z, w; } __attribute__((aligned(16))) AVec3;

typedef unsigned int vfreg __attribute__((mode(TI)));
typedef struct VfMem { vfreg v; } VfMem;

/* A vector in memory, to and from a register: plain C, the compiler chooses lqc2 and sqc2.
   The value of a store is an EeVu... result; the address is that of an AVec3 or of a matrix row. */
static __inline__ vfreg EeVuLoad(const void *p)
{
    return ((const VfMem *)p)->v;
}

static __inline__ void EeVuStore(void *p, vfreg v)
{
    ((VfMem *)p)->v = v;
}

static __inline__ vfreg EeVuSub(vfreg a, vfreg b)
{
    vfreg r;

    __asm__("vsub.xyzw %0,%1,%2" : "=j"(r) : "j"(a), "j"(b));
    return r;
}

/* Every component of a times a float; the float and the result have registers of their own. */
static __inline__ vfreg EeVuScaleFloat(vfreg a, float s)
{
    int t;
    vfreg f;
    vfreg r;

    __asm__("mfc1 %0,%1" : "=d"(t) : "f"(s));
    __asm__("qmtc2.ni %1,%0" : "=j"(f) : "d"(t));
    __asm__("vmulx.xyzw %0,%1,%2x" : "=j"(r) : "j"(a), "j"(f));
    return r;
}

typedef struct VEC3 { float x, y, z; } VEC3;
struct Moby;

typedef struct CensorBarDef {
    unsigned int bone;              /* 0x00 */
    VEC3 offset;                    /* 0x04 */
    float height;                   /* 0x10 */
    float width;                    /* 0x14 */
} CensorBarDef;

typedef struct CensorBar {
    char pad_00[0xC];
    CensorBarDef *def;              /* 0x0C */
} CensorBar;

typedef struct Camera {
    char pad_00[0x170];
    AVec3 position;                 /* 0x170 */
} Camera;

extern char *g_pMcpGlobals;
extern unsigned int D_L21_0028F1D8;
extern unsigned int D_L21_0028F1DC;
extern void MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(const struct Moby *moby, VEC3 *pos, unsigned int bone, int a, int b);
extern AVec3 *__aml__5AVec3f(AVec3 *self, float s);

extern void DRAW_DeferDraw2DCard__FPC4VEC3UiffUiifb(const VEC3 *pos, unsigned int texture, float width, float height,
                                                   unsigned int color, int a, float offset, int b);

static __inline__ void SetVec(AVec3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void AddTo(VEC3 *a, const VEC3 *b)
{
    a->x += b->x;
    a->y += b->y;
    a->z += b->z;
}

static __inline__ float Dot(const AVec3 *a, const AVec3 *b)
{
    return EeDot3(a->x, a->y, a->z, b->x, b->y, b->z);
}

static __inline__ void Normalize(AVec3 *v)
{
    __aml__5AVec3f(v, EeRsqrt(1.0f, Dot(v, v)));
}

static __inline__ void Scale(AVec3 *out, const AVec3 *a, float s)
{
    AVec3 v;

    EeVuStore(&v, EeVuScaleFloat(EeVuLoad(a), s));
    EeVuStore(out, EeVuLoad(&v));
}

static __inline__ Camera *GetCamera(void)
{
    return *(Camera **)(g_pMcpGlobals + 0x18000 + 0x4094);
}

void PostAnimCallback__9CensorBarP4Moby(CensorBar *self, struct Moby *moby)
{
    VEC3 pos;
    AVec3 target;
    AVec3 dir;

    MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(moby, &pos, self->def->bone, 1, 0);
    AddTo(&pos, &self->def->offset);
    SetVec(&target, pos.x, pos.y, pos.z);
    EeVuStore(&dir, EeVuSub(EeVuLoad(&GetCamera()->position), EeVuLoad(&target)));
    Normalize(&dir);
    Scale(&dir, &dir, 0.45f);
    pos.x += dir.x;
    pos.y += dir.y;
    pos.z += dir.z;
    DRAW_DeferDraw2DCard__FPC4VEC3UiffUiifb(&pos, D_L21_0028F1D8, self->def->width, self->def->height, 0xFF000000, 1, 0.45f, 0);
    DRAW_DeferDraw2DCard__FPC4VEC3UiffUiifb(&pos, D_L21_0028F1DC, self->def->width, self->def->height, 0xFF000000, 1, 0.45f, 0);
}
