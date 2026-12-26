/* DISPLAY_SetViewMatrixFromCameraMatrix__FPC7MATRIX4 -- 280 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes a camera matrix of the game the view matrix: the first and third axes are turned around, and the
 * renderer gets the inverse. The display module keeps the same view matrix for itself. The fourth
 * components of the matrix rows are never set, and are copied and negated with the rest, as in the
 * retail code.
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

static __inline__ vfreg EeVuNeg(vfreg a)
{
    vfreg r;

    __asm__("vsub.xyzw %0,$vf0,%1" : "=j"(r) : "j"(a));
    return r;
}

static __inline__ void VecCopy(AVec3 *out, const AVec3 *a)
{
    EeVuStore(out, EeVuLoad(a));
}

typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;
typedef struct AglRenderTargetBase AglRenderTargetBase;

typedef struct McpGlobals {
    char pad00000[0x1C094];
    AglRenderTargetBase *target;    /* 0x1C094 */
} McpGlobals;

extern McpGlobals *g_pMcpGlobals;
extern MATRIX4 g_display_ViewMtx;
extern AMtx *Inv__4AMtxRC4AMtx(AMtx *self, const AMtx *mtx);
extern void SetWorldToCameraMtx__19AglRenderTargetBaseRC4AMtx(AglRenderTargetBase *self, const AMtx *mtx);
extern void func_FE_00E608(MATRIX4 *out, const MATRIX4 *in);

static __inline__ void SetPoint(AVec3 *out, const VEC4 *in)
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

static __inline__ void SetMatrix(AMtx *out, const MATRIX4 *in)
{
    AMtx rows;

    SetPoint(Row(&rows, 0), &in->row[0]);
    SetPoint(Row(&rows, 1), &in->row[1]);
    SetPoint(Row(&rows, 2), &in->row[2]);
    SetPoint(Row(&rows, 3), &in->row[3]);
    VecCopy(&out->r[0], &rows.r[0]);
    VecCopy(&out->r[1], &rows.r[1]);
    VecCopy(&out->r[2], &rows.r[2]);
    VecCopy(&out->r[3], &rows.r[3]);
}

/* Turns a vector around in place. The retail code stores the temporary and never reads it back. It also
   stores the copied vector first, and overwrites it with the result before anything reads it. */
static __inline__ void VecNegate(AVec3 *vec)
{
    AVec3 result;

    EeVuStore(&result, EeVuNeg(EeVuLoad(vec)));
    EeVuStore(vec, EeVuLoad(&result));
}

void DISPLAY_SetViewMatrixFromCameraMatrix__FPC7MATRIX4(const MATRIX4 *camera)
{
    AMtx view;

    SetMatrix(&view, camera);
    VecNegate(&view.r[0]);
    VecNegate(&view.r[2]);
    {
        AMtx inverse;

        Inv__4AMtxRC4AMtx(&inverse, &view);
        SetWorldToCameraMtx__19AglRenderTargetBaseRC4AMtx(g_pMcpGlobals->target, &inverse);
    }
    func_FE_00E608(&g_display_ViewMtx, camera);
}
