/* CanActivate__28HenchbotHighStakes_BiteClank -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * The henchbot can attack Clank when he is close to it on the ground plane; an attack
 * that is already running may go on up to a larger distance.
 * The height difference is worked out first and then overwritten with zero.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby Moby;

typedef struct HenchbotHighStakes_BiteClank HenchbotHighStakes_BiteClank;

typedef struct HenchbotParams {
    char pad_00[0x4C];
    Moby *clank;                    /* 0x4C */
} HenchbotParams;

typedef struct StateMachine {
    void *first;                    /* 0x00 */
    HenchbotHighStakes_BiteClank *current;  /* 0x04 */
    void *previous;                 /* 0x08 */
    void *data;                     /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct HenchbotState {
    char pad_00[0x68];
    StateMachine machine;           /* 0x68 */
} HenchbotState;

struct Moby {
    char pad_00[0x30];
    VEC4 position;                  /* 0x30 */
    char pad_40[0x14];
    HenchbotParams *params;         /* 0x54 */
    HenchbotState *state;           /* 0x58 */
};

struct HenchbotHighStakes_BiteClank {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
};

static __inline__ void Subtract(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Dot(const VEC4 *a, const VEC4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

int CanActivate__28HenchbotHighStakes_BiteClank(HenchbotHighStakes_BiteClank *self)
{
    Moby *moby = self->machine->moby;
    HenchbotState *state = moby->state;
    Moby *clank = moby->params->clank;

    if (clank != 0) {
        VEC4 offset;
        float distanceSquared;

        Subtract(&offset, &moby->position, &clank->position);
        offset.y = 0.0f;
        distanceSquared = Dot(&offset, &offset);
        if (distanceSquared < 1.5f)
            return 1;
        if (state->machine.current == self && distanceSquared < 3.0f)
            return 1;
    }
    return 0;
}
