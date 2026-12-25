/* func_L05_0DD5D0 -- 1420 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the particles that fly along the line between two points: each one
 * follows its own cubic curve and is drawn as a sprite projected on the screen.
 */

typedef struct { float x, y; } VEC2;
typedef struct { float x, y, z; } VEC3;
typedef struct { VEC3 row[4]; } MATRIX43;
typedef struct { float axis[2][4]; } Cubic2D;

/* The view of the frame: the projection matrix, then the culling limits. */
typedef struct DRAW_RenderContext {
    float m[4][4];                          /* 0x00 */
    char pad_40[0x80];
    float centerX;                          /* 0xC0 */
    float centerY;                          /* 0xC4 */
    float centerZ;                          /* 0xC8 */
    float limitX;                           /* 0xCC */
    float limitY;                           /* 0xD0 */
    float scaleX;                           /* 0xD4 */
    float scaleY;                           /* 0xD8 */
} DRAW_RenderContext;

typedef struct SPRITE_Vertex {
    unsigned int uv;                        /* 0x00 */
    unsigned int color;                     /* 0x04 */
    short x, y, z;                          /* 0x08 */
} SPRITE_Vertex;

typedef struct CurveParticle {
    Cubic2D curve;                          /* 0x00 */
    float time;                             /* 0x20 */
    float unk_24;
    float size;                             /* 0x28 */
    float sideX, sideY;                     /* 0x2C */
    char pad_34[8];
} CurveParticle;

typedef struct CurveBlock {
    struct CurveBlock *next;                /* 0x00 */
    char pad_04[8];
    CurveParticle *parts;                   /* 0x0C */
    int count;                              /* 0x10 */
} CurveBlock;

typedef struct CurveConfig {
    int texture;                            /* 0x00 */
    char pad_04[0xC];
    unsigned int color;                     /* 0x10 */
} CurveConfig;

typedef struct CurveSystem {
    char pad_00[8];
    CurveBlock *blocks;                     /* 0x08 */
    char pad_0C[0x10];
    const CurveConfig *config;              /* 0x1C */
    unsigned int material;                  /* 0x20 */
    VEC3 start;                             /* 0x24 */
    VEC3 end;                               /* 0x30 */
} CurveSystem;

extern int g_ParticleTextureHandles[];
extern const VEC3 G_UpVector;
extern float sqrtf(float x);
extern float fabsf(float x);
extern void DRAW_GetTextureSize__FPiT0i(int *width, int *height, int texture);
extern void DRAW_AlignVertexBuffer__F15DRAW_VertFormat(int format);
extern SPRITE_Vertex *DRAW_GetVertexBuffer__Fv(void);
extern unsigned int DRAW_GetVertexBufferSpace__Fv(void);
extern int DRAW_IsMaterialLorez__FUi(unsigned int material);
extern const DRAW_RenderContext *DRAW_GetRenderContext__Fb(int offscreen);
extern void DRAW_PushMesh__FiUii(int count, unsigned int material, int flags);
extern void MU_EvaluateCubic__FP4VEC2PC7Cubic2Df(VEC2 *out, const Cubic2D *curve, float t);
extern void VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(VEC3 *out, const MATRIX43 *m, const VEC3 *v);

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC3 *v)
{
    float scale = 1.0f / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);

    v->x = scale * v->x;
    v->y = scale * v->y;
    v->z = scale * v->z;
}

static __inline__ void SetVertex(SPRITE_Vertex *vertex, unsigned int uv, unsigned int color, int x, int y, int z)
{
    do {
        vertex->uv = uv;
        vertex->x = x;
        vertex->y = y;
        vertex->z = z;
        vertex->color = color;
    } while (0);
}

/* Projects a sprite on the screen and writes its two corners;
   jumps to the label when it is behind the camera or off the screen. */
#define DRAW_SPRITE(px, py, pz, size, hidden) \
    do { \
        x = px * m00 + py * m10 + pz * m20 + m30; \
        y = px * m01 + py * m11 + pz * m21 + m31; \
        z = px * m02 + py * m12 + pz * m22 + m32; \
        w = px * m03 + py * m13 + pz * m23 + m33; \
        if (w < 0.1f) { \
            goto hidden; \
        } \
        inv = 1.0f / w; \
        screenX = x * inv; \
        screenY = y * inv; \
        screenZ = z * inv; \
        scale = size * inv; \
        sizeX = scaleX * scale; \
        sizeY = scaleY * scale; \
        left = (int)(centerX + screenX - sizeX); \
        top = (int)(centerY + screenY - sizeY); \
        right = (int)(centerX + screenX + sizeX); \
        bottom = (int)(centerY + screenY + sizeY); \
        depth = (int)(centerZ + screenZ); \
        extentX = fabsf(screenX) - sizeX; \
        extentY = fabsf(screenY) - sizeY; \
        if (extentX > limitX || extentY > limitY) { \
            goto hidden; \
        } \
        SetVertex(&next[0], 0, color, left, top, depth); \
        SetVertex(&next[1], uv, color, right, bottom, depth); \
        next += 2; \
    } while (0)

void func_L05_0DD5D0(CurveSystem *self)
{
    MATRIX43 matrix;
    int width, height;
    unsigned int uv, color;
    SPRITE_Vertex *next;
    SPRITE_Vertex *last;
    const DRAW_RenderContext *view;
    CurveBlock *block;
    int count;

    color = self->config->color;
    DRAW_GetTextureSize__FPiT0i(&width, &height, g_ParticleTextureHandles[self->config->texture]);
    uv = width | (height << 16);
    DRAW_AlignVertexBuffer__F15DRAW_VertFormat(10);
    next = DRAW_GetVertexBuffer__Fv();
    last = next + DRAW_GetVertexBufferSpace__Fv() / sizeof(SPRITE_Vertex);
    view = DRAW_GetRenderContext__Fb(DRAW_IsMaterialLorez__FUi(self->material));
    {
        float centerX = view->centerX, centerY = view->centerY, centerZ = view->centerZ;
        float limitX = view->limitX, limitY = view->limitY;
        float scaleX = view->scaleX, scaleY = view->scaleY;
        float m00 = view->m[0][0], m01 = view->m[0][1], m02 = view->m[0][2], m03 = view->m[0][3];
        float m10 = view->m[1][0], m11 = view->m[1][1], m12 = view->m[1][2], m13 = view->m[1][3];
        float m20 = view->m[2][0], m21 = view->m[2][1], m22 = view->m[2][2], m23 = view->m[2][3];
        float m30 = view->m[3][0], m31 = view->m[3][1], m32 = view->m[3][2], m33 = view->m[3][3];

        Subtract(&matrix.row[2], &self->end, &self->start);
        Cross(&matrix.row[0], &G_UpVector, &matrix.row[2]);
        Normalize(&matrix.row[0]);
        Cross(&matrix.row[1], &matrix.row[2], &matrix.row[0]);
        Normalize(&matrix.row[1]);
        Copy(&matrix.row[3], &self->start);
        for (block = self->blocks; block != 0; block = block->next) {
            CurveParticle *p = block->parts;
            CurveParticle *end = p + block->count;

            do {
                VEC3 world;
                VEC2 point;
                VEC3 local;
                float size;
                float x, y, z, w, inv, scale, sizeX, sizeY, screenX, screenY, screenZ, extentX, extentY;
                int left, top, right, bottom, depth;

                if (last - next < 2) {
                    goto done;
                }
                size = p->size;
                MU_EvaluateCubic__FP4VEC2PC7Cubic2Df(&point, &p->curve, p->time);
                local.x = p->sideX * point.x;
                local.y = p->sideY * point.x;
                local.z = point.y;
                VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&world, &matrix, &local);
                DRAW_SPRITE(world.x, world.y, world.z, size, skip);
            skip:
                p++;
            } while (p != end);
        }
    }
done:
    count = next - DRAW_GetVertexBuffer__Fv();
    if (count != 0) {
        DRAW_PushMesh__FiUii(count, self->material, 0);
    }
}
