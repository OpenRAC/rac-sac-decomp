/* Begin__26StaticMidge_FallIntoCombat -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares the fall: sets flags on the midge and on its slot of the enemy controller
 * and resets the fall data.
 */

/* One attack slot of the enemy controller. */
typedef struct AttackSlot {
    char pad_00[0x1A];
    unsigned short flags;           /* 0x1A */
    char pad_1C[4];
} AttackSlot;

typedef struct ControllerData {
    AttackSlot slots[12];           /* 0x00 */
} ControllerData;

typedef struct ControllerMoby {
    char pad_00[0x58];
    ControllerData *data;           /* 0x58 */
} ControllerMoby;

typedef struct Navigate {
    char pad_00[0x38];
    ControllerMoby *controller;     /* 0x38 */
} Navigate;

typedef struct StaticMidgeVars {
    char pad_00[0x53];
    unsigned char slot;             /* 0x53 */
} StaticMidgeVars;

typedef struct { float x, y, z; } VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[9];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    Navigate *params;               /* 0x54 */
    StaticMidgeVars *state;         /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
} Moby;

typedef struct FallData {
    float speed;                    /* 0x00 */
    unsigned char phase;            /* 0x04 */
    unsigned char done;             /* 0x05 */
} FallData;

typedef struct StateContext {
    char pad_00[0xC];
    FallData *data;                 /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateContext;

typedef struct StaticMidge_FallIntoCombat {
    char pad_00[4];
    StateContext *context;          /* 0x04 */
} StaticMidge_FallIntoCombat;

/* The slot of an enemy in the data of its controller. */
static __inline__ AttackSlot *GetSlot(ControllerMoby *controller, unsigned int slot)
{
    return &controller->data->slots[slot];
}

void Begin__26StaticMidge_FallIntoCombat(StaticMidge_FallIntoCombat *self)
{
    Moby *moby = self->context->moby;
    FallData *data = self->context->data;
    StaticMidgeVars *vars = moby->state;
    Navigate *navigate = moby->params;

    moby->flags |= 0x430;
    if (vars->slot != 0xFF) {
        GetSlot(navigate->controller, vars->slot)->flags |= 4;
    }
    data->done = 0;
    data->speed = 0.0f;
    data->phase = 0;
}
