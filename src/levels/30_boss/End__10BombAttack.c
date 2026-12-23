/* End__10BombAttack -- 244 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the bomb attack: destroys the remaining bombs, stops the lines and tells
 * the fight controller after every third attack.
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

extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void Line_Stop__FP10Line_Group(Line_Group *lines);
extern void FinalBossFightController_NotifySuitDeactivating__FP4Moby(Moby *moby);

void End__10BombAttack(BombAttack *self)
{
    Moby *moby = self->context->moby;
    BombAttackData *data = self->context->data;
    SuitState *state = moby->state;

    {
        int i;

        for (i = 0; i < data->bombCount; i++) {
            if (data->bombs[i] != 0)
                MOBY_DestroyMoby__FP4MobybN21(data->bombs[i], 1, 1, 1);
        }
    }
    {
        int i;

        for (i = 0; i < data->lineCount; i++) {
            Line_Stop__FP10Line_Group(&data->lines[i]);
            Line_Stop__FP10Line_Group(&data->glowLines[i]);
        }
    }

    state->attackCount++;
    if (state->attackCount >= 3) {
        FinalBossFightController_NotifySuitDeactivating__FP4Moby(moby->params->controller);
        state->attackCount = 0;
    }
    state->attacking = 0;
}
