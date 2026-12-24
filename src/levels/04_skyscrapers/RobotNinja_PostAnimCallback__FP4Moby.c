/* RobotNinja_PostAnimCallback__FP4Moby -- 1184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Forwards the callback to the states and effects, then draws a flickering, scrolling
 * electric strip between two bones.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right; /* 0x00 */
    VEC4 up; /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos; /* 0x30 */
} MATRIX4;

typedef struct StateMachine {
    char pad_00[0x4];
} StateMachine;

typedef struct EffectCallbackManager {
    char pad_00[0x4];
} EffectCallbackManager;

typedef struct RobotNinjaState {
    char pad_000[0x20];
    StateMachine machine; /* 0x020 */
    char pad_024[0x2A8];
    unsigned int scroll; /* 0x2CC */
    char pad_2D0[0x4];
    EffectCallbackManager effects; /* 0x2D4 */
} RobotNinjaState;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    char pad_40[0x18];
    RobotNinjaState *state; /* 0x58 */
} Moby;

typedef struct ScreenVert {
    unsigned int uv; /* 0x00 */
    unsigned int color; /* 0x04 */
    VEC3 pos; /* 0x08 */
} ScreenVert;

extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern int D_L04_00345FC0;

extern float sqrtf(float x);
extern int rand(void);
extern void PostAnimCallback__12StateMachineP4Moby(StateMachine *self, Moby *moby);
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(EffectCallbackManager *self, Moby *moby);
extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(const Moby *moby, MATRIX4 *out, unsigned int bone, int flag, int arg);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern ScreenVert *_DRAW_AllocateMesh__FiUiPC16DRAW_ExtMaterial(int count, unsigned int material, const void *ext);

static __inline__ const MATRIX4 *GetCameraMatrix(void)
{
    return g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;
}

static __inline__ void AddScaled(VEC3 *out, const VEC4 *base, const VEC4 *axis, float scale)
{
    out->x = base->x + axis->x * scale;
    out->y = base->y + axis->y * scale;
    out->z = base->z + axis->z * scale;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *in, float scale)
{
    out->x = in->x * scale;
    out->y = in->y * scale;
    out->z = in->z * scale;
}

static __inline__ void Negate(VEC3 *out, const VEC3 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC3 *v)
{
    float len2;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.5367431640625e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

static __inline__ int RandomInt(int count)
{
    return rand() % count;
}

#define PACK_UV(u, v) ((v) | ((u) << 16))

#define PUT_VERT(vert, texel, position)  \
    do {                                 \
        ScreenVert *put = (vert);        \
        put->uv = (texel);               \
        put->color = 0xFFFFFFFF;         \
        put->pos.x = (position).x;       \
        put->pos.y = (position).y;       \
        put->pos.z = (position).z;       \
    } while (0)

/* A quad as a strip of its own: the first and last corners are doubled to join strips. */
#define PUT_QUAD(verts, uvA, a, uvB, b, uvC, c, uvD, d) \
    do {                                                \
        PUT_VERT(&(verts)[0], uvA, a);                  \
        PUT_VERT(&(verts)[1], uvA, a);                  \
        PUT_VERT(&(verts)[2], uvB, b);                  \
        PUT_VERT(&(verts)[3], uvC, c);                  \
        PUT_VERT(&(verts)[4], uvD, d);                  \
        PUT_VERT(&(verts)[5], uvD, d);                  \
    } while (0)

void RobotNinja_PostAnimCallback__FP4Moby(Moby *self)
{
    RobotNinjaState *state = self->state;
    const MATRIX4 *camera;

    PostAnimCallback__12StateMachineP4Moby(&state->machine, self);
    PostAnimCallback__21EffectCallbackManagerP4Moby(&state->effects, self);

    state->scroll += 4000;
    if (state->scroll > 0x8000) {
        state->scroll -= 0x8000;
    }

    camera = GetCameraMatrix();
    if (camera != 0) {
        MATRIX4 startBone;
        MATRIX4 endBone;
        VEC3 start;
        VEC3 end;
        int startU = 0x4000;
        int endU = 0;
        unsigned int uv0;
        unsigned int uv1;
        unsigned int uv2;
        unsigned int uv3;
        unsigned int material;
        ScreenVert *verts;

        MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(self, &startBone, 25, 1, 0);
        AddScaled(&start, &startBone.pos, &startBone.right, 0.07f);
        MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(self, &endBone, 26, 1, 0);
        AddScaled(&end, &endBone.pos, &endBone.right, 0.07f);

        if (RandomInt(100) < 10) {
            startU = 0;
            endU = 0x4000;
        }
        uv2 = PACK_UV(endU, state->scroll);
        uv0 = PACK_UV(startU, state->scroll);
        uv3 = PACK_UV(endU, state->scroll + 0x8000);
        uv1 = PACK_UV(startU, state->scroll + 0x8000);

        material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            16, D_L04_00345FC0, 0, 1, 1, 0, 1, 3, 6, 0);
        verts = _DRAW_AllocateMesh__FiUiPC16DRAW_ExtMaterial(6, material, 0);
        if (verts != 0) {
            VEC3 corner0;
            VEC3 corner1;
            VEC3 corner2;
            VEC3 corner3;
            VEC3 side;
            VEC3 direction;
            VEC3 opposite;

            Subtract(&direction, &end, &start);
            Normalize(&direction);
            Cross(&side, (const VEC3 *)&camera->forward, &direction);
            Scale(&side, &side, 0.05f);
            Negate(&opposite, &side);
            Add(&corner0, &start, &side);
            Add(&corner1, &end, &side);
            Add(&corner2, &start, &opposite);
            Add(&corner3, &end, &opposite);

            PUT_QUAD(verts, uv0, corner0, uv1, corner1, uv2, corner2, uv3, corner3);
        }
    }
}
