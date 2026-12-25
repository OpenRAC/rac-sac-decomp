/* CanActivate__12GBM_GoToIdle -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the bot can go back to idling: it needs a target that is not a
 * gadget bot and must not already be in one of the two states this one leads to.
 */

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
    char pad_00[0x24];
    void *current;              /* 0x24 */
    char pad_28[0x34 - 0x28];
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

int CanActivate__12GBM_GoToIdle(GBM_GoToIdle *self)
{
    Controller *controller = self->machine->moby->controller;
    Moby *target = controller->target;
    void *current;

    if (target == 0 || target->type->id == 0xA75103E8) {
        return 0;
    }
    current = controller->current;
    if (current == controller->state_44 || current == controller->state_34) {
        return 0;
    }
    return 1;
}
