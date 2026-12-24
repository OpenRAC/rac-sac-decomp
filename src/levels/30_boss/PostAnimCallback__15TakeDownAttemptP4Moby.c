/* PostAnimCallback__15TakeDownAttemptP4Moby -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the button prompt over the player while the take-down can still be
 * answered.
 */

struct Moby;
struct MATRIX4;
struct PLAYER;                      /* begins with its MATRIX4 */
struct ButtonConfig;

typedef struct StealthTakeDownButtonData {
    char pad_00[0x60];
    unsigned char succeeded;        /* 0x60 */
    char pad_61[3];
    float timer;                    /* 0x64 */
} StealthTakeDownButtonData;

typedef struct StateMachine {
    char pad_00[0xC];
    StealthTakeDownButtonData *button; /* 0x0C */
} StateMachine;

typedef struct State {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
} State;

extern struct PLAYER *g_pActivePlayer;
extern const struct ButtonConfig D_L30_00298C38;
extern float MOBY_GetMobyAnimTime__FPC4Moby(const struct Moby *moby);
extern void StealthTakeDownButtonData_Draw__FP25StealthTakeDownButtonDataPC7MATRIX4fPCQ221StealthTakeDownConfig12ButtonConfigb(
    StealthTakeDownButtonData *button, const struct MATRIX4 *matrix, float time,
    const struct ButtonConfig *config, int visible);

void PostAnimCallback__15TakeDownAttemptP4Moby(State *self, struct Moby *moby)
{
    struct PLAYER *player = g_pActivePlayer;
    StealthTakeDownButtonData *button = self->machine->button;

    if (button->timer < 0.0f && !button->succeeded) {
        StealthTakeDownButtonData_Draw__FP25StealthTakeDownButtonDataPC7MATRIX4fPCQ221StealthTakeDownConfig12ButtonConfigb(
            button, (const struct MATRIX4 *)player, MOBY_GetMobyAnimTime__FPC4Moby(moby), &D_L30_00298C38, 1);
    }
}
