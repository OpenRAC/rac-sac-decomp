/* JackCard_Render__FP4Moby -- 688 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws all the cards in use as one mesh. A card shows its picture on the side that
 * faces along the view and its back on the other, and fades past the end of its way.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct CardVertex {
    unsigned int st;                /* 0x00 */
    unsigned int rgba;              /* 0x04 */
    VEC3 pos;                       /* 0x08 */
} CardVertex;

/* Texture coordinates of the four corners of one picture. */
typedef struct CardPicture {
    unsigned int st[4];             /* 0x00 */
} CardPicture;

struct Moby;

typedef struct MobyType {
    char pad_00[0xC];
    struct Moby *mobys;             /* 0x0C */
    char pad_10[0x2C];
    int numMobys;                   /* 0x3C */
    char pad_40[0xC];
    unsigned short numAlive;        /* 0x4C */
} MobyType;

typedef struct Moby {
    VEC4 left;                      /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0x11];
    void *state;                    /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
    char pad_74[0xC];
} Moby;

typedef struct Matrix {
    VEC4 row[4];                    /* 0x00 */
} Matrix;

extern unsigned char D_L11_00284D80;
extern unsigned int g_jcMaterial;
extern CardPicture D_L11_003CBF10[];
extern Matrix g_cam_worldMat;
extern CardVertex *_DRAW_AllocateMesh__FiUiPC16DRAW_ExtMaterial(int count, unsigned int material,
                                                                const void *ext);
extern unsigned int COLOR_Lerp__FUiUif(unsigned int from, unsigned int to, float t);

static __inline__ void PutVertex(CardVertex *v, unsigned int st, unsigned int rgba, float x, float y,
                                 float z)
{
    v->st = st;
    v->rgba = rgba;
    v->pos.x = x;
    v->pos.y = y;
    v->pos.z = z;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

#define PUT_VERTEX(v, st, color, px, py, pz) \
    do { \
        PutVertex(v, st, color, px, py, pz); \
    } while (0)

/* Two triangles as a strip, with the first and last corner doubled to join it to its neighbours. */
static __inline__ void PutCard(CardVertex *v, const VEC3 *pos, const VEC3 *left, const VEC3 *up,
                               const CardPicture *picture, unsigned int color)
{
    float upX = up->x * 0.24f;
    float upY = up->y * 0.24f;
    float upZ = up->z * 0.24f;
    float bottomX = pos->x - upX;
    float bottomY = pos->y - upY;
    float bottomZ = pos->z - upZ;
    float topX = pos->x + upX;
    float topY = pos->y + upY;
    float topZ = pos->z + upZ;
    float leftX = left->x * 0.32f;
    float leftY = left->y * 0.32f;
    float leftZ = left->z * 0.32f;
    float x0 = bottomX - leftX;
    float y0 = bottomY - leftY;
    float z0 = bottomZ - leftZ;
    float x1 = bottomX + leftX;
    float y1 = bottomY + leftY;
    float z1 = bottomZ + leftZ;
    float x2 = topX - leftX;
    float y2 = topY - leftY;
    float z2 = topZ - leftZ;
    float x3 = topX + leftX;
    float y3 = topY + leftY;
    float z3 = topZ + leftZ;
    unsigned int st0 = picture->st[0];
    unsigned int st1 = picture->st[1];
    unsigned int st2 = picture->st[2];
    unsigned int st3 = picture->st[3];

    PUT_VERTEX(&v[0], st0, color, x0, y0, z0);
    PUT_VERTEX(&v[1], st0, color, x0, y0, z0);
    PUT_VERTEX(&v[2], st1, color, x1, y1, z1);
    PUT_VERTEX(&v[3], st2, color, x2, y2, z2);
    PUT_VERTEX(&v[4], st3, color, x3, y3, z3);
    PUT_VERTEX(&v[5], st3, color, x3, y3, z3);
}

static __inline__ const VEC3 *Row(const Matrix *m, int i)
{
    return (const VEC3 *)&m->row[i];
}

void JackCard_Render__FP4Moby(Moby *self)
{
    MobyType *type;
    CardVertex *v;

    D_L11_00284D80 = 1;
    type = self->type;
    if (type->numAlive == 0)
        return;
    v = _DRAW_AllocateMesh__FiUiPC16DRAW_ExtMaterial(type->numAlive * 6, g_jcMaterial, 0);
    if (v != 0) {
        const VEC3 *view = Row(&g_cam_worldMat, 2);
        Moby *end = type->mobys + type->numMobys;
        Moby *card;

        for (card = type->mobys; card != end; card++) {
            if (card->flags & 1) {
                int picture = 0;
                unsigned int color;

                if (Dot(view, (VEC3 *)&card->forward) > 0.0f)
                    picture = card->phase;
                color = 0xFFFFFFFF;
                if (card->timer > 1.0f)
                    color = COLOR_Lerp__FUiUif(0xFFFFFFFF, 0xFF, (card->timer - 1.0f) / (1.3f - 1.0f));
                PutCard(v, (VEC3 *)&card->pos, (VEC3 *)&card->left, (VEC3 *)&card->up,
                        &D_L11_003CBF10[picture], color);
                v += 6;
            }
        }
    }
}
