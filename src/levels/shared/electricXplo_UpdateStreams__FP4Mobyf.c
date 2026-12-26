/* electricXplo_UpdateStreams__FP4Mobyf -- 4252 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the three lightning streams of an electric explosion: each one is a narrow white strip and a
 * wider blue one, built from four pieces that shake a little more every frame. Both triangle lists
 * go to the list of see-through triangles.
 *
 * As in the retail code, the camera flag is tested twice, once to see whether there is a camera matrix
 * and once more to fetch it; the six blocks of memory are tested again before the lists are drawn; and
 * the step to the next point is stored and never read back.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_169A80.c.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[3]; VEC3 pos; float w; } MATRIX4;

typedef struct GDE_PSP_ALPHA_VERTEX {
    short s, t;                             /* 0x00 */
    unsigned short color;                   /* 0x04 */
    signed char nx, ny, nz;                 /* 0x06 */
    VEC3 pos;                               /* 0x0C */
} GDE_PSP_ALPHA_VERTEX;

typedef struct GDE_PSP_ALPHA_TRIANGLE {
    GDE_PSP_ALPHA_VERTEX v[3];              /* 0x00 */
} GDE_PSP_ALPHA_TRIANGLE;

typedef struct Material {
    char pad_00[0x74];
    unsigned short texture;                 /* 0x74 */
    char pad_76[0x0E];
    unsigned short baseTexture;             /* 0x84 */
    char pad_86[0x72];
} Material;

typedef struct GDE_PSP_ALPHA_CHUNK {
    VEC4 center;                            /* 0x00 */
    unsigned short triangleCount;           /* 0x10 */
    unsigned char flags;                    /* 0x12 */
    Material *material;                     /* 0x14 */
    VEC4 *centers;                          /* 0x18 */
    GDE_PSP_ALPHA_TRIANGLE *triangles;      /* 0x1C */
} GDE_PSP_ALPHA_CHUNK;

typedef struct ElectricXploData {
    float lengths[18];                      /* 0x000 */
    char pad_48[0x18];
    VEC3 dirs[18];                          /* 0x060 */
    char pad_138[4];
    short texture;                          /* 0x13C */
} ElectricXploData;

typedef struct Moby {
    VEC4 row[3];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[0x18];
    ElectricXploData *data;                 /* 0x54 */
} Moby;

extern Material D_L03_003DCDE0[];
extern int g_ParticleTextureHandles[];
extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern const MATRIX4 g_identityMatrix;
extern int rand(void);
extern float sqrtf(float x);
extern void *FX_GetOneFrameMemory__FUi(unsigned int size);
extern void *FX_GetTwoFrameMemory__FUi(unsigned int size);
extern void FX_ComputeTriangleCenters__FP4VEC4P22GDE_PSP_ALPHA_TRIANGLEi(VEC4 *centers, GDE_PSP_ALPHA_TRIANGLE *triangles, int count);
extern void ALPHASORT_AddBatch__FPC7MATRIX4P19GDE_PSP_ALPHA_CHUNK(const MATRIX4 *matrix, GDE_PSP_ALPHA_CHUNK *chunk);
#define PUT_VERTEX(vertex, normal, px, py, pz, tint, u, w) \
    { \
        (vertex).nx = (normal).x * 127.0f; \
        (vertex).ny = (normal).y * 127.0f; \
        (vertex).nz = (normal).z * 127.0f; \
        (vertex).pos.x = (px); \
        (vertex).pos.y = (py); \
        (vertex).pos.z = (pz); \
        (vertex).color = (tint); \
        (vertex).s = (u); \
        (vertex).t = (w); \
    }

static __inline__ const MATRIX4 *CameraMatrix(void)
{
    if (g_cam_HasBeenUpdated) {
        return &g_cam_worldMat;
    }
    return 0;
}

static __inline__ unsigned short ParticleTexture(int index)
{
    return g_ParticleTextureHandles[index];
}

static __inline__ float RandomRange(float low, float high)
{
    return (high - low) * (rand() * (1.0f / 2147483648.0f)) + low;
}

static __inline__ void VEC_Copy(VEC3 *out, const VEC3 *in) { out->x = in->x; out->y = in->y; out->z = in->z; }
static __inline__ void VEC_Add(VEC3 *out, const VEC3 *a, const VEC3 *b) { out->x = a->x + b->x; out->y = a->y + b->y; out->z = a->z + b->z; }
static __inline__ void VEC_Sub(VEC3 *out, const VEC3 *a, const VEC3 *b) { out->x = a->x - b->x; out->y = a->y - b->y; out->z = a->z - b->z; }
static __inline__ void VEC_ScaleBy(VEC3 *out, float k, const VEC3 *v) { out->x = k * v->x; out->y = k * v->y; out->z = k * v->z; }
static __inline__ void VEC_Scale(VEC3 *out, const VEC3 *v, float k) { out->x = v->x * k; out->y = v->y * k; out->z = v->z * k; }

static __inline__ void VEC_Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void VEC_Normalize(VEC3 *out, const VEC3 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lengthSq < 9.5367431640625e-07f)) {
        float length = sqrtf(lengthSq);
        float inverse = 1.0f / length;

        out->x = v->x * inverse;
        out->y = v->y * inverse;
        out->z = v->z * inverse;
    }
}

void electricXplo_UpdateStreams__FP4Mobyf(Moby *self, float dt)
{
    int count1 = 24;
    int count2 = 24;
    GDE_PSP_ALPHA_CHUNK *batch1;
    VEC4 *centers1;
    GDE_PSP_ALPHA_TRIANGLE *tris1;
    GDE_PSP_ALPHA_CHUNK *batch2;
    VEC4 *centers2;
    GDE_PSP_ALPHA_TRIANGLE *tris2;
    ElectricXploData *data;
    VEC3 dir;
    const MATRIX4 *camera;
    int base;

    camera = CameraMatrix() != 0 ? CameraMatrix() : &g_identityMatrix;
    data = self->data;
    VEC_Sub(&dir, &camera->pos, &self->pos);
    VEC_Normalize(&dir, &dir);

    batch1 = FX_GetOneFrameMemory__FUi(sizeof(GDE_PSP_ALPHA_CHUNK));
    centers1 = FX_GetOneFrameMemory__FUi(count1 * sizeof(VEC4));
    tris1 = FX_GetTwoFrameMemory__FUi(count1 * sizeof(GDE_PSP_ALPHA_TRIANGLE));
    batch2 = FX_GetOneFrameMemory__FUi(sizeof(GDE_PSP_ALPHA_CHUNK));
    centers2 = FX_GetOneFrameMemory__FUi(count2 * sizeof(VEC4));
    tris2 = FX_GetTwoFrameMemory__FUi(count2 * sizeof(GDE_PSP_ALPHA_TRIANGLE));

    base = data->texture;
    if (batch1 && centers1 && tris1 && batch2 && centers2 && tris2) {
        int s0 = base;
        int s1;
        int n = 0;
        int m;
        unsigned int i;

        if (s0 < 0) {
            s0 += 0x2000;
        }
        s1 = base + 0x800;
        if (s1 < 0) {
            s1 = 0x2000 - s1;
        }
        for (i = 0; i < 3; i++) {
            VEC3 side, half, pos, step;
            unsigned int j, k;

            VEC_Copy(&pos, &self->pos);
            for (j = 0; j < 4; j++) {
                m = n;

                VEC_Cross(&side, &dir, &data->dirs[i * 6 + j]);
                VEC_Scale(&half, &side, 0.05f);
                PUT_VERTEX(tris1[n].v[0], dir, pos.x + half.x, pos.y + half.y, pos.z + half.z, 0xFFFF, s0, 0);
                PUT_VERTEX(tris1[n].v[1], dir, pos.x - half.x, pos.y - half.y, pos.z - half.z, 0xFFFF, s0, 0x800);
                n += 2;
                VEC_Scale(&half, &side, 0.1f);
                PUT_VERTEX(tris2[m].v[0], dir, pos.x + half.x, pos.y + half.y, pos.z + half.z, 0xFF44, s0, 0);
                PUT_VERTEX(tris2[m].v[1], dir, pos.x - half.x, pos.y - half.y, pos.z - half.z, 0xFF44, s0, 0x800);
                data->dirs[i * 6 + j].x += RandomRange(-0.2f, 0.2f);
                data->dirs[i * 6 + j].y += RandomRange(-0.2f, 0.2f);
                data->dirs[i * 6 + j].z += RandomRange(-0.2f, 0.2f);
                VEC_ScaleBy(&step, data->lengths[i * 6 + j], &data->dirs[i * 6 + j]);
                VEC_Add(&pos, &pos, &step);
                pos.x += RandomRange(-0.2f, 0.2f);
                pos.y += RandomRange(-0.2f, 0.2f);
                pos.z += RandomRange(-0.2f, 0.2f);
            }
            n -= 7;
            for (k = 0; k < 3; k++) {
                m = n;

                PUT_VERTEX(tris1[n].v[0], dir, tris1[n - 1].v[1].pos.x, tris1[n - 1].v[1].pos.y, tris1[n - 1].v[1].pos.z, 0xFFFF, s0, 0x800);
                PUT_VERTEX(tris1[n].v[1], dir, tris1[n + 1].v[0].pos.x, tris1[n + 1].v[0].pos.y, tris1[n + 1].v[0].pos.z, 0xFFFF, s1, 0);
                PUT_VERTEX(tris1[n].v[2], dir, tris1[n + 1].v[1].pos.x, tris1[n + 1].v[1].pos.y, tris1[n + 1].v[1].pos.z, 0xFFFF, s1, 0x800);
                n--;
                PUT_VERTEX(tris1[n].v[2], dir, tris1[n + 1].v[1].pos.x, tris1[n + 1].v[1].pos.y, tris1[n + 1].v[1].pos.z, 0xFFFF, s1, 0);
                n += 3;
                PUT_VERTEX(tris2[m].v[0], dir, tris2[m - 1].v[1].pos.x, tris2[m - 1].v[1].pos.y, tris2[m - 1].v[1].pos.z, 0xFF44, s0, 0x800);
                PUT_VERTEX(tris2[m].v[1], dir, tris2[m + 1].v[0].pos.x, tris2[m + 1].v[0].pos.y, tris2[m + 1].v[0].pos.z, 0xFF44, s1, 0);
                PUT_VERTEX(tris2[m].v[2], dir, tris2[m + 1].v[1].pos.x, tris2[m + 1].v[1].pos.y, tris2[m + 1].v[1].pos.z, 0xFF44, s1, 0x800);
                m--;
                PUT_VERTEX(tris2[m].v[2], dir, tris2[m + 1].v[1].pos.x, tris2[m + 1].v[1].pos.y, tris2[m + 1].v[1].pos.z, 0xFF44, s1, 0);
            }
            m = n;
            VEC_Cross(&side, &dir, &data->dirs[i * 6 + 3]);
            VEC_Scale(&half, &side, 0.05f);
            n--;
            PUT_VERTEX(tris1[n].v[2], dir, pos.x + half.x, pos.y + half.y, pos.z + half.z, 0xFFF, s1, 0);
            n++;
            PUT_VERTEX(tris1[n].v[0], dir, tris1[n - 1].v[1].pos.x, tris1[n - 1].v[1].pos.y, tris1[n - 1].v[1].pos.z, 0xFFFF, s0, 0x800);
            PUT_VERTEX(tris1[n].v[1], dir, tris1[n - 1].v[2].pos.x, tris1[n - 1].v[2].pos.y, tris1[n - 1].v[2].pos.z, 0xFFF, s1, 0);
            PUT_VERTEX(tris1[n].v[2], dir, pos.x - half.x, pos.y - half.y, pos.z - half.z, 0xFFF, s1, 0x800);
            VEC_Scale(&half, &side, 0.1f);
            m--;
            PUT_VERTEX(tris2[m].v[2], dir, pos.x + half.x, pos.y + half.y, pos.z + half.z, 0xF44, s1, 0);
            m++;
            PUT_VERTEX(tris2[m].v[0], dir, tris2[m - 1].v[1].pos.x, tris2[m - 1].v[1].pos.y, tris2[m - 1].v[1].pos.z, 0xFF44, s0, 0x800);
            PUT_VERTEX(tris2[m].v[1], dir, tris2[m - 1].v[2].pos.x, tris2[m - 1].v[2].pos.y, tris2[m - 1].v[2].pos.z, 0xF44, s1, 0);
            PUT_VERTEX(tris2[m].v[2], dir, pos.x - half.x, pos.y - half.y, pos.z - half.z, 0xF44, s1, 0x800);
            n++;
        }
    }
    if (centers1 && tris1 && batch1 && centers2 && tris2 && batch2) {
        FX_ComputeTriangleCenters__FP4VEC4P22GDE_PSP_ALPHA_TRIANGLEi(centers1, tris1, count1);
        FX_ComputeTriangleCenters__FP4VEC4P22GDE_PSP_ALPHA_TRIANGLEi(centers2, tris2, count2);
        batch1->material = &D_L03_003DCDE0[0];
        D_L03_003DCDE0[0].baseTexture = D_L03_003DCDE0[0].texture = ParticleTexture(0x11C);
        batch2->material = &D_L03_003DCDE0[1];
        D_L03_003DCDE0[1].baseTexture = D_L03_003DCDE0[1].texture = ParticleTexture(8);
        batch1->center.x = tris1->v[0].pos.x;
        batch1->center.y = tris1->v[0].pos.y;
        batch1->center.z = tris1->v[0].pos.z;
        batch1->center.w = 1.0f;
        batch1->triangleCount = count1;
        batch1->triangles = tris1;
        batch1->centers = centers1;
        ALPHASORT_AddBatch__FPC7MATRIX4P19GDE_PSP_ALPHA_CHUNK(&g_identityMatrix, batch1);
        batch2->center.x = tris2->v[0].pos.x;
        batch2->center.y = tris2->v[0].pos.y;
        batch2->center.z = tris2->v[0].pos.z;
        batch2->center.w = 1.0f;
        batch2->triangleCount = count2;
        batch2->triangles = tris2;
        batch2->centers = centers2;
        ALPHASORT_AddBatch__FPC7MATRIX4P19GDE_PSP_ALPHA_CHUNK(&g_identityMatrix, batch2);
    }
}
