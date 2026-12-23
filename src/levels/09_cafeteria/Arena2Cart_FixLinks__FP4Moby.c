/* Arena2Cart_FixLinks__FP4Moby -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the links to the knives lying on the cart and stores where each one
 * sits relative to the cart.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Moby {
    char pad_00[0x10];
    VEC3 forward; /* 0x10 */
    char pad_1C[0x14];
    VEC3 pos; /* 0x30 */
    char pad_3C[0x8];
    unsigned char form; /* 0x44 */
    unsigned char mode; /* 0x45 */
    char pad_46[0xE];
    struct CartParams *params; /* 0x54 */
    struct CartState *state; /* 0x58 */
} Moby;

typedef struct MobyLink {
    Moby *moby;
} MobyLink;

typedef struct CartParams {
    MobyLink knives[8]; /* 0x00 */
    VEC3 offsets[8]; /* 0x20 */
} CartParams;

extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

void Arena2Cart_FixLinks__FP4Moby(Moby *self)
{
    CartParams *params = self->params;
    unsigned int i;

    for (i = 0; i < 8; i++) {
        MOBY_InitMobyLink__FP8MobyLinkb(&params->knives[i], 0);
        if (params->knives[i].moby != 0) {
            Subtract(&params->offsets[i], &params->knives[i].moby->pos, &self->pos);
        }
    }
}
