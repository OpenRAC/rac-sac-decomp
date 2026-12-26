/* GBElectrode_DrawElectricity__FPC18DRAW_RenderContextPv -- 1004 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the arc of a charged electrode: a small upright quad that turns about the vertical
 * axis to face the camera and reaches a tenth of a unit to each side of the electrode. The
 * texture scrolls along the arc and is flipped at random one frame in ten. The colour rises
 * from zero to full white with the charge, and is full white once the electrode is on.
 * Nothing is drawn when the camera is right above or below the electrode.
 *
 * The retail code also multiplies the direction from the camera to the electrode by the zero
 * components of the vertical axis when it builds the sides of the quad. It works out the
 * side, its length and the test of that length again for the bottom edge, although they are
 * the same as for the top edge.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

/* The view of the frame: the projection matrix, then the camera matrix. */
typedef struct DRAW_RenderContext {
    float projection[4][4];                 /* 0x00 */
    struct { VEC3 xyz; float w; } view[4];  /* 0x40 */
} DRAW_RenderContext;

typedef struct ElectrodeState {
    char pad_00[0x18];
    int scroll;                             /* 0x18 */
} ElectrodeState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[9];
    unsigned char mode;                     /* 0x45 */
    char pad_46[0x12];
    ElectrodeState *state;                  /* 0x58 */
    char pad_5C[0x14];
    float charge;                           /* 0x70 */
} Moby;

typedef struct DRAW_Vertex {
    unsigned int uv;                        /* 0x00 */
    unsigned int color;                     /* 0x04 */
    float x, y, z;                          /* 0x08 */
} DRAW_Vertex;

extern int D_L28_002B3440;
extern int rand(void);
extern float sqrtf(float x);
extern unsigned int MU_LerpColor__FUiUif(unsigned int a, unsigned int b, float t);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern DRAW_Vertex *_DRAW_AllocateMesh__FiUiPC16DRAW_ExtMaterial(int count, unsigned int material, const void *ext);

static __inline__ float InvSqrt(float x)
{
    return 1.0f / sqrtf(x);
}

static __inline__ int Random(int range)
{
    return rand() % range;
}

#define PACK_UV(u, v) ((v) | ((u) << 16))

#define PUT_VERT(vert, texel, tint, vx, vy, vz) \
    do { \
        DRAW_Vertex *put = (vert); \
        put->uv = (texel); \
        put->color = (tint); \
        put->x = (vx); \
        put->y = (vy); \
        put->z = (vz); \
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

void GBElectrode_DrawElectricity__FPC18DRAW_RenderContextPv(const DRAW_RenderContext *context, void *arg)
{
    Moby *self = arg;
    ElectrodeState *state = self->state;
    const VEC3 *eye;
    int u0 = 0x4000;
    int u1 = 0;
    float x, y, z;
    float yTop, yBottom;
    unsigned int uvA, uvB, uvC, uvD;
    unsigned int material, color;
    float dx, dy, dz;
    float ax, ay, az, bx, by, bz;
    float ax2, ay2, az2, bx2, by2, bz2;
    float lenA, lenB, scale, scaleB;
    float x0, y0, z0, x1, y1, z1, x2, y2, z2, x3, y3, z3;
    DRAW_Vertex *mesh;
    unsigned long period = 0x8000;          /* the length of the texture along the arc */

    if (Random(100) < 10) {
        u0 = 0;
        u1 = 0x4000;
    }
    x = self->pos.x;
    y = self->pos.y;
    z = self->pos.z;
    if ((state->scroll += 4000) > period)
        state->scroll -= period;
    uvA = PACK_UV(u1, state->scroll);
    uvB = PACK_UV(u0, state->scroll);
    uvC = PACK_UV(u1, state->scroll + period);
    uvD = PACK_UV(u0, state->scroll + period);
    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x10, D_L28_002B3440, 0, 1, 1, 0, 1, 3, 6, 0);
    if (self->mode == 1)
        color = 0xFFFFFFFF;
    else
        color = MU_LerpColor__FUiUif(0, 0xFFFFFFFF, self->charge);
    eye = &context->view[3].xyz;
    do {
        yTop = y + 1.489f;
        yBottom = y + 1.252f;
        dx = x - eye->x;
        dy = yTop - eye->y;
        dz = z - eye->z;
        ax = dy * 0.0f - dz;
        ay = dz * 0.0f - dx * 0.0f;
        az = dx - dy * 0.0f;
        lenA = ax * ax + ay * ay + az * az;
        if (lenA < 9.5367431640625e-07f)
            return;
        dy = yBottom - eye->y;
        bx = dy * 0.0f - dz;
        bz = dx - dy * 0.0f;
        lenB = bx * bx + ay * ay + bz * bz;
        if (lenB < 9.5367431640625e-07f)
            return;
        scale = InvSqrt(lenA) * 0.1f;
        ax2 = ax * scale;
        ay2 = ay * scale;
        az2 = az * scale;
        scaleB = InvSqrt(lenB) * 0.1f;
        bx2 = bx * scaleB;
        by2 = ay * scaleB;
        bz2 = bz * scaleB;
        x0 = x - ax2;
        y0 = yTop - ay2;
        z0 = z - az2;
        x1 = x + ax2;
        y1 = yTop + ay2;
        z1 = z + az2;
        x2 = x - bx2;
        y2 = yBottom - by2;
        z2 = z - bz2;
        x3 = x + bx2;
        y3 = yBottom + by2;
        z3 = z + bz2;
    } while (0);
    mesh = _DRAW_AllocateMesh__FiUiPC16DRAW_ExtMaterial(6, material, 0);
    if (mesh) {
        PUT_QUAD(mesh, color, uvA, 0, uvB, 1, uvC, 2, uvD, 3);
    }
}
