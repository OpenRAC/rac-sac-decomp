/* Render__10ApeGeomDefR23AglTopologyRenderParams -- 484 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the model of a geometry for its distance to the camera. The model is faded out near the
 * distance where it appears and near the one where it vanishes. The fade is also limited to 0 to 1,
 * as in the retail code, although the tests before it already ensure that.
 */

/* Square root as the engine's math library takes it, without the check and the fallback call of sqrtf. */
static __inline__ float EeSqrt(float x)
{
    float r;

    __asm__ __volatile__("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(r) : "f"(x));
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

static __inline__ vfreg EeVuSub(vfreg a, vfreg b)
{
    vfreg r;

    __asm__("vsub.xyzw %0,%1,%2" : "=j"(r) : "j"(a), "j"(b));
    return r;
}

static __inline__ void VecDifference(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    EeVuStore(out, EeVuSub(EeVuLoad(a), EeVuLoad(b)));
}

static __inline__ float VecDot(const AVec3 *a, const AVec3 *b)
{
    return EeDot3(a->x, a->y, a->z, b->x, b->y, b->z);
}

static __inline__ float VecLength(const AVec3 *a)
{
    return EeSqrt(VecDot(a, a));
}

typedef struct AglLight AglLight;

typedef struct AglTopologyRenderParams {
    AMtx world;                 /* 0x00 */
    AglLight *lights;           /* 0x40 */
    signed char channel;        /* 0x44 */
    unsigned char alpha;        /* 0x45 */
} AglTopologyRenderParams;

extern AMtx D_FE_00225780;           /* the matrix of the camera */

static __inline__ const AVec3 *MtxPosition(const AMtx *mtx)
{
    return &mtx->r[3];
}

typedef struct AglTopology AglTopology;

typedef struct ApeGeomLod {
    AglTopology *topology;      /* 0x00 */
} ApeGeomLod;

typedef struct ApeGeomDef {
    int unk_00[15];             /* 0x00 */
    float radius;               /* 0x3C */
    int unk_40[12];             /* 0x40 */
    unsigned char lodCount;     /* 0x70 */
    float fadeDistance;         /* 0x74 */
    float minDistance;          /* 0x78 */
    int unk_7C;                 /* 0x7C */
} ApeGeomDef;

extern ApeGeomLod *CalcLOD__10ApeGeomDeff(const ApeGeomDef *self, float distance);
extern void Render__11AglTopologyR23AglTopologyRenderParams(AglTopology *self, AglTopologyRenderParams *params);

static __inline__ float Distance(const AVec3 *a, const AVec3 *b)
{
    AVec3 offset;

    VecDifference(&offset, a, b);
    return VecLength(&offset);
}

int Render__10ApeGeomDefR23AglTopologyRenderParams(const ApeGeomDef *self, AglTopologyRenderParams *params)
{
    float radius = self->radius;
    float distance = Distance(&params->world.r[3], MtxPosition(&D_FE_00225780)) - radius;
    ApeGeomLod *lod = CalcLOD__10ApeGeomDeff(self, distance);

    if (lod == 0) {
        return 0;
    }
    if (self->fadeDistance > 0.00001f) {
        if (self->minDistance > 0.0f && distance < self->minDistance) {
            float fade = 1.0f - (self->minDistance - distance) / self->fadeDistance;

            if (fade <= 1.0f / 255.0f) {
                return 0;
            }
            fade = fade < 1.0f ? fade : 1.0f;
            fade = fade > 0.0f ? fade : 0.0f;
            params->alpha = (int)(params->alpha * fade);
        }
        {
            float maxDistance = (&self->minDistance)[self->lodCount * 2];

            if (distance > maxDistance - self->fadeDistance) {
                float fade = (maxDistance - distance) / self->fadeDistance;

                if (fade <= 1.0f / 255.0f) {
                    return 0;
                }
                fade = fade < 1.0f ? fade : 1.0f;
                fade = fade > 0.0f ? fade : 0.0f;
                params->alpha = (int)(params->alpha * fade);
            }
        }
    }
    if (params->alpha == 0) {
        return 0;
    }
    Render__11AglTopologyR23AglTopologyRenderParams(lod->topology, params);
    return 1;
}
