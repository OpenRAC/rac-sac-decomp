/* GadgetBot_GetBestRepairTarget__FP4Moby -- 336 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the damaged gadget bot with the least health near the given one; the search range
 * is shorter for the bot under the player's control.
 */

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

struct MobyType;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    struct MobyType *type;          /* 0x40 */
    char pad_44[0x20];
    unsigned char flags;            /* 0x64 */
    char pad_65[0x1B];
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                    /* 0x0C */
    char pad_10[0x2C];
    int numMobys;                   /* 0x3C */
} MobyType;

extern Moby *D_L04_00289A14;        /* the bot under the player's control */
extern float GadgetBot_GetHp__FP4Moby(Moby *bot);
extern float GadgetBot_GetMaxHp__Fv(void);

static __inline__ float FlatDistanceSq(const VEC3 *a, const VEC3 *b)
{
    VEC2 d;

    d.x = a->x - b->x;
    d.y = a->z - b->z;
    return d.x * d.x + d.y * d.y;
}

Moby *GadgetBot_GetBestRepairTarget__FP4Moby(Moby *self)
{
    float rangeSq = 36.0f;
    float bestHp;
    Moby *best;
    Moby *bot;
    Moby *end;

    if (self == D_L04_00289A14) {
        rangeSq = 16.0f;
    }
    bestHp = 1000.0f;
    best = 0;
    bot = self->type->mobys;
    end = bot + self->type->numMobys;
    while (bot != end) {
        if (bot != self && (bot->flags & 1)
            && !(GadgetBot_GetHp__FP4Moby(bot) >= GadgetBot_GetMaxHp__Fv())
            && !(FlatDistanceSq(&bot->pos, &self->pos) > rangeSq)
            && (best == 0 || GadgetBot_GetHp__FP4Moby(bot) < bestHp)) {
            bestHp = GadgetBot_GetHp__FP4Moby(bot);
            best = bot++;
        } else {
            bot++;
        }
    }
    return best;
}
