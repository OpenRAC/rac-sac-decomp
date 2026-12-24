/* ChangeSubstate__23ExpatGondola_ChargeShotUi -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Changes the substate of the charge shot: stops the enemy and starts the
 * charging animation, or starts the shooting animation.
 */

typedef struct Moby Moby;

typedef struct Navigate {
    char pad_00[8];
    float unk_08;
    float unk_0C;
    char pad_10[0xC];
    float unk_1C;
    float unk_20;
    float unk_24;
} Navigate;

typedef struct ExpatGondolaContent {
    char pad_00[0x58];
    Navigate navigate;              /* 0x58 */
} ExpatGondolaContent;

struct Moby {
    char pad_00[0x58];
    ExpatGondolaContent *content;   /* 0x58 */
};

typedef struct ChargeShotData {
    unsigned char fired;            /* 0x00 */
    char pad_01[3];
    unsigned int substate;          /* 0x04 */
} ChargeShotData;

typedef struct StateMachine {
    char pad_00[0xC];
    ChargeShotData *data;           /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct ExpatGondola_ChargeShot {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
    int unk_08;
    void *desired;                  /* 0x0C */
} ExpatGondola_ChargeShot;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend,
                                               int restart, int loop, float start);

static __inline__ void StopNavigate(Navigate *navigate)
{
    navigate->unk_1C = 0.0f;
    navigate->unk_24 = 0.0f;
    navigate->unk_20 = 0.0f;
    navigate->unk_08 = 0.0f;
    navigate->unk_0C = 0.0f;
}

void ChangeSubstate__23ExpatGondola_ChargeShotUi(ExpatGondola_ChargeShot *self, unsigned int substate)
{
    Moby *moby = self->machine->moby;
    ChargeShotData *data = self->machine->data;
    ExpatGondolaContent *content = moby->content;

    switch (substate) {
    case 0:
        StopNavigate(&content->navigate);
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0xE, 0.12f, 0, 1, 0.0f);
        break;
    case 1:
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0xF, 0.12f, 0, 1, 0.0f);
        break;
    }
    data->substate = substate;
}
