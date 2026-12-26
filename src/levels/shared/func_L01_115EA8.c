/* func_L01_115EA8 -- 508 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves, draws and removes the splash rings of every group in a list. A ring grows
 * while it rises and falls again; it is drawn as a tapered cylinder and goes back to
 * the free list once it is flat. The retail code clears the whole start coordinate of
 * the texture before it sets its first component.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct UV { float u, v; } UV;

typedef struct MATRIX43 {
    VEC3 right;                     /* 0x00 */
    VEC3 up;                        /* 0x0C */
    VEC3 forward;                   /* 0x18 */
    VEC3 pos;                       /* 0x24 */
} MATRIX43;

typedef struct Ring {
    VEC3 pos;                       /* 0x00 */
    UV size;                        /* 0x0C */
    UV velocity;                    /* 0x14 */
    float topRadius;                /* 0x1C */
    float scroll;                   /* 0x20 */
    float gravity;                  /* 0x24 */
    struct Ring *next;              /* 0x28 */
} Ring;

typedef struct RingList {
    Ring *active;                   /* 0x00 */
    Ring *free;                     /* 0x04 */
} RingList;

typedef struct Group {
    struct Group *next;             /* 0x00 */
    char pad_04[8];
    RingList *list;                 /* 0x0C */
    int count;                      /* 0x10 */
} Group;

typedef struct System {
    char pad_00[8];
    Group *groups;                  /* 0x08 */
} System;

extern unsigned int D_L01_003B2AEC;
extern const UV D_L01_002AA248;

extern void DRAW_DrawTaperedCylinder__FiffPC8MATRIX43PC2UVT4UiUifb(int sides, float bottom, float top,
    const MATRIX43 *matrix, const UV *start, const UV *end, unsigned int color, unsigned int texture, float a, int b);

static __inline__ void Add2(UV *out, const UV *a, const UV *b)
{
    out->u = a->u + b->u;
    out->v = a->v + b->v;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void func_L01_115EA8(System *system)
{
    UV end = D_L01_002AA248;
    Group *group;

    for (group = system->groups; group != 0; group = group->next) {
        RingList *list = group->list;
        Ring *previous = 0;
        Ring *ring = list->active;
        int count = group->count;
        Ring *next;

        for (; ring != 0; ring = next) {
            next = ring->next;
            Add2(&ring->size, &ring->size, &ring->velocity);
            if (ring->size.v <= 0.0f) {
                if (previous != 0)
                    previous->next = next;
                else
                    list->active = next;
                ring->next = list->free;
                list->free = ring;
                count--;
            } else {
                MATRIX43 matrix;
                UV start;
                float top;

                ring->velocity.v -= ring->gravity;
                matrix.right.x = ring->size.u;
                matrix.right.y = 0.0f;
                matrix.right.z = 0.0f;
                matrix.up.x = 0.0f;
                matrix.up.y = 0.0f;
                matrix.up.z = ring->size.u;
                matrix.forward.x = 0.0f;
                matrix.forward.y = -ring->size.v * 0.5f;
                matrix.forward.z = 0.0f;
                Copy(&matrix.pos, &ring->pos);
                matrix.pos.y -= matrix.forward.y;
                top = ring->topRadius / ring->size.u;
                {
                    UV uv = { 0.0f, 0.0f };

                    uv.u = ring->scroll;
                    start = uv;
                }
                DRAW_DrawTaperedCylinder__FiffPC8MATRIX43PC2UVT4UiUifb(8, 1.0f, top, &matrix, &start, &end,
                    0x7FFFFFFF, D_L01_003B2AEC, 1.0f, 1);
                previous = ring;
            }
        }
        group->count = count;
    }
}
