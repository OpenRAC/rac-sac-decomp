/* OperaEye_InitType__FP8MobyType -- 472 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the two half spheres of the eye, and lays a sphere map over the first one from
 * the directions of its vertices.
 */

struct MobyType;

typedef struct DRAW_VertexUVPos {
    short u;                        /* 0x00 */
    short v;                        /* 0x02 */
    short x;                        /* 0x04 */
    short y;                        /* 0x06 */
    short z;                        /* 0x08 */
} DRAW_VertexUVPos;

/* Vertices of one half sphere. */
typedef struct SphereMesh {
    DRAW_VertexUVPos *verts;
} SphereMesh;

extern SphereMesh D_L18_00214238;
extern SphereMesh D_L18_0021423C;
extern int D_L18_00214240;

/* vertex counts */
extern int D_L18_00214244;

extern int DRAW_GetSphereVertexCount__Fii(int slices, int stacks);
extern void *VRAM_Alloc__FUi(unsigned int size);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void DRAW_FormSphere__FP16DRAW_VertexUVPosiiiff(DRAW_VertexUVPos *verts, int count, int slices, int stacks, float from, float to);

static __inline__ void *Alloc(unsigned int size)
{
    if (size != 0)
        return _Alloc__6ApeMemUi10ApeMemPooli(size, 0, 16);
    return 0;
}

static __inline__ void AllocVertices(DRAW_VertexUVPos **verts, int count)
{
    unsigned int size = count * sizeof(DRAW_VertexUVPos);

    *verts = VRAM_Alloc__FUi(size);
    if (*verts == 0)
        *verts = Alloc(size);
}

static __inline__ int ToFixed(const float *one, float f)
{
    return (int)(*one * f);
}

/* Texture coordinate, in 14 bits of fraction, from one part of a unit vector in 15 bits. */
static __inline__ short MapCoord(short n)
{
    float part = __builtin_fabsf((float)n) * (1.0f / 32767.0f);
    float one = 16384.0f;

    return ToFixed(&one, part) - 0x4000;
}

void OperaEye_InitType__FP8MobyType(struct MobyType *type)
{
    int i, count;

    count = DRAW_GetSphereVertexCount__Fii(10, 10);
    AllocVertices(&D_L18_00214238.verts, count);
    DRAW_FormSphere__FP16DRAW_VertexUVPosiiiff(D_L18_00214238.verts, count, 10, 10, 0.0f, 1.5707964f);
    D_L18_00214240 = count;
    for (i = 0; i < count; i++) {
        D_L18_00214238.verts[i].u = MapCoord(D_L18_00214238.verts[i].x);
        D_L18_00214238.verts[i].v = MapCoord(D_L18_00214238.verts[i].y);
    }
    count = DRAW_GetSphereVertexCount__Fii(10, 10);
    AllocVertices(&D_L18_0021423C.verts, count);
    DRAW_FormSphere__FP16DRAW_VertexUVPosiiiff(D_L18_0021423C.verts, count, 10, 10, 0.0f, 1.5707964f);
    D_L18_00214244 = count;
}
