/* GadgetBot_CanFindRepairTarget__FP4Moby -- 260 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether another active bot that has lost health stands close enough to be
 * repaired. The bot that the player controls searches a smaller radius.
 */

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct Moby Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys; /* 0x0C */
    char pad_10[0x2C];
    int count; /* 0x3C */
} MobyType;

struct Moby {
    char pad_00[0x30];
    VEC4 pos; /* 0x30 */
    MobyType *type; /* 0x40 */
    char pad_44[0x20];
    unsigned char flags; /* 0x64 */
    char pad_65[0x1B];
};

typedef struct PlayerBot {
    Moby *moby;
} PlayerBot;

extern PlayerBot D_L04_00289A14;
extern float GadgetBot_GetHp__FP4Moby(Moby *moby);
extern float GadgetBot_GetMaxHp__Fv(void);

static __inline__ float DistanceSquaredXZ(const VEC4 *a, const VEC4 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

int GadgetBot_CanFindRepairTarget__FP4Moby(Moby *self)
{
    float range;
    Moby *moby;
    Moby *end;

    range = 36.0f;
    if (self == D_L04_00289A14.moby) {
        range = 16.0f;
    }
    moby = self->type->mobys;
    end = moby + self->type->count;
    for (; moby != end; moby++) {
        if (moby == self || !(moby->flags & 1)) {
            continue;
        }
        if (GadgetBot_GetHp__FP4Moby(moby) >= GadgetBot_GetMaxHp__Fv()) {
            continue;
        }
        if (!(DistanceSquaredXZ(&self->pos, &moby->pos) > range)) {
            return 1;
        }
    }
    return 0;
}
