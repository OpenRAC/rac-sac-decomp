/* ExpatGuard_Update__FP4Mobyf -- 268 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates a guard: swaps its model when the cheat is switched, captures Clank
 * unless its state forbids it, and runs the state machine.
 */

typedef struct State {
    char pad_00[0x18];
} State;

typedef struct StateMachine {
    State *first;                           /* 0x00 */
    State *current;                         /* 0x04 */
} StateMachine;

typedef struct VMethod {
    short delta;
    short index;
    void (*func)();
} VMethod;

typedef struct ApeObj {
    char pad_00[0xC];
    const VMethod *vtbl;                    /* 0x0C */
} ApeObj;

typedef struct MobyForm {
    char pad_00[4];
    void *model;                            /* 0x04 */
    char pad_08[0x2C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                        /* 0x04 */
} MobyType;

typedef struct GuardData {
    char pad_00[0x28];
    StateMachine machine;                   /* 0x028 */
    char pad_30[0x50];
    float timer;                            /* 0x080 */
    char pad_84[0x1C];
    unsigned char canCapture;               /* 0x0A0 */
    char pad_A1[0xA7];
    State state_148;                        /* 0x148 */
    State state_160;                        /* 0x160 */
    State state_178;                        /* 0x178 */
    char pad_190[0x24];
    State state_1B4;                        /* 0x1B4 */
    char pad_1CC[0x74];
    State state_240;                        /* 0x240 */
} GuardData;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                         /* 0x40 */
    unsigned char form;                     /* 0x44 */
    char pad_45[7];
    ApeObj *object;                         /* 0x4C */
    char pad_50[8];
    GuardData *state;                       /* 0x58 */
} Moby;

extern int CHEAT_IsActive__FUi(unsigned int cheat);
extern void ExpatGuard_CaptureClank__FP4Moby(Moby *moby);
extern void Update__12StateMachinef(StateMachine *self, float dt);

void ExpatGuard_Update__FP4Mobyf(Moby *moby, float dt)
{
    GuardData *data = moby->state;
    unsigned char oldForm = moby->form;
    StateMachine *machine;

    moby->form = CHEAT_IsActive__FUi(9) != 0;
    if (oldForm != moby->form && moby->object != 0) {
        ApeObj *object = moby->object;

        object->vtbl[9].func((char *)object + object->vtbl[9].delta, moby->type->forms[moby->form].model);
    }
    machine = &data->machine;
    if (data->canCapture && machine->current != &data->state_148 && machine->current != &data->state_160
        && machine->current != &data->state_178 && machine->current != &data->state_1B4
        && machine->current != &data->state_240) {
        ExpatGuard_CaptureClank__FP4Moby(moby);
    }
    if (data->timer != 0.0f) {
        data->timer -= 1.0f;
    }
    Update__12StateMachinef(machine, dt);
}
