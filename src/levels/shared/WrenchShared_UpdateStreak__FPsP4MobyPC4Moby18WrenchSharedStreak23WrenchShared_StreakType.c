/* WrenchShared_UpdateStreak__FPsP4MobyPC4Moby18WrenchSharedStreak23WrenchShared_StreakType -- 2412 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the streak behind the swinging wrench for the current frame of the swing: a growing
 * strip during the swing, two strips that shrink at different speeds after it. A second,
 * tinted copy is drawn a little nearer to the camera. As in the retail, the triangle count
 * of the copy is stored twice and the flag of the camera matrix is tested twice.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y, z, w; } VEC4;
typedef struct { VEC4 row[4]; } MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
} Moby;

/* One point of the recorded path of the wrench; the points come in pairs. */
typedef struct StreakPoint {
    VEC3 pos;                               /* 0x00 */
    unsigned char color[4];                 /* 0x0C */
} StreakPoint;

/* The path of one swing. */
typedef struct StreakPath {
    const StreakPoint *points;              /* 0x00 */
    unsigned int pointCount;                /* 0x04 */
    const unsigned char *pairAtFrame;       /* 0x08 */
    unsigned int frameCount;                /* 0x0C */
    unsigned int maxPairs;                  /* 0x10 */
    unsigned int startFrame;                /* 0x14 */
    unsigned int fadeFrames;                /* 0x18 */
    unsigned int minTailFrames;             /* 0x1C */
    unsigned int maxTailFrames;             /* 0x20 */
} StreakPath;

/* The look of one kind of streak. */
typedef struct StreakLook {
    short texture;                          /* 0x00 */
    short tintTexture;                      /* 0x02 */
    short material;                         /* 0x04 */
    short tintMaterial;                     /* 0x06 */
    short alpha;                            /* 0x08 */
    unsigned short tintAlpha;               /* 0x0A */
    unsigned short color;                   /* 0x0C */
    unsigned short tintColor;               /* 0x0E */
} StreakLook;

typedef struct StreakVertex {
    unsigned short u, v;                    /* 0x00 */
    unsigned short color;                   /* 0x04 */
    unsigned char normal[3];                /* 0x06 */
    float x, y, z;                          /* 0x0C */
} StreakVertex;

typedef struct GDE_PSP_ALPHA_TRIANGLE {
    StreakVertex vertex[3];                 /* 0x00 */
} GDE_PSP_ALPHA_TRIANGLE;

typedef struct StreakMaterial {
    char pad_00[0x74];
    unsigned short texture;                 /* 0x74 */
    char pad_76[0x0E];
    unsigned short baseTexture;             /* 0x84 */
    char pad_86[0x72];
} StreakMaterial;

typedef struct GDE_PSP_ALPHA_CHUNK {
    VEC4 center;                            /* 0x00 */
    unsigned short triangleCount;           /* 0x10 */
    unsigned char flags;                    /* 0x12 */
    StreakMaterial *material;               /* 0x14 */
    VEC4 *centers;                          /* 0x18 */
    GDE_PSP_ALPHA_TRIANGLE *triangles;      /* 0x1C */
} GDE_PSP_ALPHA_CHUNK;

extern const StreakPath D_L03_002D9190[];
extern const StreakLook D_L03_002D9110[];
extern StreakMaterial D_L03_003DF450[];
extern int g_ParticleTextureHandles[];
extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern const MATRIX4 g_identityMatrix;

extern int rand(void);
extern unsigned int fptoui(float x);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void *FX_GetOneFrameMemory__FUi(unsigned int size);
extern void *FX_GetTwoFrameMemory__FUi(unsigned int size);
extern void FX_ComputeTriangleCenters__FP4VEC4P22GDE_PSP_ALPHA_TRIANGLEi(VEC4 *centers, GDE_PSP_ALPHA_TRIANGLE *triangles, int count);
extern void ALPHASORT_AddBatch__FPC7MATRIX4P19GDE_PSP_ALPHA_CHUNK(const MATRIX4 *matrix, GDE_PSP_ALPHA_CHUNK *chunk);
extern void func_L03_161478(GDE_PSP_ALPHA_TRIANGLE *triangles, const StreakPoint *points, unsigned int pairs,
    unsigned char alpha, unsigned short firstV, unsigned short secondV, unsigned short color);

static __inline__ unsigned int Round(float x)
{
    return fptoui(x + 0.5f);
}

static __inline__ const unsigned int *Min(const unsigned int *a, const unsigned int *b)
{
    if (*a < *b) {
        return a;
    }
    return b;
}

static __inline__ int RandomBelow(int range)
{
    return range != 0 ? rand() % range : 0;
}

static __inline__ unsigned int RandomBetween(unsigned int low, unsigned int high)
{
    return low + RandomBelow(high - low);
}

static __inline__ const MATRIX4 *CameraMatrix(void)
{
    return g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float scale)
{
    out->x = v->x * scale;
    out->y = v->y * scale;
    out->z = v->z * scale;
}

static __inline__ StreakMaterial *Material(int index)
{
    return &D_L03_003DF450[index];
}

static __inline__ void SetTexture(StreakMaterial *material, unsigned short texture)
{
    material->texture = texture;
    material->baseTexture = texture;
}

void WrenchShared_UpdateStreak__FPsP4MobyPC4Moby18WrenchSharedStreak23WrenchShared_StreakType(short *tailFrames, Moby *wrench,
    const Moby *owner, int streak, int type)
{
    const StreakPath *path = &D_L03_002D9190[streak];
    unsigned int pair = 0;
    float frame = MOBY_GetMobyAnimTime__FPC4Moby(owner) * 30.0f;
    unsigned int lastFrame = path->startFrame + path->frameCount - 1;

    if (frame > path->startFrame) {
        GDE_PSP_ALPHA_CHUNK *chunk = 0;
        VEC4 *centers = 0;
        GDE_PSP_ALPHA_TRIANGLE *triangles = 0;
        unsigned int triangleCount;

        if (frame < lastFrame) {
            unsigned int whole = fptoui(frame);
            unsigned int index = fptoui(frame - path->startFrame);
            float t = frame - whole;
            unsigned int pairs;
            unsigned int first;

            pair = Round(t * path->pairAtFrame[index + 1] + (1.0f - t) * path->pairAtFrame[index]);
            pairs = *Min(&pair, &path->maxPairs);
            first = pair - pairs;
            triangleCount = pairs * 4;
            chunk = FX_GetOneFrameMemory__FUi(sizeof(GDE_PSP_ALPHA_CHUNK));
            centers = FX_GetOneFrameMemory__FUi(triangleCount * sizeof(VEC4));
            triangles = FX_GetTwoFrameMemory__FUi(triangleCount * sizeof(GDE_PSP_ALPHA_TRIANGLE));
            if (chunk != 0 && centers != 0 && triangles != 0) {
                unsigned char alpha = D_L03_002D9110[type].alpha;
                unsigned short color = D_L03_002D9110[type].color;

                func_L03_161478(triangles, &path->points[first * 2], pairs, alpha, 0, 0x800, color);
                func_L03_161478(&triangles[pairs * 2], &path->points[first * 2], pairs, alpha, 0x800, 0, color);
            }
        } else {
            unsigned int fadePairs;
            unsigned int tailPairs;
            unsigned char fadeAlpha;
            unsigned char tailAlpha;
            unsigned int pairs;
            float left;

            if (*tailFrames < 0) {
                *tailFrames = RandomBetween(path->minTailFrames, path->maxTailFrames);
            }
            fadePairs = 0;
            tailPairs = 0;
            fadeAlpha = 0;
            tailAlpha = 0;
            left = 1.0f - (frame - lastFrame) / path->fadeFrames;
            if (left > 0.0f) {
                fadeAlpha = (int)(left * D_L03_002D9110[type].alpha + 0.5f);
                fadePairs = Round(left * path->maxPairs);
            }
            left = 1.0f - (frame - lastFrame) / *tailFrames;
            if (left > 0.0f) {
                tailAlpha = (int)(left * D_L03_002D9110[type].alpha + 0.5f);
                tailPairs = Round(left * path->maxPairs);
            }
            pairs = fadePairs + tailPairs;
            triangleCount = pairs * 2;
            if (triangleCount != 0) {
                chunk = FX_GetOneFrameMemory__FUi(sizeof(GDE_PSP_ALPHA_CHUNK));
                centers = FX_GetOneFrameMemory__FUi(triangleCount * sizeof(VEC4));
                triangles = FX_GetTwoFrameMemory__FUi(triangleCount * sizeof(GDE_PSP_ALPHA_TRIANGLE));
                if (chunk != 0 && centers != 0 && triangles != 0) {
                    if (fadePairs != 0) {
                        func_L03_161478(triangles, &path->points[path->pointCount] - (fadePairs + 1) * 2, fadePairs, fadeAlpha,
                            0, 0x800, D_L03_002D9110[type].color);
                    }
                    if (tailPairs != 0) {
                        func_L03_161478(&triangles[fadePairs * 2], &path->points[path->pointCount] - (tailPairs + 1) * 2, tailPairs,
                            tailAlpha, 0x800, 0, D_L03_002D9110[type].color);
                    }
                }
            } else {
                *tailFrames = -1;
            }
        }

        if (centers != 0 && triangles != 0 && chunk != 0) {
            GDE_PSP_ALPHA_CHUNK *tintChunk;
            int material;
            VEC4 *tintCenters;
            GDE_PSP_ALPHA_TRIANGLE *tintTriangles;

            FX_ComputeTriangleCenters__FP4VEC4P22GDE_PSP_ALPHA_TRIANGLEi(centers, triangles, triangleCount);
            material = D_L03_002D9110[type].material;
            chunk->material = Material(material);
            SetTexture(chunk->material, g_ParticleTextureHandles[D_L03_002D9110[type].texture]);
            chunk->center.x = triangles[0].vertex[0].x;
            chunk->center.y = triangles[0].vertex[0].y;
            chunk->center.z = triangles[0].vertex[0].z;
            chunk->center.w = 1.0f;
            chunk->triangleCount = triangleCount;
            chunk->triangles = triangles;
            chunk->centers = centers;
            ALPHASORT_AddBatch__FPC7MATRIX4P19GDE_PSP_ALPHA_CHUNK(&owner->matrix, chunk);

            tintChunk = FX_GetOneFrameMemory__FUi(sizeof(GDE_PSP_ALPHA_CHUNK));
            tintCenters = FX_GetOneFrameMemory__FUi(triangleCount * sizeof(VEC4));
            tintTriangles = FX_GetTwoFrameMemory__FUi(triangleCount * sizeof(GDE_PSP_ALPHA_TRIANGLE));
            if (tintChunk != 0 && tintCenters != 0 && tintTriangles != 0) {
                const MATRIX4 *camera;
                VEC3 offset;
                unsigned short color;
                unsigned int i;
                unsigned int j;

                Copy((VEC3 *)&tintChunk->center, (VEC3 *)&chunk->center);
                tintChunk->flags = chunk->flags;
                tintChunk->triangleCount = chunk->triangleCount;
                camera = CameraMatrix() != 0 ? CameraMatrix() : &g_identityMatrix;
                Scale(&offset, (const VEC3 *)&camera->row[2], -0.05f);
                offset.y += 0.025f;
                color = D_L03_002D9110[type].tintColor | (D_L03_002D9110[type].tintAlpha << 12);
                for (i = 0; i < triangleCount; i++) {
                    Copy((VEC3 *)&tintCenters[i], (VEC3 *)&centers[i]);
                    for (j = 0; j < 3; j++) {
                        tintTriangles[i].vertex[j].color = color;
                        tintTriangles[i].vertex[j].x = triangles[i].vertex[j].x + offset.x;
                        tintTriangles[i].vertex[j].y = triangles[i].vertex[j].y + offset.y;
                        tintTriangles[i].vertex[j].z = triangles[i].vertex[j].z + offset.z;
                        tintTriangles[i].vertex[j].u = triangles[i].vertex[j].u;
                        tintTriangles[i].vertex[j].v = triangles[i].vertex[j].v;
                        tintTriangles[i].vertex[j].normal[0] = triangles[i].vertex[j].normal[0];
                        tintTriangles[i].vertex[j].normal[1] = triangles[i].vertex[j].normal[1];
                        tintTriangles[i].vertex[j].normal[2] = triangles[i].vertex[j].normal[2];
                    }
                }
                material = D_L03_002D9110[type].tintMaterial;
                tintChunk->material = Material(material);
                SetTexture(tintChunk->material, g_ParticleTextureHandles[D_L03_002D9110[type].tintTexture]);
                tintChunk->triangleCount = triangleCount;
                tintChunk->centers = tintCenters;
                tintChunk->triangles = tintTriangles;
                ALPHASORT_AddBatch__FPC7MATRIX4P19GDE_PSP_ALPHA_CHUNK(&owner->matrix, tintChunk);
            }
        }
    }
}
