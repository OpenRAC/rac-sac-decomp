/* Begin__23AmoeboidSmall_Suspended -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the suspended state of the small amoeboid: clears the state data,
 * switches the navigation mode and blends the moby into the configured
 * animation from a random start.
 */

typedef struct Navigate {
    char pad_00[0x31];
    unsigned char mode_31;  /* 0x31 */
} Navigate;

typedef struct Moby {
    char pad_00[0x54];
    Navigate *navigate;     /* 0x54 */
} Moby;

typedef struct StateData {
    int unk_00;
    unsigned char unk_04;
} StateData;

typedef struct StateMachine {
    char pad_00[0xC];
    StateData *data;        /* 0x0C */
    Moby *moby;             /* 0x10 */
} StateMachine;

typedef struct AmoeboidSmallSuspendedConfig {
    unsigned int anim;      /* 0x00 */
} AmoeboidSmallSuspendedConfig;

typedef struct AmoeboidSmall_Suspended {
    int unk_00;
    StateMachine *machine;  /* 0x04 */
    int unk_08;
    const AmoeboidSmallSuspendedConfig *config;  /* 0x0C */
} AmoeboidSmall_Suspended;

extern void MOBY_BlendMobyAnimRandStart__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);

void Begin__23AmoeboidSmall_Suspended(AmoeboidSmall_Suspended *self)
{
    Moby *moby = self->machine->moby;
    StateData *data = self->machine->data;
    Navigate *navigate = moby->navigate;

    data->unk_00 = 0;
    data->unk_04 = 0;
    navigate->mode_31 = 3;
    MOBY_BlendMobyAnimRandStart__FP4MobyUifbT3f(moby, self->config->anim, 0.125f, 0, 1, 0.0f);
}
