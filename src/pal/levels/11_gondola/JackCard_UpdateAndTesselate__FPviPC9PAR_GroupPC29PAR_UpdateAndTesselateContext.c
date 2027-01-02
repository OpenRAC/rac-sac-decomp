/* JackCard_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext -- 944 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Counts down the static cards of a particle group, drops the ones whose time is over and builds a
 * two-sided strip of six vertices for each of the others. A card fades out during its last second
 * and shows its picture only on the side it faces with.
 */

typedef unsigned int u32;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

static __inline__ float Dot3(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

typedef struct StaticCard {
    VEC3 up;                                /* 0x00 */
    VEC3 right;                             /* 0x0C */
    VEC3 facing;                            /* 0x18 */
    VEC3 pos;                               /* 0x24 */
    int picture;                            /* 0x30 */
    float time;                             /* 0x34 */
} StaticCard;

typedef struct CardCorners {
    u32 uv[4];
} CardCorners;

typedef struct CardVertex {
    u32 uv;                                 /* 0x00 */
    u32 color;                              /* 0x04 */
    VEC3 pos;                               /* 0x08 */
} CardVertex;

typedef struct PAR_Group {
    struct PAR_Group *previous;             /* 0x00 */
    struct PAR_Group *next;                 /* 0x04 */
    void *data;                             /* 0x08 */
    unsigned short first;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
} PAR_Group;

typedef struct DRAW_RenderContext {
    char pad_00[0x60];
    VEC3 look;                              /* 0x60 */
} DRAW_RenderContext;

typedef struct PAR_UpdateAndTesselateContext {
    const DRAW_RenderContext *render;       /* 0x00 */
} PAR_UpdateAndTesselateContext;

extern const CardCorners D_L11_003CBF10[16];

int JackCard_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext(void *buffer, int maxVertices, PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
/* Writes one corner of a card. */
#define SET_CORNER(v, cornerUv, x_, y_, z_) \
    do {                                    \
        (v)->uv = (cornerUv);               \
        (v)->color = color;                 \
        (v)->pos.x = (x_);                  \
        (v)->pos.y = (y_);                  \
        (v)->pos.z = (z_);                  \
    } while (0)

/* Writes a corner of a card into the given vertex of its strip. */
#define ADD_CORNER(index, cornerUv, x_, y_, z_)   \
    do {                                          \
        CardVertex *vertex = &out[index];         \
                                                  \
        SET_CORNER(vertex, cornerUv, x_, y_, z_); \
    } while (0)

    CardVertex *vertices = (CardVertex *)buffer;
    CardVertex *out = vertices;
    CardVertex *last = vertices + maxVertices;
    PAR_Group *node;

    for (node = group->next; node != group; node = node->next) {
        StaticCard *card;
        StaticCard *end;
        int available = last - out;
        int perCard = 6;

        if (available < node->count * perCard) {
            node->count = available / perCard;
            if (!node->count)
                continue;
        }
        card = (StaticCard *)node->data + node->first;
        end = card + node->count;
        do {
            card->time -= 1.0f;
            if (card->time <= 0.0f) {
                *card = *--end;
            } else {
                const VEC3 *right;
                const CardCorners *corners;
                int picture = 0;
                u32 color;
                u32 uv0, uv1, uv2, uv3;
                float rightX, rightY, rightZ;
                float upX, upY, upZ;
                float leftX, leftY, leftZ;
                float sideX, sideY, sideZ;
                float x0, y0, z0, x1, y1, z1, x2, y2, z2, x3, y3, z3;

                if (Dot3(&context->render->look, &card->facing) > 0.0f)
                    picture = card->picture;
                corners = &D_L11_003CBF10[picture];
                color = 0xFFFFFFFF;
                if (card->time <= 25.0f)
                    color = 0xFFFFFF | (int)(card->time * 255.9f / 25.0f) << 24;
                right = &card->right;
                rightX = right->x * 0.24f;
                rightY = right->y * 0.24f;
                rightZ = right->z * 0.24f;
                upX = card->up.x * 0.32f;
                upY = card->up.y * 0.32f;
                upZ = card->up.z * 0.32f;
                leftX = card->pos.x - rightX;
                leftY = card->pos.y - rightY;
                leftZ = card->pos.z - rightZ;
                sideX = card->pos.x + rightX;
                sideY = card->pos.y + rightY;
                sideZ = card->pos.z + rightZ;
                x0 = leftX - upX;
                y0 = leftY - upY;
                z0 = leftZ - upZ;
                x1 = leftX + upX;
                y1 = leftY + upY;
                z1 = leftZ + upZ;
                x2 = sideX - upX;
                y2 = sideY - upY;
                z2 = sideZ - upZ;
                x3 = sideX + upX;
                y3 = sideY + upY;
                z3 = sideZ + upZ;
                uv0 = corners->uv[0];
                uv1 = corners->uv[1];
                uv2 = corners->uv[2];
                uv3 = corners->uv[3];
                ADD_CORNER(0, uv0, x0, y0, z0);
                ADD_CORNER(1, uv0, x0, y0, z0);
                ADD_CORNER(2, uv1, x1, y1, z1);
                ADD_CORNER(3, uv2, x2, y2, z2);
                ADD_CORNER(4, uv3, x3, y3, z3);
                ADD_CORNER(5, uv3, x3, y3, z3);
                out += 6;
                card++;
            }
        } while (card != end);
        node->count = end - ((StaticCard *)node->data + node->first);
    }
    return out - vertices;
}
