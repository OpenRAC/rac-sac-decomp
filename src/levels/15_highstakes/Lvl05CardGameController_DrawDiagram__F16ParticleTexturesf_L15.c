/* Lvl05CardGameController_DrawDiagram__F16ParticleTexturesf -- 3332 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the diagram that floats over the card table: a glowing panel, its frame, the
 * flickering picture on it and a scan line whose height follows the given position.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Vertex {
    float u;           /* 0x00 */
    float v;           /* 0x04 */
    unsigned int color; /* 0x08 */
    float x;           /* 0x0C */
    float y;           /* 0x10 */
    float z;           /* 0x14 */
} Vertex;

typedef float Axis[4];

typedef struct CardGameVars {
    char pad_000[0x16C];
    VEC3 diagramPos; /* 0x16C */
} CardGameVars;

typedef struct Moby {
    Axis axes[3];       /* 0x00 */
    char pad_30[0x28];
    CardGameVars *vars; /* 0x58 */
} Moby;

extern int g_ParticleTextureHandles[];
extern Moby *D_L15_0025A1F4;
extern unsigned int D_L15_0039C2E0;
extern unsigned int D_L15_0039C2E4;
extern unsigned int D_L15_0039C2E8;
extern unsigned int D_L15_0039C2EC;

extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
extern unsigned int DRAW_GetVertexBufferSpace__Fv(void);
extern Vertex *DRAW_GetVertexBuffer__Fv(void);
extern void DRAW_PushMesh__FiUii(int numVerts, unsigned int material, int numIndices);
extern unsigned int COLOR_Lerp__FUiUif(unsigned int from, unsigned int to, float t);
extern int rand(void);

#define RAND_UNIT() ((float)rand() * (1.0f / 2147483648.0f))

static __inline__ float RandRange(float min, float max)
{
    return min + RAND_UNIT() * (max - min);
}

#define PUT_VERTEX(vert, tu, tv, col, point) \
    do {                                     \
        Vertex *out = (vert);                \
        out->u = (tu);                       \
        out->v = (tv);                       \
        out->color = (col);                  \
        out->x = (point).x;                  \
        out->y = (point).y;                  \
        out->z = (point).z;                  \
    } while (0)

static __inline__ void VecLoad(VEC3 *out, const float *in)
{
    out->x = in[0];
    out->y = in[1];
    out->z = in[2];
}

/* out = a + b * s */
static __inline__ void VecAddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

/* out = a - b * s */
static __inline__ void VecSubScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x - b->x * s;
    out->y = a->y - b->y * s;
    out->z = a->z - b->z * s;
}

void Lvl05CardGameController_DrawDiagram__F16ParticleTexturesf(int texture, float height)
{
    Moby *moby = D_L15_0025A1F4;
    CardGameVars *vars = moby->vars;
    VEC3 right;
    VEC3 up;
    VEC3 a;
    VEC3 b;
    VEC3 c;
    VEC3 d;
    VEC3 center;
    Vertex *verts;
    unsigned int color1;
    unsigned int color2;
    float u;
    float v;
    float midU;
    float midV;
    float endU;
    float endV;
    float lineV;

    D_L15_0039C2E0 = DRAW_SetMaterialTexHandle__FUii(D_L15_0039C2E0, g_ParticleTextureHandles[texture]);
    D_L15_0039C2E4 = DRAW_SetMaterialTexHandle__FUii(D_L15_0039C2E4, g_ParticleTextureHandles[texture]);
    VecLoad(&right, moby->axes[0]);
    VecLoad(&up, moby->axes[1]);
    u = RandRange(-0.002f, 0.002f);
    v = RandRange(-0.002f, 0.002f);
    if (DRAW_GetVertexBufferSpace__Fv() < 34 * sizeof(Vertex))
        return;
    verts = DRAW_GetVertexBuffer__Fv();

    /* the panel */
    color1 = 0xFF550099;
    color2 = 0x99550000;
    VecAddScaled(&center, &vars->diagramPos, (VEC3 *)moby->axes[2], -0.1f);
    VecAddScaled(&a, &center, &up, 0.25f);
    VecSubScaled(&a, &a, &right, 0.25f);
    VecSubScaled(&c, &center, &up, 0.25f);
    VecSubScaled(&c, &c, &right, 0.25f);
    VecAddScaled(&b, &a, &right, 0.5f);
    VecAddScaled(&d, &c, &right, 0.5f);
    PUT_VERTEX(&verts[0], 0.0f, 0.0f, color1, vars->diagramPos);
    PUT_VERTEX(&verts[1], 0.0f, 0.0f, color1, vars->diagramPos);
    PUT_VERTEX(&verts[2], 0.0f, 0.0f, color2, a);
    PUT_VERTEX(&verts[3], 0.0f, 0.0f, color2, b);
    PUT_VERTEX(&verts[4], 0.0f, 0.0f, color2, d);
    PUT_VERTEX(&verts[5], 0.0f, 0.0f, color2, c);
    PUT_VERTEX(&verts[6], 0.0f, 0.0f, color2, a);
    PUT_VERTEX(&verts[7], 0.0f, 0.0f, color2, a);
    verts += 8;
    DRAW_PushMesh__FiUii(8, D_L15_0039C2E8, 8);

    /* the frame, fading outwards */
    color1 = 0x99550000;
    color2 = 0x00550000;
    VecAddScaled(&a, &center, &up, 0.25f);
    VecSubScaled(&a, &a, &right, 0.25f);
    VecAddScaled(&c, &center, &up, 0.25f);
    VecAddScaled(&c, &c, &right, 0.25f);
    VecAddScaled(&b, &a, &up, 0.2f);
    VecSubScaled(&b, &b, &right, 0.2f);
    VecAddScaled(&d, &c, &up, 0.2f);
    VecAddScaled(&d, &d, &right, 0.2f);
    PUT_VERTEX(&verts[0], 0.0f, 0.0f, color1, a);
    PUT_VERTEX(&verts[1], 0.0f, 0.0f, color1, a);
    PUT_VERTEX(&verts[2], 0.0f, 0.0f, color2, b);
    PUT_VERTEX(&verts[3], 0.0f, 0.0f, color1, c);
    PUT_VERTEX(&verts[4], 0.0f, 0.0f, color2, d);
    VecSubScaled(&a, &center, &up, 0.25f);
    VecAddScaled(&a, &a, &right, 0.25f);
    VecSubScaled(&b, &a, &up, 0.2f);
    VecAddScaled(&b, &b, &right, 0.2f);
    PUT_VERTEX(&verts[5], 0.0f, 0.0f, color1, a);
    PUT_VERTEX(&verts[6], 0.0f, 0.0f, color2, b);
    VecSubScaled(&a, &center, &up, 0.25f);
    VecSubScaled(&a, &a, &right, 0.25f);
    VecSubScaled(&b, &a, &up, 0.2f);
    VecSubScaled(&b, &b, &right, 0.2f);
    PUT_VERTEX(&verts[7], 0.0f, 0.0f, color1, a);
    PUT_VERTEX(&verts[8], 0.0f, 0.0f, color2, b);
    VecAddScaled(&a, &center, &up, 0.25f);
    VecSubScaled(&a, &a, &right, 0.25f);
    VecAddScaled(&b, &a, &up, 0.2f);
    VecSubScaled(&b, &b, &right, 0.2f);
    PUT_VERTEX(&verts[9], 0.0f, 0.0f, color1, a);
    PUT_VERTEX(&verts[10], 0.0f, 0.0f, color2, b);
    PUT_VERTEX(&verts[11], 0.0f, 0.0f, color2, b);
    verts += 12;
    DRAW_PushMesh__FiUii(12, D_L15_0039C2EC, 12);

    /* the flickering picture */
    midU = u + 0.5f;
    midV = v + 0.5f;
    endU = u + 1.0f;
    endV = v + 1.0f;
    VecAddScaled(&a, &vars->diagramPos, &up, 0.25f);
    VecSubScaled(&c, &vars->diagramPos, &up, 0.25f);
    VecSubScaled(&a, &a, &right, 0.25f);
    VecSubScaled(&c, &c, &right, 0.25f);
    VecAddScaled(&b, &a, &right, 0.5f);
    VecAddScaled(&d, &c, &right, 0.5f);
    color1 = COLOR_Lerp__FUiUif(0xFF00FFFF, 0xBB00FFFF, RAND_UNIT());
    PUT_VERTEX(&verts[0], midU, midV, color1, vars->diagramPos);
    PUT_VERTEX(&verts[1], midU, midV, color1, vars->diagramPos);
    PUT_VERTEX(&verts[2], u, v, color1, a);
    PUT_VERTEX(&verts[3], endU, v, color1, b);
    PUT_VERTEX(&verts[4], endU, endV, color1, d);
    PUT_VERTEX(&verts[5], u, endV, color1, c);
    PUT_VERTEX(&verts[6], u, v, color1, a);
    PUT_VERTEX(&verts[7], u, v, color1, a);
    verts += 8;
    DRAW_PushMesh__FiUii(8, D_L15_0039C2E0, 8);

    /* the scan line */
    color1 = 0xFF33DDFF;
    lineV = v + height;
    VecAddScaled(&a, &vars->diagramPos, &up, (0.5f - height) * 0.5f);
    VecSubScaled(&c, &a, &up, 0.015f);
    VecSubScaled(&a, &a, &right, 0.25f);
    VecSubScaled(&c, &c, &right, 0.25f);
    VecAddScaled(&b, &a, &right, 0.5f);
    VecAddScaled(&d, &c, &right, 0.5f);
    PUT_VERTEX(&verts[0], u, lineV, color1, a);
    PUT_VERTEX(&verts[1], endU, lineV, color1, b);
    PUT_VERTEX(&verts[2], endU, lineV, color1, d);
    PUT_VERTEX(&verts[3], u, lineV, color1, c);
    PUT_VERTEX(&verts[4], u, lineV, color1, a);
    PUT_VERTEX(&verts[5], u, lineV, color1, a);
    DRAW_PushMesh__FiUii(6, D_L15_0039C2E0, 6);
}
