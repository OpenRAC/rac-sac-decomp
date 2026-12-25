/* End__21NightWatchmanTakeDown -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Leaves the take down. When it was not completed the watchman gets his normal
 * colour back, and the mission fails if his parameters ask for it.
 */

typedef struct CLANK CLANK;

typedef struct NightWatchmanParams {
    char pad_00[0x44];
    unsigned char failOnEscape;             /* 0x44 */
} NightWatchmanParams;

typedef struct NightWatchmanState {
    char pad_00[0x89];
    unsigned char field_89;                 /* 0x89 */
} NightWatchmanState;

typedef struct Moby {
    char pad_00[0x54];
    NightWatchmanParams *params;            /* 0x54 */
    NightWatchmanState *state;              /* 0x58 */
    char pad_5C[0x10];
    unsigned int color;                     /* 0x6C */
} Moby;

typedef struct TakeDownData {
    char pad_00[0x74];
    unsigned char failed;                   /* 0x74 */
} TakeDownData;

typedef struct StateMachine {
    void *first;                            /* 0x00 */
    void *current;                          /* 0x04 */
    void *previous;                         /* 0x08 */
    TakeDownData *data;                     /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct NightWatchmanTakeDown {
    void *vtable;                           /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
} NightWatchmanTakeDown;

extern CLANK *g_pActivePlayer;
extern void End__13EnemyTakeDown(NightWatchmanTakeDown *self);
extern void CLANK_MissionFailed__FP5CLANKP4Mobyi(CLANK *clank, Moby *moby, int text);
extern void Level01MuseumHelpManager_SetStealthTakeDownFailed__Fv(void);

void End__21NightWatchmanTakeDown(NightWatchmanTakeDown *self)
{
    TakeDownData *data;
    Moby *moby;
    NightWatchmanParams *params;
    NightWatchmanState *state;

    End__13EnemyTakeDown(self);
    data = self->machine->data;
    moby = self->machine->moby;
    params = moby->params;
    state = moby->state;
    if (data->failed) {
        moby->color = 0xFFAAAAAA;
        state->field_89 = 1;
        if (params->failOnEscape) {
            CLANK_MissionFailed__FP5CLANKP4Mobyi(g_pActivePlayer, 0, -1);
            Level01MuseumHelpManager_SetStealthTakeDownFailed__Fv();
        }
    }
}
