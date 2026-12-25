/* CanActivate__14GBM_GoToTarget -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the bot has a target more than half a unit away horizontally.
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
    char pad_00[0x88];
    Moby *target;               /* 0x88 */
};

typedef struct StateMachine {
    char pad_00[0x0C];
    void *data;                      /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct GBM_GoToTarget {
    char pad_00[0x04];
    StateMachine *machine;      /* 0x04 */
} GBM_GoToTarget;

int CanActivate__14GBM_GoToTarget(GBM_GoToTarget *self)
{
    Moby *moby = self->machine->moby;
    Moby *target = moby->controller->target;
    int result = 0;

    if (target != 0) {
        float dx = target->pos.x - moby->pos.x;
        float dz = target->pos.z - moby->pos.z;

        if (dx * dx + dz * dz > 0.25f) {
            result = 1;
        }
    }
    return result;
}
