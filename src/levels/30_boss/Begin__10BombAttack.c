/* Begin__10BombAttack -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the bomb attack: clears the attack's transient data and the list of
 * bombs, then blends to the attack animation.
 */

typedef struct AnimSub {
    char pad_00[0x10];
    float speed;                    /* 0x10 */
} AnimSub;

typedef struct Line_Group { char pad_00[0x60]; } Line_Group;

typedef struct SuitState {
    char pad_00[0x58];
    int unk_58;
    char pad_5C[0x84 - 0x5C];
    int attackCount;                /* 0x84 */
    unsigned char attacking;        /* 0x88 */
} SuitState;

typedef struct SuitParams {
    char pad_00[0x38];
    struct Moby *controller;        /* 0x38 */
} SuitParams;

typedef struct Moby {
    char pad_00[0x48];
    AnimSub *sub;                   /* 0x48 */
    char pad_4C[0x54 - 0x4C];
    SuitParams *params;             /* 0x54 */
    SuitState *state;               /* 0x58 */
} Moby;

typedef struct BombAttackData {
    char pad_00[0x78];
    Line_Group lines[30];           /* 0x0078 */
    Line_Group glowLines[30];       /* 0x0BB8 */
    char pad_16F8[0x19C8 - 0x16F8];
    int lineCount;                  /* 0x19C8 */
    int unk_19CC;
    int unk_19D0;
    int unk_19D4;
    Moby *bombs[21];                /* 0x19D8 */
    int unk_1A2C;
    char pad_1A30[0x1A58 - 0x1A30];
    int unk_1A58;
    int unk_1A5C;
    int bombCount;                  /* 0x1A60 */
    unsigned char unk_1A64;
    unsigned char unk_1A65;
} BombAttackData;

typedef struct StateContext {
    char pad_00[0xC];
    BombAttackData *data;           /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateContext;

typedef struct BombAttack {
    int unk_00;
    StateContext *context;          /* 0x04 */
} BombAttack;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned int anim, float blend, int a, int b, float start);

void Begin__10BombAttack(BombAttack *self)
{
    BombAttackData *data = self->context->data;
    Moby *moby = self->context->moby;
    int i;

    data->unk_1A64 = 1;
    data->unk_1A5C = 0;
    data->bombCount = 0;
    data->unk_1A65 = 0;
    data->unk_1A2C = 0;
    data->unk_19CC = 0;
    data->unk_1A58 = 0;
    data->lineCount = 0;
    data->unk_19D0 = 0;
    data->unk_19D4 = 0;
    for (i = 0; i < 21; i++)
        data->bombs[i] = 0;

    moby->state->unk_58 = 2;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 2, 0.125f, 0, 1, 0.0f);
    moby->sub->speed = 1.5f;
}
