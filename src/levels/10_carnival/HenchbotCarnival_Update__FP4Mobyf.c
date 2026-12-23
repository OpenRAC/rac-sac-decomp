/* HenchbotCarnival_Update__FP4Mobyf -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts the timer down, runs the state machine and, unless the henchbot is in one
 * particular state, updates what it has detected.
 */

typedef struct State {
    struct State *next;             /* 0x00 */
    struct State *previous;         /* 0x04 */
    const void *vtbl;               /* 0x08 */
} State;

typedef struct StateMachine {
    State *first;                   /* 0x00 */
    State *current;                 /* 0x04 */
    State *previous;                /* 0x08 */
    void *owner;                    /* 0x0C */
    struct Moby *moby;              /* 0x10 */
} StateMachine;

typedef struct HenchbotCarnivalParams {
    char pad_00[0x34];
    struct Moby *alert;             /* 0x34 */
} HenchbotCarnivalParams;

typedef struct HenchbotCarnivalContent {
    char pad_00[0x40];
    char alertData[0x18];           /* 0x40 */
    StateMachine machine;           /* 0x58 */
    char pad_6C[0xC];
    State unk_78;                   /* 0x78 */
} HenchbotCarnivalContent;

typedef struct Moby {
    float matrix[4][4];             /* 0x00 */
    char pad_40[0x14];
    HenchbotCarnivalParams *params; /* 0x54 */
    HenchbotCarnivalContent *content;   /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float unk_70;                   /* 0x70 */
} Moby;

extern const char D_L10_002AE598[];
extern void Update__12StateMachinef(StateMachine *machine, float dt);
extern int Alert_UpdateDetection__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4Ui(Moby *alert,
    Moby *moby, const void *config, void *data, const void *matrix, unsigned int level);
extern void HenchbotCarnival_Moved__FP4Moby(Moby *self);

void HenchbotCarnival_Update__FP4Mobyf(Moby *self, float dt)
{
    HenchbotCarnivalParams *params = self->params;
    HenchbotCarnivalContent *content = self->content;
    StateMachine *machine;

    if (self->unk_70 >= 0.0f)
        self->unk_70 -= 1.0f;

    machine = &content->machine;
    Update__12StateMachinef(machine, dt);
    if (machine->current != &content->unk_78) {
        Alert_UpdateDetection__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4Ui(params->alert,
            self, D_L10_002AE598, content->alertData, self->matrix, 2);
        if (self->flags & 1)
            HenchbotCarnival_Moved__FP4Moby(self);
    }
}
