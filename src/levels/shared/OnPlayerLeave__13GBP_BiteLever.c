/* OnPlayerLeave__13GBP_BiteLever -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Chooses the state of the bot when the player leaves it: the default one if
 * it holds a toggle lever, otherwise it goes on holding the lever by itself.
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

struct Controller {
    char pad_00[0x24];
    char machine[0xD0 - 0x24];  /* 0x24 */
    char state_D0[0x204 - 0xD0]; /* 0xD0 */
    int field_204;              /* 0x204 */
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

extern int GadgetBotLever_DearLeverAreYouAToggleLeverQuestionMark__FP4Moby(Moby *lever);
extern void *GetDesiredStateDefault__12StateMachine(void *self);

void *OnPlayerLeave__13GBP_BiteLever(GBP_BiteLever *self)
{
    BiteLeverData *data = self->machine->data;
    Controller *controller = self->machine->moby->controller;

    if (data->lever != 0
        && GadgetBotLever_DearLeverAreYouAToggleLeverQuestionMark__FP4Moby(data->lever)) {
        return GetDesiredStateDefault__12StateMachine(controller->machine);
    }
    controller->field_204 = 1;
    return controller->state_D0;
}
