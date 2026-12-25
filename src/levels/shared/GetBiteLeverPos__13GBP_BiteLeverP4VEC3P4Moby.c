/* GetBiteLeverPos__13GBP_BiteLeverP4VEC3P4Moby -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Computes where the bot stands to bite a lever, half a unit behind it.
 * Without a lever given, the one the bot holds is used.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Controller Controller;
typedef struct Moby Moby;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;            /* 0x30 */
} MobyType;

typedef struct MobyAnim {
    char pad_00[0x10];
    float speed;                /* 0x10 */
} MobyAnim;

struct Moby {
    VEC4 right;                 /* 0x00 */
    VEC4 up;                    /* 0x10 */
    VEC4 forward;               /* 0x20 */
    VEC4 pos;                   /* 0x30 */
    MobyType *type;             /* 0x40 */
    char pad_44[0x48 - 0x44];
    MobyAnim *anim;             /* 0x48 */
    char pad_4C[0x58 - 0x4C];
    Controller *controller;     /* 0x58 */
};

typedef struct BiteLeverData {
    VEC3 startForward;          /* 0x00 */
    VEC3 startPos;              /* 0x0C */
    float time;                 /* 0x18 */
    int phase;                  /* 0x1C */
    Moby *lever;                /* 0x20 */
} BiteLeverData;

typedef struct StateMachine {
    char pad_00[0x0C];
    BiteLeverData *data;             /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct GBP_BiteLever {
    char pad_00[0x04];
    StateMachine *machine;      /* 0x04 */
} GBP_BiteLever;

static __inline__ void AddScaled(VEC3 *out, const VEC4 *base, const VEC4 *direction, float scale)
{
    out->x = base->x + direction->x * scale;
    out->y = base->y + direction->y * scale;
    out->z = base->z + direction->z * scale;
}

void GetBiteLeverPos__13GBP_BiteLeverP4VEC3P4Moby(GBP_BiteLever *self, VEC3 *out, Moby *lever)
{
    BiteLeverData *data = self->machine->data;

    if (lever == 0) {
        lever = data->lever;
    }
    AddScaled(out, &lever->pos, &lever->forward, -0.5f);
}
