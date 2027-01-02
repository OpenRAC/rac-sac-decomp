/* DoSmoke__14AcidFoodSplash -- 1736 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws the five smoke puffs of the splash as camera-facing quads, fades each
 * one in and out, and starts a finished puff again at a random place.
 * The retail code tests twice whether the camera was updated and adds zero to the
 * near texture coordinate; both are kept.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX4 {
    float m[4][4];
} MATRIX4;

typedef struct Vertex {
    float u, v;                     /* 0x00 */
    unsigned int color;             /* 0x08 */
    VEC3 pos;                       /* 0x0C */
} Vertex;

typedef struct AcidFoodSplash {
    char pad_00[0x14];
    float radius;                   /* 0x14 */
    char pad_18[0x14];
    VEC3 up;                        /* 0x2C */
    char pad_38[0x14];
    VEC3 pos;                       /* 0x4C */
    char pad_58[0x24];
    float scroll;                   /* 0x7C */
    VEC3 puffs[5];                  /* 0x80 */
    unsigned int colors[5];         /* 0xBC */
} AcidFoodSplash;

extern unsigned char g_cam_HasBeenUpdated;
extern const MATRIX4 g_cam_worldMat;
extern const MATRIX4 g_identityMatrix;
extern const float D_L03_002E5E2C;
extern unsigned int D_L03_00296AA4;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern void *DRAW_GetVertexBuffer__Fv(void);
extern unsigned int DRAW_GetVertexBufferSpace__Fv(void);
extern void DRAW_PushMesh__FiUii(int count, unsigned int material, int flags);

static __inline__ const MATRIX4 *GetCameraMatrix(void)
{
    if (g_cam_HasBeenUpdated)
        return &g_cam_worldMat;
    return 0;
}

static __inline__ void Wrap(float *value, const float *low, const float *high)
{
    if (*value < *low)
        *value = *high - (*low - *value);
    else if (*value > *high)
        *value = *value - *high + *low;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *in, float scale)
{
    out->x = in->x * scale;
    out->y = in->y * scale;
    out->z = in->z * scale;
}

static __inline__ void RandomDirection(VEC3 *out)
{
    float angle;
    float cosine;
    float sine;
    float ring;

    out->z = (float)rand() * 9.31322575e-10f - 1.0f;
    angle = (float)rand() * 2.92583624e-09f - 3.14159274f;
    cosine = cosf(angle);
    sine = sqrtf(1.0f - cosine * cosine);
    if (angle < 0.0f)
        sine = -sine;
    ring = sqrtf(1.0f - out->z * out->z);
    out->x = cosine * ring;
    out->y = sine * ring;
}

static __inline__ float RandomRange(float low, float span)
{
    return (float)rand() * 4.65661287e-10f * span + low;
}

static __inline__ void SetLength(VEC3 *v, float length)
{
    float scale = length / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);

    v->x = scale * v->x;
    v->y = scale * v->y;
    v->z = scale * v->z;
}

static __inline__ void AddTo(VEC3 *v, const VEC3 *offset)
{
    v->x += offset->x;
    v->y += offset->y;
    v->z += offset->z;
}

#define PUT(vtx, tu, tv, tint, corner) \
    do { \
        Vertex *vertex = (vtx); \
        vertex->u = (tu); \
        vertex->color = (tint); \
        vertex->v = (tv); \
        vertex->pos.x = (corner).x; \
        vertex->pos.y = (corner).y; \
        vertex->pos.z = (corner).z; \
    } while (0)

void DoSmoke__14AcidFoodSplash(AcidFoodSplash *self)
{
    Vertex *out = DRAW_GetVertexBuffer__Fv();
    const MATRIX4 *camera;
    int i;

    camera = GetCameraMatrix() ? GetCameraMatrix() : &g_identityMatrix;
    self->scroll += -0.9f * (1.0f / 50.0f);
    {
        const float low = 0.0f;
        const float high = 5.0f;

        Wrap(&self->scroll, &low, &high);
    }
    if (DRAW_GetVertexBufferSpace__Fv() >= 5 * 6 * sizeof(Vertex)) {
        for (i = 0; i < 5; i++) {
            VEC3 right;
            VEC3 up;
            VEC3 center;
            VEC3 a, b, c, d;
            float u;
            float uFar;
            float uNear;
            unsigned int color;
            unsigned int clear;

            Scale(&right, (const VEC3 *)camera->m[0], 1.2f);
            Scale(&up, &self->up, 0.75f);
            Copy(&center, &self->puffs[i]);
            center.y += D_L03_002E5E2C * 0.5f;
            a.x = center.x + up.x + right.x * 0.5f;
            a.y = center.y + up.y + right.y * 0.5f;
            a.z = center.z + up.z + right.z * 0.5f;
            b.x = center.x - up.x + right.x;
            b.y = center.y - up.y + right.y;
            b.z = center.z - up.z + right.z;
            c.x = a.x - right.x;
            c.y = a.y - right.y;
            c.z = a.z - right.z;
            d.x = b.x - right.x * 2.0f;
            d.y = b.y - right.y * 2.0f;
            d.z = b.z - right.z * 2.0f;
            u = self->scroll * 0.2f * (float)(i + 1);
            color = self->colors[i];
            clear = color & 0xFFFFFF;
            uNear = u + 0.0f;
            uFar = u + 1.0f;
            PUT(&out[0], uFar, 0.0f, clear, a);
            PUT(&out[1], uFar, 0.0f, clear, a);
            PUT(&out[2], uNear, 0.0f, color, b);
            PUT(&out[3], uFar, 1.0f, clear, c);
            PUT(&out[4], uNear, 1.0f, color, d);
            PUT(&out[5], uNear, 1.0f, color, d);
            out += 6;
            DRAW_PushMesh__FiUii(6, D_L03_00296AA4, 0);

            if ((self->colors[i] & 0xFF000000) >= 0x0C000000) {
                if (self->colors[i] & 0xFF0000)
                    self->colors[i] = (self->colors[i] & 0xFFFFFF) | (((self->colors[i] >> 24) + 2) << 24);
                else
                    self->colors[i] = (self->colors[i] & 0xFFFFFF) | (((self->colors[i] >> 24) - 2) << 24);
                if ((self->colors[i] & 0xFF000000) >= 0xFC000000)
                    self->colors[i] &= 0xFF00FFFF;
            } else {
                self->colors[i] = 0x0C01CCFF;
                RandomDirection(&self->puffs[i]);
                self->puffs[i].y = 0.0f;
                SetLength(&self->puffs[i], RandomRange(0.1f, 2.4f) * self->radius);
                AddTo(&self->puffs[i], &self->pos);
            }
        }
    }
}
