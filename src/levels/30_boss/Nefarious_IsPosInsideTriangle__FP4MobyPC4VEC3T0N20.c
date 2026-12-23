/* Nefarious_IsPosInsideTriangle__FP4MobyPC4VEC3T0N20 -- 460 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a low position lies, seen from above, inside the triangle whose
 * corners are three mobys.
 */

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;  /* 0x30 */
} Moby;

extern unsigned char Nefarious_CheckSameSide__FPC4VEC2N30(const VEC2 *p, const VEC2 *q, const VEC2 *a, const VEC2 *b);

/* The ground plane part of a position. */
#define GROUND_POS(pos)                      \
    ({                                       \
        VEC2 ground = {(pos)->x, (pos)->z};  \
        ground;                              \
    })

typedef struct {
    unsigned char value;
} BoolResult;

static __inline__ BoolResult IsInside(const VEC2 *p, const VEC2 *a, const VEC2 *b, const VEC2 *c)
{
    BoolResult result;

    result.value = Nefarious_CheckSameSide__FPC4VEC2N30(p, a, b, c) && Nefarious_CheckSameSide__FPC4VEC2N30(p, b, a, c) &&
           Nefarious_CheckSameSide__FPC4VEC2N30(p, c, a, b);
    return result;
}

unsigned char Nefarious_IsPosInsideTriangle__FP4MobyPC4VEC3T0N20(Moby *self, const VEC3 *pos, Moby *cornerA,
                                                                 Moby *cornerB, Moby *cornerC)
{
    VEC2 a = GROUND_POS(&cornerA->pos);
    VEC2 b = GROUND_POS(&cornerB->pos);
    VEC2 c = GROUND_POS(&cornerC->pos);
    VEC2 p = GROUND_POS(pos);

    if (pos->y >= 0.5f) {
        return 0;
    }
    return IsInside(&p, &a, &b, &c).value;
}
