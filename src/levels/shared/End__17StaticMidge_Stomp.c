/* End__17StaticMidge_Stomp -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the stomp: marks it as done, takes the midge out of its attack mode and
 * lets the enemy controller resume the chase.
 */

typedef struct Moby Moby;

typedef struct MidgeParams {
    char pad_00[0x38];
    Moby *controller;           /* 0x38 */
} MidgeParams;

typedef struct MidgeState {
    char pad_00[0x53];
    unsigned char member;       /* 0x53 */
} MidgeState;

struct Moby {
    char pad_00[0x45];
    unsigned char mode;         /* 0x45 */
    char pad_46[0xE];
    MidgeParams *params;        /* 0x54 */
    MidgeState *state;          /* 0x58 */
};

typedef struct StateContext {
    char pad_00[0x10];
    Moby *moby;                 /* 0x10 */
} StateContext;

typedef struct StaticMidge_Stomp {
    int unk_00;
    StateContext *context;      /* 0x04 */
    char pad_08[0x30];
    unsigned char stomping;     /* 0x38 */
    int done;                   /* 0x3C */
} StaticMidge_Stomp;

extern void EnemyController_StartChase__FP4MobyUi(Moby *controller, unsigned int member);
extern void End__10BasicChase(void *self);

void End__17StaticMidge_Stomp(StaticMidge_Stomp *self)
{
    Moby *moby = self->context->moby;
    MidgeParams *params = moby->params;
    MidgeState *state = moby->state;

    self->done = 1;
    self->stomping = 0;
    moby->mode = 0;
    EnemyController_StartChase__FP4MobyUi(params->controller, state->member);
    End__10BasicChase(self);
}
