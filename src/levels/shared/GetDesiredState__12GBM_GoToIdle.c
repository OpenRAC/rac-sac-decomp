/* GetDesiredState__12GBM_GoToIdle -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stays in this state until the bot faces the same way as its target, then
 * picks one of two follow-up states by the mode of the bot.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;            /* 0x30 */
} MobyType;

typedef struct Controller Controller;
typedef struct Moby Moby;

struct Moby {
    VEC4 right;                 /* 0x00 */
    VEC4 up;                    /* 0x10 */
    VEC4 forward;               /* 0x20 */
    VEC4 pos;                   /* 0x30 */
    MobyType *type;             /* 0x40 */
    char pad_44[0x45 - 0x44];
    unsigned char mode;         /* 0x45 */
    char pad_46[0x54 - 0x46];
    void *params;               /* 0x54 */
    Controller *controller;     /* 0x58 */
};

struct Controller {
    char pad_00[0x34];
    char state_34[0x10];        /* 0x34 */
    char state_44[0x10];        /* 0x44 */
    char pad_54[0x88 - 0x54];
    Moby *target;               /* 0x88 */
};

typedef struct StateMachine {
    char pad_00[0x0C];
    void *data;                      /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct GBM_GoToIdle {
    char pad_00[0x04];
    StateMachine *machine;      /* 0x04 */
} GBM_GoToIdle;

static __inline__ float Dot(const VEC4 *a, const VEC4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

void *GetDesiredState__12GBM_GoToIdle(GBM_GoToIdle *self)
{
    Moby *moby = self->machine->moby;
    Controller *controller = moby->controller;

    if (Dot(&moby->forward, &controller->target->forward) >= 0.99f) {
        if (moby->mode == 0) {
            return controller->state_44;
        }
        return controller->state_34;
    }
    return self;
}
