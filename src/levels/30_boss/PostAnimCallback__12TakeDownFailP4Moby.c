/* PostAnimCallback__12TakeDownFailP4Moby -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the animation translator's step after animating and draws the button
 * prompt over the player.
 */

typedef struct Moby Moby;
typedef struct MATRIX4 MATRIX4;

typedef struct PLAYER {
    float matrix[4][4];             /* 0x00 */
} PLAYER;

typedef struct ButtonConfig {
    float start;                    /* 0x0 */
    float end;                      /* 0x4 */
} ButtonConfig;

typedef struct StealthTakeDownButtonData {
    unsigned char buttons[4];       /* 0x0 */
    float scale;                    /* 0x4 */
    unsigned char current;          /* 0x8 */
    unsigned char failed;           /* 0x9 */
    char pad_0A[6];
} StealthTakeDownButtonData;

typedef struct AnimTranslator {
    char pad_00[0x68];
} AnimTranslator;

typedef struct TakeDownFailData {
    AnimTranslator translator;          /* 0x00 */
    StealthTakeDownButtonData buttons;  /* 0x68 */
} TakeDownFailData;

typedef struct StateMachine {
    char pad_00[0xC];
    TakeDownFailData *data;         /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;                     /* 0x0 */
    StateMachine *machine;          /* 0x4 */
} State;

extern PLAYER *g_pActivePlayer;
extern ButtonConfig D_L30_00298C40;
extern void AnimTranslator_PostAnim__FP14AnimTranslatorP4MobyP7MATRIX4(AnimTranslator *translator, Moby *moby, MATRIX4 *matrix);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void StealthTakeDownButtonData_Draw__FP25StealthTakeDownButtonDataPC7MATRIX4fPCQ221StealthTakeDownConfig12ButtonConfigb(
    StealthTakeDownButtonData *buttons, const void *matrix, float time, const ButtonConfig *config, int visible);

void PostAnimCallback__12TakeDownFailP4Moby(State *self, Moby *moby)
{
    TakeDownFailData *data = self->machine->data;
    PLAYER *player;

    AnimTranslator_PostAnim__FP14AnimTranslatorP4MobyP7MATRIX4(&data->translator, moby, 0);
    player = g_pActivePlayer;
    StealthTakeDownButtonData_Draw__FP25StealthTakeDownButtonDataPC7MATRIX4fPCQ221StealthTakeDownConfig12ButtonConfigb(
        &data->buttons, player, MOBY_GetMobyAnimTime__FPC4Moby(moby), &D_L30_00298C40, 1);
}
