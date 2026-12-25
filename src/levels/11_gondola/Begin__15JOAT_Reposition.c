/* Begin__15JOAT_Reposition -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts moving to a new place: chooses the attack that will follow and draws a value between
 * the two ranges of its configuration.
 */

typedef struct JoatMove {
    int move;                                   /* 0x00 */
    int range;                                  /* 0x04 */
    float unk_08;                               /* 0x08 */
    unsigned char ready;                        /* 0x0C */
    int punchDelay;                             /* 0x10 */
} JoatMove;

typedef struct JoatState {
    char pad_00[0x20];
    void *nextAttack;                           /* 0x20 */
    char pad_24[0x8];
    float strafeX;                              /* 0x2C */
    float strafeZ;                              /* 0x30 */
} JoatState;

typedef struct Moby {
    char pad_00[0x58];
    JoatState *state;                           /* 0x58 */
} Moby;

typedef struct StateContext {
    char pad_00[0xC];
    JoatMove *move;                             /* 0x0C */
    Moby *moby;                                 /* 0x10 */
} StateContext;

typedef struct JOAT_Reposition {
    void *next;                                 /* 0x00 */
    StateContext *context;                      /* 0x04 */
    const void *vtable;                         /* 0x08 */
    unsigned char enabled;                      /* 0x0C */
} JOAT_Reposition;

typedef struct AttkConfig {
    float minRange;                             /* 0x00 */
    float maxRange;                             /* 0x04 */
    float margin;                               /* 0x08 */
} AttkConfig;

extern int rand(void);
extern void *JackOfAllTrades_GetNextAttackState__FP4Moby(Moby *moby);
extern AttkConfig *GetAttkConfig__15JOAT_Reposition(JOAT_Reposition *self);

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * ((float)rand() * (1.0f / 2147483648.0f));
}

void Begin__15JOAT_Reposition(JOAT_Reposition *self)
{
    Moby *moby = self->context->moby;
    JoatMove *move = self->context->move;
    JoatState *state = moby->state;
    AttkConfig *config;

    move->move = 0;
    move->ready = 0;
    state->strafeX = 0.0f;
    state->strafeZ = 0.0f;
    state->nextAttack = JackOfAllTrades_GetNextAttackState__FP4Moby(moby);
    config = GetAttkConfig__15JOAT_Reposition(self);
    move->unk_08 = RandomRange(config->minRange, config->maxRange);
    move->punchDelay = 0;
    move->range = 2;
}
