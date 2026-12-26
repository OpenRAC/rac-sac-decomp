/* func_L04_157100 -- 3268 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the distortion pulses of a particle group on by one frame and draws them. Each pulse is a fan
 * of triangles that faces the eye and shows the part of the screen it covers; its size swells and
 * shrinks, its rim has its own transparency, and the middle of the fan shows the place of a point that
 * turns around it. A pulse with a target flies towards it and ends when it gets there. It writes
 * nothing in the common vertex buffer and returns 0, but it still compares the room there with the
 * number of corners. A pulse that ends is replaced by the last one of its block. A pulse that finds no
 * room, or no draw object, is moved on again at once. A pulse with a corner behind the eye is left half
 * written, and the fourth component of the corners is never set.
 */

extern float sqrtf(float x);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

typedef struct { unsigned char c[4]; } APERGBA;
typedef struct { float x, y, z; } VEC3;
typedef struct AglTexture AglTexture;
typedef struct DrawObjManager DrawObjManager;

/* What the corners of a draw object make, a small object of its own:
   0 points, 3 triangles, 4 a strip of triangles, 5 a fan of triangles. */
typedef struct PrimType {
    unsigned char value;
} PrimType;

typedef struct PulseVertex {
    float x, y, z, w;                       /* 0x00 */
    float u, v;                             /* 0x10 */
    APERGBA color;                          /* 0x18 */
    int pad_1C;
} PulseVertex;

typedef struct DrawObj {
    PulseVertex *verts;                      /* 0x00 */
    AglTexture *texture;                    /* 0x04 */
    APERGBA color;                          /* 0x08 */
    AglTexture *material;                   /* 0x0C */
    char pad_10[0xE];
    PrimType prim;                          /* 0x1E */
    unsigned char format;                   /* 0x1F */
    struct {
        unsigned int colored : 1;
        unsigned int is2D : 1;
        unsigned int f2 : 1;
        unsigned int rest : 29;
    } flags;                                /* 0x20 */
} DrawObj;

typedef struct DrawObj3DCreateParams {
    int vertCount;                          /* 0x00 */
    const VEC3 *pos;                        /* 0x04 */
    float radius;                           /* 0x08 */
} DrawObj3DCreateParams;

typedef struct DistortPulseConfig {
    char pad_00[0x18];
    unsigned int segments;                  /* 0x18 */
    unsigned int color0;                    /* 0x1C */
    unsigned int color1;                    /* 0x20 */
    unsigned int rimAlpha;                  /* 0x24 */
    char pad_28[4];
    float pulse;                            /* 0x2C */
    char pad_30[4];
    float tipRadius;                        /* 0x34 */
    float towardsEye;                       /* 0x38 */
    float sinStep;                          /* 0x3C */
    float cosStep;                          /* 0x40 */
} DistortPulseConfig;

typedef struct DistortPulseParticle {
    float time;                             /* 0x00 */
    float rate;                             /* 0x04 */
    float size;                             /* 0x08 */
    VEC3 pos;                               /* 0x0C */
    VEC3 axis;                              /* 0x18 */
    float spinStepCos;                      /* 0x24 */
    float spinStepSin;                      /* 0x28 */
    float spinCos;                          /* 0x2C */
    float spinSin;                          /* 0x30 */
    float turnCos;                          /* 0x34 */
    float turnSin;                          /* 0x38 */
    float angleCos;                         /* 0x3C */
    float angleSin;                         /* 0x40 */
    float speed;                            /* 0x44, along the axis in one frame */
    const VEC3 *follow;                     /* 0x48 */
    const DistortPulseConfig *config;       /* 0x4C */
} DistortPulseParticle;

/* One block of particles; the group itself is the head of the ring. */
typedef struct PAR_Group {
    struct PAR_Group *previous;             /* 0x00 */
    struct PAR_Group *next;                 /* 0x04 */
    DistortPulseParticle *data;              /* 0x08 */
    unsigned short first;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
    unsigned short system;                  /* 0x10 */
} PAR_Group;

/* The view of the frame: the projection matrix, the place of the eye and the middle of the screen. */
typedef struct ViewInfo {
    float m[4][4];                          /* 0x00 */
    char pad_40[0x30];
    VEC3 eye;                               /* 0x70 */
    char pad_7C[0x44];
    float centerX, centerY;                 /* 0xC0 */
} ViewInfo;

typedef struct PAR_DrawContext {
    ViewInfo *view;                         /* 0x00 */
    unsigned short width;                   /* 0x04 */
    unsigned short height;                  /* 0x06 */
} PAR_DrawContext;

/* The vertices that other renderers write in the common buffer. */
typedef struct CARD_Vertex {
    float words[5];
} CARD_Vertex;

/* The singleton holder: one pointer to the live manager. */
typedef struct DrawObjManagerRef {
    DrawObjManager *instance;               /* 0x00 */
} DrawObjManagerRef;

extern DrawObjManagerRef _14DrawObjManager$s_singletonInstance;
extern const VEC3 G_UpVector;
extern const VEC3 G_LeftVector;
extern DrawObj *Allocate3DDrawObj__14DrawObjManagerRiPC21DrawObj3DCreateParams(DrawObjManager *mgr, int *index, const void *params);
extern void SetMaterial__7DrawObjUi11AgxCullMode(DrawObj *obj, unsigned int material, int cull);
extern unsigned int PAR_GetSystemMaterial__Fi(int system);
extern int PAR_GetDefaultMaterial__Fv(void);
extern unsigned int MU_LerpColor__FUiUif(unsigned int a, unsigned int b, float t);

static __inline__ void Params_Init(DrawObj3DCreateParams *params)
{
    params->vertCount = 0;
    params->pos = 0;
    params->radius = 0.0f;
}

static __inline__ void VEC_CopyTo(VEC3 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void VEC_SubTo(VEC3 *dst, const VEC3 *a, const VEC3 *b)
{
    dst->x = a->x - b->x;
    dst->y = a->y - b->y;
    dst->z = a->z - b->z;
}

static __inline__ void VEC_AddScaledTo(VEC3 *dst, const VEC3 *a, const VEC3 *b, float scale)
{
    dst->x = a->x + b->x * scale;
    dst->y = a->y + b->y * scale;
    dst->z = a->z + b->z * scale;
}

static __inline__ void VEC_ScaleTo(VEC3 *dst, const VEC3 *v, float scale)
{
    dst->x = scale * v->x;
    dst->y = scale * v->y;
    dst->z = scale * v->z;
}

static __inline__ void VEC_ScaleBy(VEC3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void VEC_CrossTo(VEC3 *dst, const VEC3 *a, const VEC3 *b)
{
    float x = a->y * b->z - a->z * b->y;
    float y = a->z * b->x - a->x * b->z;
    float z = a->x * b->y - a->y * b->x;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

/* The unit vector of a direction, or the fallback when the direction is almost null. */
static __inline__ void VEC_NormalizeOr(VEC3 *dst, const VEC3 *v, const VEC3 *fallback)
{
    float length = v->x * v->x + v->y * v->y + v->z * v->z;

    if (length < 9.5367432e-7f) {
        VEC_CopyTo(dst, fallback);
    } else {
        VEC_ScaleTo(dst, v, 1.0f / Sqrt(length));
    }
}

static __inline__ const int *Clamp(const int *value, const int *low, const int *high)
{
    return *value >= *low ? (*high < *value ? high : value) : low;
}

/* Makes a vector a unit vector and returns the length it had, zero when it is almost null. */
static __inline__ float VEC_Normalize(VEC3 *v)
{
    float lengthSquared = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;

    if (lengthSquared < 9.5367432e-7f) {
        return 0.0f;
    }
    length = Sqrt(lengthSquared);
    VEC_ScaleBy(v, 1.0f / length);
    return length;
}

/* Chooses what the corners of the object make, from two bits of the material. */
static __inline__ void SetPrimitive(DrawObj *obj, unsigned int material)
{
    int kind;

    obj->flags.f2 = 0;
    kind = material >> 18;
    kind &= 3;
    switch (kind) {
    default:
        obj->prim = (PrimType){ 3 };
        break;
    case 0:
        obj->prim = (PrimType){ 4 };
        break;
    case 1:
        obj->prim = (PrimType){ 5 };
        break;
    case 2:
        obj->prim = (PrimType){ 3 };
        obj->flags.f2 = 1;
        break;
    case 3:
        obj->prim = (PrimType){ 0 };
        break;
    }
}

static __inline__ void SetPosition(PulseVertex *vertex, float x, float y, float z)
{
    vertex->x = x;
    vertex->y = y;
    vertex->z = z;
}

static __inline__ void SetColor(APERGBA *dst, unsigned int color)
{
    unsigned int r = color, g = color >> 8, b = color >> 16, a = color >> 24;

    dst->c[0] = r;
    dst->c[1] = g;
    dst->c[2] = b;
    dst->c[3] = a;
}

/* Writes a vertex whose texture coordinates, two 16-bit fractions, are packed in one word. */
static __inline__ void SetVertex(PulseVertex *vertex, float x, float y, float z, unsigned int uv, unsigned int color)
{
    float scale = 1.0f / 32767.0f;

    SetPosition(vertex, x, y, z);
    SetColor(&vertex->color, color);
    vertex->u = (int)(uv & 0xFFFF) * scale;
    vertex->v = (int)(uv >> 16) * scale;
}

/* Moves the pulses of a group on by one frame and draws them. */
int func_L04_157100(CARD_Vertex *vertices, unsigned int maxVertices, PAR_Group *group, PAR_DrawContext *context)
{
    ViewInfo *view = context->view;
    float centerX = view->centerX, centerY = view->centerY;
    float m00 = view->m[0][0], m01 = view->m[0][1], m03 = view->m[0][3];
    float m10 = view->m[1][0], m11 = view->m[1][1], m13 = view->m[1][3];
    float m20 = view->m[2][0], m21 = view->m[2][1], m23 = view->m[2][3];
    float m30 = view->m[3][0], m31 = view->m[3][1], m33 = view->m[3][3];
    int width = context->width;
    int height = context->height;
    float columnScale = width * (1.0f / 480.0f);
    float rowScale = height * (1.0f / 272.0f);
    const VEC3 *eye = &view->eye;
    CARD_Vertex *next = vertices;
    PAR_Group *block;

    for (block = group->next; block != group; block = block->next) {
        DistortPulseParticle *p = block->data + block->first;
        DistortPulseParticle *end = p + block->count;

        do {
            const DistortPulseConfig *config;
            DrawObj3DCreateParams params;
            VEC3 toEye, center, side, up;
            int index;
            DrawObj *obj;
            PulseVertex *vertex;
            unsigned int material, color, i;
            unsigned int u, v;
            int tipScreenX, tipScreenY, screenX, screenY;
            float radius, cosine, sine, cx, cy, cz, tx, ty, tz;

            if (p->time >= 1.0f) {
                end--;
                *p = *end;
                continue;
            }
            config = p->config;
            p->time += p->rate;
            if ((next - vertices) + config->segments + 2 >= maxVertices) {
                continue;
            }
            Params_Init(&params);
            params.vertCount = config->segments + 2;
            obj = Allocate3DDrawObj__14DrawObjManagerRiPC21DrawObj3DCreateParams(_14DrawObjManager$s_singletonInstance.instance, &index, &params);
            if (obj == 0) {
                continue;
            }
            material = PAR_GetSystemMaterial__Fi(group->system);
            SetMaterial__7DrawObjUi11AgxCullMode(obj, material, 2);
            obj->material = (AglTexture *)PAR_GetDefaultMaterial__Fv();
            SetPrimitive(obj, material);
            if (p->follow != 0) {
                VEC_SubTo(&p->axis, p->follow, &p->pos);
                if (p->speed > VEC_Normalize(&p->axis)) {
                    p->time = 1.0f;
                    VEC_CopyTo(&p->pos, p->follow);
                }
            }
            VEC_AddScaledTo(&p->pos, &p->pos, &p->axis, p->speed);
            {
                float c = p->spinCos, s = p->spinSin, stepCos = p->spinStepCos, stepSin = p->spinStepSin;
                float newCosine = c * stepCos - s * stepSin;
                float newSine = s * stepCos + c * stepSin;

                p->spinSin = newSine;
                p->spinCos = newCosine;
                radius = p->size + newSine * config->pulse;
            }
            VEC_SubTo(&toEye, eye, &p->pos);
            VEC_NormalizeOr(&toEye, &toEye, &G_UpVector);
            VEC_AddScaledTo(&center, &p->pos, &toEye, config->towardsEye);
            VEC_CrossTo(&side, &G_UpVector, &toEye);
            VEC_NormalizeOr(&side, &side, &G_LeftVector);
            VEC_CrossTo(&up, &side, &toEye);
            color = MU_LerpColor__FUiUif(config->color0, config->color1, p->time);
            cx = center.x;
            cy = center.y;
            cz = center.z;
            {
                float c = p->angleCos, s = p->angleSin, stepCos = p->turnCos, stepSin = p->turnSin;
                float newCosine = c * stepCos - s * stepSin;
                float newSine = s * stepCos + c * stepSin;

                p->angleSin = newSine;
                p->angleCos = newCosine;
                tx = cx + newCosine * side.x * config->tipRadius + newSine * up.x * config->tipRadius;
                ty = cy + newCosine * side.y * config->tipRadius + newSine * up.y * config->tipRadius;
                tz = cz + newCosine * side.z * config->tipRadius + newSine * up.z * config->tipRadius;
            }
            do {
                float px = tx * m00 + ty * m10 + tz * m20 + m30;
                float py = tx * m01 + ty * m11 + tz * m21 + m31;
                float w = tx * m03 + ty * m13 + tz * m23 + m33;
                float inv;

                if (w < 0.1f) {
                    goto next;
                }
                inv = 1.0f / w;
                tipScreenX = centerX + px * inv;
                tipScreenY = centerY + py * inv;
            } while (0);
            do {
                if (cx * m03 + cy * m13 + cz * m23 + m33 < 0.1f) {
                    goto next;
                }
            } while (0);
            {
                int column = (int)((float)tipScreenX * columnScale);
                int first = 0;

                u = *Clamp(&column, &first, &width);
            }
            {
                int row = (int)((float)tipScreenY * rowScale);
                int first = 0;

                v = *Clamp(&row, &first, &height);
            }
            vertex = obj->verts;
            SetVertex(vertex, cx, cy, cz, u | (v << 16), color);
            color = (color & 0xFFFFFF) | (config->rimAlpha << 24);
            vertex++;
            VEC_ScaleBy(&side, radius);
            VEC_ScaleBy(&up, radius);
            cosine = 1.0f;
            sine = 0.0f;
            {
                float stepCosine = config->cosStep, stepSine = config->sinStep;

                for (i = 0; i < config->segments + 1; i++) {
                    float newCosine = cosine * stepCosine - sine * stepSine;
                    float newSine = sine * stepCosine + cosine * stepSine;
                    float x, y, z;

                    cosine = newCosine;
                    sine = newSine;
                    x = cx + cosine * side.x + sine * up.x;
                    y = cy + cosine * side.y + sine * up.y;
                    z = cz + cosine * side.z + sine * up.z;
                    do {
                        float px = x * m00 + y * m10 + z * m20 + m30;
                        float py = x * m01 + y * m11 + z * m21 + m31;
                        float w = x * m03 + y * m13 + z * m23 + m33;
                        float inv;

                        if (w < 0.1f) {
                            goto next;
                        }
                        inv = 1.0f / w;
                        screenX = centerX + px * inv;
                        screenY = centerY + py * inv;
                    } while (0);
                    {
                        int column = (int)((float)screenX * columnScale);
                        int first = 0;

                        u = *Clamp(&column, &first, &width);
                    }
                    {
                        int row = (int)((float)screenY * rowScale);
                        int first = 0;

                        v = *Clamp(&row, &first, &height);
                    }
                    SetVertex(vertex, x, y, z, u | (v << 16), color);
                    vertex++;
                }
            }
        next:
            p++;
        } while (p != end);
        block->count = end - (block->data + block->first);
    }
    return next - vertices;
}
