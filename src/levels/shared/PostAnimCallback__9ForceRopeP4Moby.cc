/* PostAnimCallback__9ForceRopeP4Moby -- 972 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the rope of light as one upright card that rises from a bone, is as high as its config
 * says and turns with the camera, then moves the texture along the rope.
 * The strip has six vertices: the first and the last one are doubled to join it to its neighbours.
 *
 * As in the retail code, zero is added to the two texture coordinates of the first corner.
 */

struct VEC3 {
    union {
        struct {
            float x;
            float y;
            float z;
        };
        float m[3];
    };
};
struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));
struct Moby;

struct MATRIX4 {
    VEC4 row[4];
};

struct ForceRopeConfig {
    unsigned int color;                     /* 0x00 */
    float width;                            /* 0x04 */
    float height;                           /* 0x08 */
    unsigned int bone;                      /* 0x0C */
};

struct ForceRope {
    int field_00;                           /* 0x00 */
    int field_04;                           /* 0x04 */
    const void *vtable;                     /* 0x08 */
    const ForceRopeConfig *config;          /* 0x0C */
    float u;                                /* 0x10 */
    float v;                                /* 0x14 */
    Moby *moby;                             /* 0x18 */
};

struct DRAW_VertexUVColorPos {
    float u;                                /* 0x00 */
    float v;                                /* 0x04 */
    unsigned int color;                     /* 0x08 */
    VEC3 pos;                               /* 0x0C */
};

extern "C" {
extern MATRIX4 g_cam_worldMat;
extern unsigned int D_L01_003B2C84;

extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(Moby *moby, MATRIX4 *mtx, unsigned int bone, int flag, int t);
extern unsigned int DRAW_GetVertexBufferSpace__Fv(void);
extern DRAW_VertexUVColorPos *DRAW_GetVertexBuffer__Fv(void);
extern void DRAW_PushMesh__FiUii(int count, unsigned int material, int unused);
}

static __inline__ void AddTo(VEC3 *out, const VEC3 *v)
{
    out->x += v->x;
    out->y += v->y;
    out->z += v->z;
}

#define PUT_VERTEX(ptr, tu, tv, tint, p) \
    do { \
        DRAW_VertexUVColorPos *vert = (ptr); \
        vert->u = (tu); \
        vert->v = (tv); \
        vert->color = (tint); \
        vert->pos.x = (p).x; \
        vert->pos.y = (p).y; \
        vert->pos.z = (p).z; \
    } while (0)

/* Moves a texture coordinate on and keeps it between zero and one. */
static __inline__ void Scroll(float *t, float step)
{
    *t += step;
    if (*t < 0.0f) {
        *t += 1.0f;
    } else if (*t > 1.0f) {
        *t -= 1.0f;
    }
}

extern "C" void PostAnimCallback__9ForceRopeP4Moby(ForceRope *self, Moby *moby)
{
    MATRIX4 mtx;
    DRAW_VertexUVColorPos *vertex;
    float halfWidth, sideX, sideZ;
    float u0, v0, u1, v1;

    MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(moby, &mtx, self->config->bone, 1, 0);
    if (DRAW_GetVertexBufferSpace__Fv() < 6 * sizeof(DRAW_VertexUVColorPos)) {
        return;
    }
    vertex = DRAW_GetVertexBuffer__Fv();
    halfWidth = self->config->width * 0.5f;
    sideX = halfWidth * g_cam_worldMat.row[0].x;
    sideZ = halfWidth * g_cam_worldMat.row[0].z;
    u0 = self->u + 0.0f;
    v0 = self->v + 0.0f;
    u1 = self->u + 1.0f;
    v1 = self->v + 1.0f;
    {
        VEC3 bottomLeft = { sideX, 0.0f, sideZ };
        VEC3 bottomRight = { -sideX, 0.0f, -sideZ };
        VEC3 topLeft = { sideX, self->config->height, sideZ };
        VEC3 topRight = { -sideX, self->config->height, -sideZ };

        AddTo(&bottomLeft, (VEC3 *)&mtx.row[3]);
        AddTo(&bottomRight, (VEC3 *)&mtx.row[3]);
        AddTo(&topLeft, (VEC3 *)&mtx.row[3]);
        AddTo(&topRight, (VEC3 *)&mtx.row[3]);
        PUT_VERTEX(&vertex[0], u0, v0, self->config->color, bottomLeft);
        PUT_VERTEX(&vertex[1], u0, v0, self->config->color, bottomLeft);
        PUT_VERTEX(&vertex[2], u0, v1, self->config->color, bottomRight);
        PUT_VERTEX(&vertex[3], u1, v0, self->config->color, topLeft);
        PUT_VERTEX(&vertex[4], u1, v1, self->config->color, topRight);
        PUT_VERTEX(&vertex[5], u1, v1, self->config->color, topRight);
        DRAW_PushMesh__FiUii(6, D_L01_003B2C84, 0);
    }
    Scroll(&self->u, 0.1f);
}
