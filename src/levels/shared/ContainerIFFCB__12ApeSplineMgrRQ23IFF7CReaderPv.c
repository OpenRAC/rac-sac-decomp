/* ContainerIFFCB__12ApeSplineMgrRQ23IFF7CReaderPv -- 324 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads a spline from a file and adds it to the map of the splines. The file keeps the two
 * handles of a stretch of the curve as positions, both with the knot where the stretch starts;
 * each one becomes a tangent, relative to the position of its own knot. The two ends get zero
 * tangents. As in the retail code, the tangent out of the last knot is computed before zero
 * replaces it, and every difference is also stored in a temporary that nothing reads.
 */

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

static __inline__ void VecCopy(AVec3 *out, const AVec3 *a)
{
    EeVuStore(out, EeVuLoad(a));
}

static __inline__ void VecDifference(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    EeVuStore(out, EeVuSub(EeVuLoad(a), EeVuLoad(b)));
}

typedef struct SplineKnot {
    AVec3 position;             /* 0x00 */
    AVec3 tangentIn;            /* 0x10 */
    AVec3 tangentOut;           /* 0x20 */
    float parameter;            /* 0x30 */
} SplineKnot;                   /* 0x40 */

typedef struct ApeSpline {
    char name[32];              /* 0x00 */
    unsigned int closed : 1;    /* 0x20 */
    unsigned int unk_20 : 15;
    unsigned int count : 16;    /* 0x22 */
    SplineKnot *knots;          /* 0x24 */
    float length;               /* 0x28 */
    int unk_2C[2];              /* 0x2C */
} ApeSpline;

typedef struct ApeHashStr {
    unsigned int hash;          /* 0x00 */
    int unk_04;                 /* 0x04 */
} ApeHashStr;

typedef struct ApeTBinMap ApeTBinMap;
extern ApeTBinMap _12ApeSplineMgr$s_map;
extern const AVec3 _10AVec3Const$ZERO;
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern ApeSpline *__9ApeSpline(ApeSpline *self);
extern int Process__Q23IFF7CReaderPv(void *self, void *data);
extern void Update__9ApeSpline(ApeSpline *self);
extern unsigned int GenerateHash32__7ApeHashPCc(const char *text);
extern void Add__t10ApeTBinMap2ZUiZP9ApeSplineRCUiP9ApeSpline(ApeTBinMap *self, const unsigned int *key, ApeSpline *spline);

int ContainerIFFCB__12ApeSplineMgrRQ23IFF7CReaderPv(void *reader)
{
    ApeSpline *spline = __9ApeSpline(_Alloc__6ApeMemUi10ApeMemPooli(sizeof(ApeSpline), 0, 16));

    Process__Q23IFF7CReaderPv(reader, spline);
    if (spline->count >= 2) {
        int i;

        for (i = spline->count - 1; i >= 0; i--) {
            AVec3 tangent;

            VecDifference(&tangent, &spline->knots[i].tangentIn, &spline->knots[i].position);
            VecCopy(&spline->knots[i].tangentOut, &tangent);
            if (i > 0) {
                VecDifference(&tangent, &spline->knots[i - 1].tangentOut, &spline->knots[i].position);
                VecCopy(&spline->knots[i].tangentIn, &tangent);
            }
        }
        VecCopy(&spline->knots[0].tangentIn, &_10AVec3Const$ZERO);
        VecCopy(&spline->knots[spline->count - 1].tangentOut, &_10AVec3Const$ZERO);
    }
    {
        ApeTBinMap *map;
        ApeHashStr key;

        Update__9ApeSpline(spline);
        map = &_12ApeSplineMgr$s_map;
        key.hash = GenerateHash32__7ApeHashPCc(spline->name);
        Add__t10ApeTBinMap2ZUiZP9ApeSplineRCUiP9ApeSpline(map, &key.hash, spline);
    }
    return 1;
}
