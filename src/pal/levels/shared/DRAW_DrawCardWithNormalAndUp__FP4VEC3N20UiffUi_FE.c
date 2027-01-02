/* DRAW_DrawCardWithNormalAndUp__FP4VEC3N20UiffUi -- 240 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws a textured card at a position, turned to face a normal with a given up direction, and
 * returns its draw object or null.
 */

/* Single VU0 instructions on vector registers that the compiler allocates.
   A vfreg is a 128-bit integer whose uses in these helpers put it in a vector register.
   Loads and stores are plain C. */
typedef struct AVec3 { float x, y, z, w; } __attribute__((aligned(16))) AVec3;

typedef struct AMtx { AVec3 r[4]; } AMtx;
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

/* The cross product; the last component of the result is zero. */
static __inline__ vfreg EeVuCross(vfreg a, vfreg b)
{
    vfreg r;

    __asm__("vsub.w %0,$vf0,$vf0\n\tvopmula.xyz ACC,%1,%2\n\tvopmsub.xyz %0,%2,%1" : "=j"(r) : "j"(a), "j"(b));
    return r;
}

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct DrawObj {
    char pad00[0x18];
    AMtx *mtx;                      /* 0x18 */
    char pad1C[8];
} DrawObj;

typedef struct DrawObjManager {
    int tex0;                       /* 0x00 */
    int tex1;                       /* 0x04 */
    DrawObj obj3D[0x109];
    DrawObj obj2D[0x2BC];
    AMtx mtx[0x109];
} DrawObjManager;

/* The singleton holder: one pointer to the live manager. */
typedef struct DrawObjManagerRef {
    DrawObjManager *instance;       /* 0x00 */
} DrawObjManagerRef;

extern DrawObjManagerRef _14DrawObjManager$s_singletonInstance;
extern int ForceAllocateMtx__14DrawObjManagerPP4AMtx(DrawObjManager *mgr, AMtx **mtx);
extern DrawObj *DRAW_Draw2DCard__FPC4VEC3UiffUiif(const VEC3 *pos, unsigned int material, float w, float h, unsigned int color, int unused, float angle);

/* True when the object owns a matrix, after trying to give it one. */
static __inline__ unsigned char HasMtx(DrawObj *obj)
{
    int r;

    if (obj->mtx != &_14DrawObjManager$s_singletonInstance.instance->mtx[0]) {
        r = 1;
    } else {
        r = ForceAllocateMtx__14DrawObjManagerPP4AMtx(_14DrawObjManager$s_singletonInstance.instance, &obj->mtx);
    }
    return r;
}

static __inline__ void SetAxis(AVec3 *out, const VEC3 *in)
{
    float x = in->x;
    float y = in->y;
    float z = in->z;

    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ AVec3 *Row(AMtx *m, int i)
{
    return &m->r[i];
}

static __inline__ void SetCross(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    AVec3 result;

    EeVuStore(&result, EeVuCross(EeVuLoad(a), EeVuLoad(b)));
    EeVuStore(out, EeVuLoad(&result));
}

DrawObj *DRAW_DrawCardWithNormalAndUp__FP4VEC3N20UiffUi(VEC3 *pos, VEC3 *up, VEC3 *normal, unsigned int material, float w, float h, unsigned int color)
{
    DrawObj *obj;

    obj = DRAW_Draw2DCard__FPC4VEC3UiffUiif(pos, material, w, h, color, 0, 0.0f);
    if (obj == 0) {
        return 0;
    }
    if (HasMtx(obj)) {
        SetAxis(Row(obj->mtx, 2), normal);
        SetAxis(Row(obj->mtx, 1), up);
        SetCross(Row(obj->mtx, 0), Row(obj->mtx, 1), Row(obj->mtx, 2));
    }
    return obj;
}
