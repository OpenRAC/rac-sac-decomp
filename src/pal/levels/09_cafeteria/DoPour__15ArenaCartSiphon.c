/* DoPour__15ArenaCartSiphon -- 1404 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws the pouring liquid: three scrolling texture layers on a camera-facing
 * strip that is opaque in the middle and fades towards both sides.
 */

typedef struct VEC3
{
    float x, y, z;
} VEC3;

typedef struct VEC4
{
    float x, y, z, w;
} __attribute__((aligned(16))) VEC4;

typedef struct MATRIX4
{
    VEC4 right;
    VEC4 up;
    VEC4 forward;
    VEC4 pos;
} MATRIX4;

typedef struct SiphonConfig
{
    int color;              /* 0x00 */
} SiphonConfig;

typedef struct ArenaCartSiphon
{
    char pad_00[0xC];
    const SiphonConfig *config; /* 0x0C */
    char pad_10[0x30];
    VEC3 pos;               /* 0x40 */
    char pad_4C[4];
    VEC3 pourPos;           /* 0x50 */
    char pad_5C[4];
    float scroll[3];        /* 0x60 */
    unsigned int timer;     /* 0x6C */
    unsigned int mode;      /* 0x70 */
} ArenaCartSiphon;

typedef struct PourVertex
{
    float u, v;
    unsigned int color;
    float x, y, z;
} PourVertex;

extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern const MATRIX4 g_identityMatrix;
extern const VEC3 G_UpVector;
extern unsigned int D_L09_00294EF0[];
extern int D_L09_00294EE8;

extern void *DRAW_GetVertexBuffer__Fv(void);
extern unsigned int DRAW_GetVertexBufferSpace__Fv(void);
extern void DRAW_PushMesh__FiUii(int, unsigned int, int);

static __inline__ const MATRIX4 *GetCameraMatrix(void)
{
    if (g_cam_HasBeenUpdated)
        return &g_cam_worldMat;
    return 0;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float s)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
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

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ void SubtractScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x - b->x * s;
    out->y = a->y - b->y * s;
    out->z = a->z - b->z * s;
}

static __inline__ void Wrap(float *value, const float *low, const float *high)
{
    if (*value < *low)
        *value = *high - (*low - *value);
    else if (*value > *high) {
        *value = *low + (*value - *high);
    }
}

#define PUT_VERTEX(vert, tu, tv, c, p) \
    do { \
        PourVertex *v = (vert); \
        v->u = (tu); \
        v->v = (tv); \
        v->color = (c); \
        v->x = (p).x; \
        v->y = (p).y; \
        v->z = (p).z; \
    } while (0)

void DoPour__15ArenaCartSiphon(ArenaCartSiphon *self)
{
    PourVertex *vert = (PourVertex *)DRAW_GetVertexBuffer__Fv();
    const MATRIX4 *camera;
    unsigned int clear;
    unsigned int solid;
    VEC3 pos;
    VEC3 right;
    VEC3 up;
    VEC3 topA;
    VEC3 bottomA;
    VEC3 topB;
    VEC3 bottomB;
    VEC3 topC;
    VEC3 bottomC;
    VEC3 topD;
    VEC3 bottomD;
    float half;
    int i;

    camera = GetCameraMatrix() ? GetCameraMatrix() : &g_identityMatrix;
    clear = D_L09_00294EF0[self->config->color] & 0xFFFFFF;
    solid = clear | 0xFF000000;

    if (self->timer < 16)
        solid = (solid & 0xFFFFFF) | (self->timer << 28);
    else if (self->mode >= 1 && self->mode <= 3)
        solid = (solid & 0xFFFFFF) | ((4 - self->mode) << 30);
    else if (self->mode >= 4)
        solid = 0;

    Copy(&pos, &self->pourPos);
    half = (self->pourPos.y - self->pos.y) * 0.5f;
    pos.y -= half;
    Copy(&right, (const VEC3 *)&camera->right);
    Scale(&up, &G_UpVector, half);

    Add(&topA, &pos, &up);
    AddScaled(&topA, &topA, &right, 1.5f);
    Subtract(&bottomA, &pos, &up);
    AddScaled(&bottomA, &bottomA, &right, 1.25f);
    SubtractScaled(&topB, &topA, &right, 1.0f);
    SubtractScaled(&bottomB, &bottomA, &right, 0.75f);
    SubtractScaled(&topC, &topB, &right, 1.0f);
    SubtractScaled(&bottomC, &bottomB, &right, 0.75f);
    SubtractScaled(&topD, &topC, &right, 1.0f);
    SubtractScaled(&bottomD, &bottomC, &right, 0.75f);

    if (DRAW_GetVertexBufferSpace__Fv() >= 720)
    {
        for (i = 0; i < 3; i++)
        {
            self->scroll[i] += (i * 0.5f + 0.95f) * (-0.54f * (1.0f / 50.0f));
            {
                float low = 0.0f;
                float high = 1.0f;

                Wrap(&self->scroll[i], &low, &high);
            }

            PUT_VERTEX(&vert[0], self->scroll[i] + 0.0f, 1.0f, clear, topA);
            PUT_VERTEX(&vert[1], self->scroll[i] + 0.0f, 1.0f, clear, topA);
            PUT_VERTEX(&vert[2], self->scroll[i] + 1.0f, 1.0f, clear, bottomA);
            PUT_VERTEX(&vert[3], self->scroll[i] + 0.0f, 0.66667f, solid, topB);
            PUT_VERTEX(&vert[4], self->scroll[i] + 1.0f, 0.66667f, solid, bottomB);
            PUT_VERTEX(&vert[5], self->scroll[i] + 0.0f, 0.33333f, solid, topC);
            PUT_VERTEX(&vert[6], self->scroll[i] + 1.0f, 0.33333f, solid, bottomC);
            PUT_VERTEX(&vert[7], self->scroll[i] + 0.0f, 0.0f, clear, topD);
            PUT_VERTEX(&vert[8], self->scroll[i] + 1.0f, 0.0f, clear, bottomD);
            PUT_VERTEX(&vert[9], self->scroll[i] + 1.0f, 0.0f, clear, bottomD);
            vert += 10;
            DRAW_PushMesh__FiUii(10, D_L09_00294EE8, 0);
        }
    }
}
