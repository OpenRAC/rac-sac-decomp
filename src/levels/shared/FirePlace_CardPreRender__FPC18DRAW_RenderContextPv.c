/* FirePlace_CardPreRender__FPC18DRAW_RenderContextPv -- 2484 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws every burning fireplace of the group: six rotated flame and glow
 * cards, then two randomly turned ground quads under the fire.
 */

typedef unsigned int u32;

typedef struct VEC3 {
    float x, y, z;
    float pad;
} VEC3;

typedef struct MATRIX4 {
    VEC3 right;
    VEC3 up;
    VEC3 fwd;
    VEC3 pos;
} MATRIX4;

typedef struct DRAW_RenderContext {
    char pad_00[0x60];
    VEC3 toCamera; /* 0x60 */
} DRAW_RenderContext;

typedef struct FirePlaceState {
    char pad_00[4];
    unsigned char hidden; /* 0x04 */
} FirePlaceState;

typedef struct FirePlaceCards {
    char pad_00[0xC];
    float left[3];  /* 0x0C */
    float right[3]; /* 0x18 */
} FirePlaceCards;

typedef struct FirePlaceMoby {
    MATRIX4 matrix;        /* 0x00 */
    char pad_40[0x14];
    FirePlaceState *state; /* 0x54 */
    FirePlaceCards *cards; /* 0x58 */
    char pad_5C[0x24];
} FirePlaceMoby;

typedef struct FirePlaceGroup {
    char pad_00[0xC];
    FirePlaceMoby *mobys; /* 0x0C */
    char pad_10[0x2C];
    int count;            /* 0x3C */
} FirePlaceGroup;

typedef struct FireVertex {
    float u, v;
    u32 color;
    float x, y, z;
} FireVertex;

typedef struct CardMaterial {
    unsigned int id;
} CardMaterial;

extern unsigned char D_L07_0025B20C;
extern unsigned int g_FirePlace_fireBaseMat;
extern CardMaterial D_L07_0025B204; /* glow cards */
extern CardMaterial D_L07_0025B208; /* flame cards */

extern int rand(void);
extern void *memset(void *dst, int value, u32 size);
extern u32 DRAW_GetVertexBufferSpace__Fv(void);
extern FireVertex *DRAW_GetVertexBuffer__Fv(void);
extern void DRAW_PushMesh__FiUii(int count, unsigned int material, int flags);
extern void VEC_rotateMatrix4AroundY__FP7MATRIX4f(MATRIX4 *m, float angle);
extern void DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUififfff(
    const DRAW_RenderContext *context, const VEC3 *pos, unsigned int material, float width, float height,
    unsigned int color, float angle, int index, float u0, float v0, float u1, float v1);

#define DEG(a) ((a) * 3.14159265f / 180.0f)

static __inline__ void Set(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void Add(VEC3 *v, const VEC3 *a)
{
    v->x += a->x;
    v->y += a->y;
    v->z += a->z;
}

static __inline__ void AddScaled(VEC3 *v, const VEC3 *a, float scale)
{
    v->x += a->x * scale;
    v->y += a->y * scale;
    v->z += a->z * scale;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static __inline__ float RandUnit(void)
{
    return rand() * (1.0f / 2147483648.0f);
}

static __inline__ float RandRange(float min, float max)
{
    return RandUnit() * (max - min) + min;
}

#define SET_CORNER(out, base, ahead, side, s, t)              \
    (out).x = (base).x + (ahead).x * (s) + (side).x * (t);    \
    (out).y = (base).y + (ahead).y * (s) + (side).y * (t);    \
    (out).z = (base).z + (ahead).z * (s) + (side).z * (t)

#define PUT_VERTEX(out, pos, s, t)  \
    do {                            \
        FireVertex *vtx = &(out);   \
        vtx->u = (s);               \
        vtx->v = (t);               \
        vtx->color = 0xFF0055AA;    \
        vtx->x = (pos).x;           \
        vtx->y = (pos).y;           \
        vtx->z = (pos).z;           \
    } while (0)

void FirePlace_CardPreRender__FPC18DRAW_RenderContextPv(const DRAW_RenderContext *context, void *data)
{
    FirePlaceGroup *group = (FirePlaceGroup *)data;
    FirePlaceMoby *moby;

    D_L07_0025B20C = 1;
    for (moby = group->mobys; moby != group->mobys + group->count; moby++) {
        FirePlaceCards *cards = moby->cards;

        if (!moby->state->hidden) {
            VEC3 pos;
            VEC3 lift;
            VEC3 up;
            VEC3 fwd;
            VEC3 right;
            VEC3 quad[6];
            FireVertex *vert;
            float size, angle;

            Copy(&pos, &moby->matrix.pos);
            Set(&lift, 0.0f, 0.36f, 0.0f);
            Add(&pos, &lift);
            AddScaled(&pos, &context->toCamera, 0.05f);
            size = 0.35f;
            angle = DEG(90.0f);

            DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUififfff(context, &pos, D_L07_0025B204.id, size, size, 0xB0303030, angle + DEG(10.0f), 0, cards->left[0], cards->right[0], 0.0f, 1.0f);
            DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUififfff(context, &pos, D_L07_0025B204.id, size, size, 0xB0303030, angle - DEG(10.0f), 0, cards->left[1], cards->right[1], 0.0f, 1.0f);
            DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUififfff(context, &pos, D_L07_0025B204.id, size, 0.25f, 0xB0303030, angle, 0, cards->left[2], cards->right[2], 0.0f, 1.0f);
            DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUififfff(context, &pos, D_L07_0025B208.id, size, 0.3f, 0xFF002299, angle + DEG(10.0f), 0, cards->left[1], cards->right[1], 0.0f, 1.0f);
            DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUififfff(context, &pos, D_L07_0025B208.id, size, 0.3f, 0xFF002299, angle - DEG(10.0f), 0, cards->left[0], cards->right[0], 0.0f, 1.0f);
            DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUififfff(context, &pos, D_L07_0025B208.id, size, 0.2f, 0xFF002299, angle, 0, cards->left[2], cards->right[2], 0.0f, 1.0f);

            if (DRAW_GetVertexBufferSpace__Fv() < 12 * sizeof(FireVertex)) {
                return;
            }
            vert = DRAW_GetVertexBuffer__Fv();

            Copy(&pos, &moby->matrix.pos);
            VEC_rotateMatrix4AroundY__FP7MATRIX4f(&moby->matrix, RandRange(-0.5f, 0.5f));
            Copy(&moby->matrix.pos, &pos);

            memset(&up, 0, sizeof(up));
            up.x += moby->matrix.up.x * 0.355f;
            up.y += moby->matrix.up.y * 0.355f;
            up.z += moby->matrix.up.z * 0.355f;
            memset(&fwd, 0, sizeof(fwd));
            fwd.x += moby->matrix.fwd.x * 0.355f;
            fwd.y += moby->matrix.fwd.y * 0.355f;
            fwd.z += moby->matrix.fwd.z * 0.355f;
            memset(&right, 0, sizeof(right));
            right.x += moby->matrix.right.x * 0.355f;
            right.y += moby->matrix.right.y * 0.355f;
            right.z += moby->matrix.right.z * 0.355f;
            AddScaled(&pos, &up, 0.1f);

            SET_CORNER(quad[1], pos, fwd, right, 1.0f, 1.0f);
            SET_CORNER(quad[2], pos, fwd, right, 1.0f, -1.0f);
            SET_CORNER(quad[3], pos, fwd, right, -1.0f, 1.0f);
            SET_CORNER(quad[4], pos, fwd, right, -1.0f, -1.0f);
            Copy(&quad[0], &quad[1]);
            Copy(&quad[5], &quad[4]);

            PUT_VERTEX(vert[0], quad[0], 1.0f, 1.0f);
            PUT_VERTEX(vert[1], quad[1], 1.0f, 1.0f);
            PUT_VERTEX(vert[2], quad[2], 1.0f, 0.0f);
            PUT_VERTEX(vert[3], quad[3], 0.0f, 1.0f);
            PUT_VERTEX(vert[4], quad[4], 0.0f, 0.0f);
            PUT_VERTEX(vert[5], quad[5], 0.0f, 0.0f);
            vert += 6;
            DRAW_PushMesh__FiUii(6, g_FirePlace_fireBaseMat, 0);

            Copy(&pos, &moby->matrix.pos);
            VEC_rotateMatrix4AroundY__FP7MATRIX4f(&moby->matrix, RandRange(-0.4f, 0.4f));
            Copy(&moby->matrix.pos, &pos);

            AddScaled(&pos, &up, 0.1f);
            Set(&fwd, 0.0f, 0.0f, 0.0f);
            fwd.x += moby->matrix.fwd.x * 0.284f;
            fwd.y += moby->matrix.fwd.y * 0.284f;
            fwd.z += moby->matrix.fwd.z * 0.284f;
            Set(&right, 0.0f, 0.0f, 0.0f);
            right.x += moby->matrix.right.x * 0.284f;
            right.y += moby->matrix.right.y * 0.284f;
            right.z += moby->matrix.right.z * 0.284f;

            SET_CORNER(quad[1], pos, fwd, right, 1.0f, 1.0f);
            SET_CORNER(quad[2], pos, fwd, right, 1.0f, -1.0f);
            SET_CORNER(quad[3], pos, fwd, right, -1.0f, 1.0f);
            SET_CORNER(quad[4], pos, fwd, right, -1.0f, -1.0f);
            Copy(&quad[0], &quad[1]);
            Copy(&quad[5], &quad[4]);

            PUT_VERTEX(vert[0], quad[0], 1.0f, 1.0f);
            PUT_VERTEX(vert[1], quad[1], 1.0f, 1.0f);
            PUT_VERTEX(vert[2], quad[2], 1.0f, 0.0f);
            PUT_VERTEX(vert[3], quad[3], 0.0f, 1.0f);
            PUT_VERTEX(vert[4], quad[4], 0.0f, 0.0f);
            PUT_VERTEX(vert[5], quad[5], 0.0f, 0.0f);
            DRAW_PushMesh__FiUii(6, g_FirePlace_fireBaseMat, 0);
        }
    }
}
