/* SanzHotSpotEnqueueCylinder__FifPC8MATRIX43UiUifb16HotSpotBlendMode -- 616 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Queues a cylinder-shaped hot spot, if there is room for one more, unless it lies completely behind the
 * camera. Remembers whether the near plane of the camera may touch it.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX43 {
    VEC3 row[4];
} MATRIX43;

typedef struct AVec3 {
    float x, y, z, w;
} AVec3 __attribute__((aligned(16)));

typedef struct AMtx {
    AVec3 row[4];
} AMtx;

typedef struct SanzHotSpot {
    int shape;                      /* 0x00: 0 cone, 1 cylinder */
    int segments;                   /* 0x04 */
    float radius;                   /* 0x08 */
    MATRIX43 matrix;                /* 0x0C */
    unsigned int color;             /* 0x3C */
    unsigned int unk_40;            /* 0x40 */
    float unk_44;                   /* 0x44 */
    unsigned char unk_48;           /* 0x48 */
    unsigned char cameraInside;     /* 0x49 */
    int blendMode;                  /* 0x4C */
} SanzHotSpot;

typedef struct Camera {
    char pad_00[0x38];
    float nearPlane;                /* 0x38 */
    char pad_3C[0xC4];
    AMtx view;                      /* 0x100 */
} Camera;

typedef struct McpGlobals {
    char pad_00000[0x1C094];
    Camera *camera;                 /* 0x1C094 */
} McpGlobals;

extern unsigned char s_sanzNumHotSpots;
extern SanzHotSpot s_sanzHotSpots[];
extern McpGlobals *g_pMcpGlobals;
extern void SanzHotSpotInit__Fv(void);
extern AVec3 *CalcScale__C4AMtxR5AVec3(const AMtx *self, AVec3 *scale);
extern AMtx *Normalize__4AMtx(AMtx *self);
extern AVec3 *Mul__5AVec3RC5AVec3RC4AMtx(AVec3 *self, const AVec3 *v, const AMtx *m);

static __inline__ float Larger(float a, float b)
{
    return a - b >= 0.0f ? a : b;
}

static __inline__ void SetRow(AVec3 *row, const VEC3 *v)
{
    float x = v->x;
    float y = v->y;
    float z = v->z;

    row->x = x;
    row->y = y;
    row->z = z;
}

static __inline__ void MatrixFrom43(AMtx *out, const MATRIX43 *m)
{
    SetRow(&out->row[0], &m->row[0]);
    SetRow(&out->row[1], &m->row[1]);
    SetRow(&out->row[2], &m->row[2]);
    SetRow(&out->row[3], &m->row[3]);
}

void SanzHotSpotEnqueueCylinder__FifPC8MATRIX43UiUifb16HotSpotBlendMode(int segments, float radius, const MATRIX43 *matrix,
    unsigned int color, unsigned int unk_40, float unk_44, int unk_48, int blendMode)
{
    SanzHotSpotInit__Fv();
    if (s_sanzNumHotSpots < 12) {
        AMtx m;
        AVec3 scale;
        AVec3 center;
        float reach;

        MatrixFrom43(&m, matrix);
        CalcScale__C4AMtxR5AVec3(&m, &scale);
        Normalize__4AMtx(&m);
        Mul__5AVec3RC5AVec3RC4AMtx(&center, &m.row[3], &g_pMcpGlobals->camera->view);
        reach = Larger(scale.x, scale.y) * radius;
        reach = reach + g_pMcpGlobals->camera->nearPlane;
        if (!(center.z > reach)) {
            SanzHotSpot *spot;
            int cameraInside = 0;
            int count;
            int index;

            if (center.z > -reach)
                cameraInside = 1;
            count = s_sanzNumHotSpots;
            index = count;
            count++;
            s_sanzNumHotSpots = count;
            spot = &s_sanzHotSpots[index]; 

            spot->shape = 1;
            spot->segments = segments;
            spot->radius = radius;
            spot->matrix = *matrix;
            spot->color = color;
            spot->unk_40 = unk_40;
            spot->unk_44 = unk_44;
            spot->unk_48 = unk_48;
            spot->cameraInside = cameraInside;
            spot->blendMode = blendMode;
        }
    }
}
