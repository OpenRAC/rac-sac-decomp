/* func_L11_125008 -- 380 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ages the expanding rings of every group: finished ones go back to the group's
 * free list, the others are drawn wider with a random texture offset.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct UV {
    float u;                        /* 0x00 */
    float v;                        /* 0x04 */
} UV;

typedef struct Ring {
    VEC3 pos;                       /* 0x00 */
    float range;                    /* 0x0C */
    float width;                    /* 0x10 */
    float life;                     /* 0x14 */
    float step;                     /* 0x18 */
    struct Ring *next;              /* 0x1C */
} Ring;

typedef struct RingPool {
    Ring *first;                    /* 0x00 */
    Ring *free;                     /* 0x04 */
} RingPool;

typedef struct RingGroup {
    struct RingGroup *next;         /* 0x00 */
    char pad_04[8];
    RingPool *pool;                 /* 0x0C */
    int count;                      /* 0x10 */
} RingGroup;

typedef struct RingSystem {
    char pad_00[8];
    RingGroup *groups;              /* 0x08 */
} RingSystem;

extern const UV D_L11_002C78D0;
extern unsigned int D_L11_003CD990;

extern int rand(void);
extern void DRAW_DrawRing__FiPC4VEC3ffP2UVPC2UVUiUiUi(int segments, const VEC3 *center, float inner,
                                                    float outer, UV *offset, const UV *scale,
                                                    unsigned int innerColor, unsigned int outerColor,
                                                    unsigned int material);

void func_L11_125008(RingSystem *system)
{
    RingGroup *group;

    for (group = system->groups; group != 0; group = group->next) {
        RingPool *pool = group->pool;
        Ring *previous = 0;
        Ring *ring = pool->first;
        int count = group->count;

        while (ring != 0) {
            Ring *next = ring->next;

            ring->life -= ring->step;
            if (ring->life <= 0.0f) {
                if (previous != 0)
                    previous->next = next;
                else
                    pool->first = next;
                ring->next = pool->free;
                pool->free = ring;
                count--;
            } else {
                UV offset = { rand() * (1.0f / 2147483647.0f) };
                float inner = (1.0f - ring->life) * ring->range;

                DRAW_DrawRing__FiPC4VEC3ffP2UVPC2UVUiUiUi(0x20, &ring->pos, inner,
                                                         inner + ring->width, &offset,
                                                         &D_L11_002C78D0, 0x7FFFFFFF, 0x7FFFFFFF,
                                                         D_L11_003CD990);
                previous = ring;
            }
            ring = next;
        }
        group->count = count;
    }
}
