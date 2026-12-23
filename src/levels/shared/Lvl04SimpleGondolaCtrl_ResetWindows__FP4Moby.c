/* Lvl04SimpleGondolaCtrl_ResetWindows__FP4Moby -- 504 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Queues the lit gondola windows for this frame: copies the vertex and matrix
 * templates into frame memory and adds them to the alpha-sorted batches.
 */

typedef struct {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct {
    VEC4 row[4];
} MATRIX4;

typedef struct {
    float u;
    float v;
    unsigned int color;
    float x;
    float y;
    float z;
} WindowVertex;

typedef struct {
    WindowVertex vertex[12];
} WindowMesh;

typedef struct {
    VEC4 bounds;                     /* 0x00 */
    unsigned short count;            /* 0x10 */
    int texture;                     /* 0x14 */
    MATRIX4 *matrix;                 /* 0x18 */
    WindowMesh *mesh;                /* 0x1C */
} AlphaChunk;

typedef struct {
    char pad_00[0x18];
    const MATRIX4 *windows;          /* 0x18 */
} GondolaCtrlParams;

typedef struct {
    char pad_00[0x54];
    GondolaCtrlParams *params;       /* 0x54 */
} Moby;

extern WindowMesh D_L10_003B2C18;
extern MATRIX4 D_L10_0026E5A0;
extern VEC4 D_L10_0026E5E0;
extern int g_ParticleTextureHandles[];
extern void *FX_GetOneFrameMemory__FUi(unsigned int size);
extern void *FX_GetTwoFrameMemory__FUi(unsigned int size);
extern void ALPHASORT_AddBatch__FPC7MATRIX4P19GDE_PSP_ALPHA_CHUNK(const MATRIX4 *matrix, AlphaChunk *chunk);

static __inline__ void CopyVec4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

void Lvl04SimpleGondolaCtrl_ResetWindows__FP4Moby(Moby *self)
{
    GondolaCtrlParams *p = self->params;
    AlphaChunk *chunk;
    MATRIX4 *matrix;
    WindowMesh *mesh;

    if (p->windows != 0) {
        chunk = FX_GetOneFrameMemory__FUi(sizeof(AlphaChunk));
        matrix = FX_GetOneFrameMemory__FUi(sizeof(MATRIX4));
        mesh = FX_GetTwoFrameMemory__FUi(sizeof(WindowMesh));
        if (chunk != 0 && matrix != 0 && mesh != 0) {
            *mesh = D_L10_003B2C18;
            *matrix = D_L10_0026E5A0;
            chunk->texture = g_ParticleTextureHandles[318];
            CopyVec4(&chunk->bounds, &D_L10_0026E5E0);
            chunk->count = 4;
            chunk->mesh = mesh;
            chunk->matrix = matrix;
            ALPHASORT_AddBatch__FPC7MATRIX4P19GDE_PSP_ALPHA_CHUNK(p->windows, chunk);
        }
    }
}
