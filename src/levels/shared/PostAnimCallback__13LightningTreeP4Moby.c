/* PostAnimCallback__13LightningTreeP4Moby -- 1816 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws a lightning tree: lets its joints jump about at random, then draws a flat ribbon that
 * faces the camera from every joint to its parent.
 *
 * Note: the camera is asked for once at the top of the function and this first answer is not
 * read; the drawing loop asks again for every joint. The test in that first call leaves no
 * instruction. Its trace is the border of the first block: the addresses of the first two joints
 * are worked out once near the top and copied for the later loops, one of the copies to the stack.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 rows[4]; } MATRIX4;
typedef struct Moby Moby;
typedef struct DRAW_RenderContext DRAW_RenderContext;

typedef struct LightningTreeConfig {
    unsigned int minTime;                   /* 0x00 */
    unsigned int maxTime;                   /* 0x04 */
    MATRIX4 matrix;                         /* 0x08 */
    float minAngle;                         /* 0x48 */
    float maxAngle;                         /* 0x4C */
    float minLength;                        /* 0x50 */
    float maxLength;                        /* 0x54 */
    char pad_58[0x10];
    float width;                            /* 0x68 */
    float sideNoise;                        /* 0x6C */
    float alongNoise;                       /* 0x70 */
} LightningTreeConfig;

typedef struct LightningNode {
    VEC3 pos;                               /* 0x00 */
    signed char parent;                     /* 0x0C, -1 after the last joint */
    unsigned int color;                     /* 0x10 */
} LightningNode;

typedef struct LightningTree {
    int field_00;
    int field_04;
    const void *vtable;                     /* 0x08 */
    const LightningTreeConfig *config;      /* 0x0C */
    unsigned int texOffset;                 /* 0x10 */
    unsigned int texLength;                 /* 0x14 */
    LightningNode nodes[6];                 /* 0x18 */
    unsigned int timer;                     /* 0x90 */
    Moby *moby;                             /* 0x94 */
} LightningTree;

typedef struct CameraMatrix {
    VEC4 rows[3];                           /* 0x00 */
    VEC3 pos;                               /* 0x30 */
} CameraMatrix;

typedef struct RibbonVertex {
    unsigned int uv;                        /* 0x00 */
    unsigned int color;                     /* 0x04 */
    VEC3 pos;                               /* 0x08 */
} RibbonVertex;

extern unsigned int g_LightningTree_material2;
extern unsigned char g_cam_HasBeenUpdated;
extern CameraMatrix g_cam_worldMat;

extern int rand(void);
extern float sqrtf(float x);
extern const DRAW_RenderContext *DRAW_GetRenderContext__Fb(int offscreen);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *mtx, const VEC3 *v);
extern unsigned int COLOR_Lerp__FUiUif(unsigned int from, unsigned int to, float t);
extern RibbonVertex *_DRAW_AllocateMesh__FiUiPC16DRAW_ExtMaterial(int count, unsigned int material, const void *ext);

static __inline__ float RandomRange(float min, float max)
{
    float range = max - min;

    return min + range * (rand() * (1.0f / 2147483648.0f));
}

static __inline__ float ToFloat(unsigned int value)
{
    return value / 255.0f;
}

static __inline__ float Alpha(unsigned int color)
{
    return ToFloat((color >> 24) & 0xFF);
}

static __inline__ void SetAlpha(unsigned int *color, unsigned int alpha)
{
    *color = (*color & 0xFFFFFF) | alpha << 24;
}

static __inline__ const CameraMatrix *GetCamera(void)
{
    return g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;
}

static __inline__ float InvSqrt(float x)
{
    return 1.0f / sqrtf(x);
}

/* Brings a value that has left a range back in at the other end. */
static __inline__ void Wrap(unsigned int *value, const unsigned int *low, const unsigned int *high)
{
    if (*value < *low)
        *value = *high - (*low - *value);
    else if (*value > *high)
        *value = *value - *high + *low;
}

#define PUT_VERT(vert, texel, tint, vx, vy, vz) \
    do { \
        RibbonVertex *put = (vert); \
        put->uv = (texel); \
        put->color = (tint); \
        put->pos.x = (vx); \
        put->pos.y = (vy); \
        put->pos.z = (vz); \
    } while (0)

/* A quad as a strip of its own: the first and last corners are doubled to join strips. */
#define PUT_QUAD(verts, tint, uvA, a, uvB, b, uvC, c, uvD, d) \
    do { \
        PUT_VERT(&(verts)[0], uvA, tint, x##a, y##a, z##a); \
        PUT_VERT(&(verts)[1], uvA, tint, x##a, y##a, z##a); \
        PUT_VERT(&(verts)[2], uvB, tint, x##b, y##b, z##b); \
        PUT_VERT(&(verts)[3], uvC, tint, x##c, y##c, z##c); \
        PUT_VERT(&(verts)[4], uvD, tint, x##d, y##d, z##d); \
        PUT_VERT(&(verts)[5], uvD, tint, x##d, y##d, z##d); \
    } while (0)

/* Moves the texture back; it repeats after 0x8000. */
static __inline__ void ScrollBack(unsigned int *offset, unsigned int step)
{
    unsigned int low = 0;
    unsigned int high = 0x8000;

    *offset -= step;
    Wrap(offset, &low, &high);
}

/* The corners of a piece of the ribbon, from (ex, ey, ez) to (sx, sy, sz): both ends are
 * widened at right angles to the piece and to the line of sight. Leaves through the label
 * when the camera looks along the piece. */
#define RIBBON_CORNERS(startWidth, endWidth, skip) \
    do { \
        float widthA, widthB; \
        float dx, dy, dz, vx, vy, vz; \
        float ax, ay, az, bx, by, bz; \
        float ax2, ay2, az2, bx2, by2, bz2; \
        float lenA, lenB, scale, scaleB; \
        widthA = (startWidth); \
        widthB = (endWidth); \
        dx = ex - cx; \
        dy = ey - cy; \
        dz = ez - cz; \
        ax = dy * tz - dz * ty; \
        ay = dz * tx - dx * tz; \
        az = dx * ty - dy * tx; \
        lenA = ax * ax + ay * ay + az * az; \
        if (lenA < 9.53674316e-07f) \
            goto skip; \
        vx = sx - cx; \
        vy = sy - cy; \
        vz = sz - cz; \
        bx = vy * tz - vz * ty; \
        by = vz * tx - vx * tz; \
        bz = vx * ty - vy * tx; \
        lenB = bx * bx + by * by + bz * bz; \
        if (lenB < 9.53674316e-07f) \
            goto skip; \
        scale = widthA * InvSqrt(lenA); \
        ax2 = ax * scale; \
        ay2 = ay * scale; \
        az2 = az * scale; \
        scaleB = widthB * InvSqrt(lenB); \
        bx2 = bx * scaleB; \
        by2 = by * scaleB; \
        bz2 = bz * scaleB; \
        x0 = ex - ax2; \
        y0 = ey - ay2; \
        z0 = ez - az2; \
        x1 = ex + ax2; \
        y1 = ey + ay2; \
        z1 = ez + az2; \
        x2 = sx - bx2; \
        y2 = sy - by2; \
        z2 = sz - bz2; \
        x3 = sx + bx2; \
        y3 = sy + by2; \
        z3 = sz + bz2; \
    } while (0)

static __inline__ RibbonVertex *Allocate(int count, unsigned int material)
{
    return _DRAW_AllocateMesh__FiUiPC16DRAW_ExtMaterial(count, material, 0);
}

void PostAnimCallback__13LightningTreeP4Moby(LightningTree *self, Moby *moby)
{
    VEC3 from[6];
    VEC3 to[6];
    unsigned int i, j, k;
    unsigned int count = 1;
    RibbonVertex *vertex;
    const CameraMatrix *view;
    float noiseX, noiseY, noiseZ;

    view = GetCamera();
    DRAW_GetRenderContext__Fb(0);
    rand();
    noiseX = rand();
    noiseY = rand();
    noiseZ = rand();
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&to[0], &self->config->matrix, &self->nodes[0].pos);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&from[0], &self->config->matrix, &self->nodes[self->nodes[0].parent].pos);
    for (k = 1; k < 6 && self->nodes[k].parent != -1;) {
        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&to[k], &self->config->matrix, &self->nodes[k].pos);
        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&from[k], &self->config->matrix, &self->nodes[self->nodes[k].parent].pos);
        count = k++;
    }
    for (j = 1; j < 6 && self->nodes[j].parent != -1; j++) {
        self->nodes[j].pos.x += (noiseX * (1.0f / 2147483648.0f) * 2.0f - 1.0f) * self->config->sideNoise;
        self->nodes[j].pos.y += (noiseY * (1.0f / 2147483648.0f) * 2.0f - 1.0f) * self->config->alongNoise;
        self->nodes[j].pos.z += (noiseZ * (1.0f / 2147483648.0f) * 2.0f - 1.0f) * self->config->sideNoise;
        noiseX = rand();
        noiseY = rand();
        noiseZ = rand();
    }
    vertex = Allocate(count * 6, g_LightningTree_material2);
    if (vertex == 0)
        return;
    for (i = 0; i < 6 && self->nodes[i].parent != -1; i++) {
        unsigned int color = self->nodes[i].color;
        float brightness = RandomRange(0.0f, 1.0f);
        float fromAlpha = Alpha(self->nodes[self->nodes[i].parent].color);
        float toAlpha = Alpha(self->nodes[i].color);
        const CameraMatrix *camera;
        float cx, cy, cz;
        float ex, ey, ez, sx, sy, sz;
        float tx, ty, tz;
        float x0, y0, z0, x1, y1, z1, x2, y2, z2, x3, y3, z3;
        unsigned int clear;
        unsigned int uv, uvA, uvB, uvATop, uvBTop;

        clear = color;
        SetAlpha(&clear, 0);
        color = COLOR_Lerp__FUiUif(clear, color, brightness);
        camera = GetCamera();
        cx = camera->pos.x;
        cy = camera->pos.y;
        cz = camera->pos.z;
        ex = from[i].x;
        ey = from[i].y;
        ez = from[i].z;
        sx = to[i].x;
        sy = to[i].y;
        sz = to[i].z;
        tx = sx - ex;
        ty = sy - ey;
        tz = sz - ez;
        RIBBON_CORNERS(self->config->width * fromAlpha, self->config->width * toAlpha, next);
        uv = self->texOffset;
        uvA = (uv & 0xFFFF) % self->texLength;
        uvB = ((uv + self->texLength) & 0xFFFF) % self->texLength;
        ScrollBack(&self->texOffset, 0x900);
        SetAlpha(&color, 0xFF);
        uvATop = uvA | self->texLength << 16;
        uvBTop = uvB | self->texLength << 16;
        PUT_QUAD(vertex, color, uvA, 0, uvATop, 1, uvB, 2, uvBTop, 3);
        vertex += 6;
    next: ;
    }
}
