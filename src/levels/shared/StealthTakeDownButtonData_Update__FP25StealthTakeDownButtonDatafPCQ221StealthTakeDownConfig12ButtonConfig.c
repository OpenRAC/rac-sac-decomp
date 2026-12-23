/* StealthTakeDownButtonData_Update__FP25StealthTakeDownButtonDatafPCQ221StealthTakeDownConfig12ButtonConfig -- 240 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Checks the pad while the prompt's time window is open: the right button
 * advances to the next one, a wrong button or a late press fails the takedown.
 */

typedef struct StealthTakeDownButtonData {
    unsigned char buttons[4];       /* 0x0 */
    float scale;                    /* 0x4 */
    unsigned char current;          /* 0x8 */
    unsigned char failed;           /* 0x9 */
    unsigned char unk_0A;           /* 0xA */
    unsigned char unk_0B;           /* 0xB */
    unsigned char unk_0C;           /* 0xC */
} StealthTakeDownButtonData;

typedef struct ButtonConfig {
    float start;                    /* 0x0 */
    float end;                      /* 0x4 */
} ButtonConfig;

typedef struct ButtonInfo {
    unsigned int mask;              /* 0x0 */
    int unk_04;                     /* 0x4 */
} ButtonInfo;

typedef struct PLAYER {
    char pad_00[0x98];
    unsigned int buttonsPressed;    /* 0x98 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern ButtonInfo D_L01_002AE988[];
extern unsigned int CONTROLLER_GetButtonsPressed__FUi(unsigned int pad);

void StealthTakeDownButtonData_Update__FP25StealthTakeDownButtonDatafPCQ221StealthTakeDownConfig12ButtonConfig(
    StealthTakeDownButtonData *self, float time, const ButtonConfig *config)
{
    PLAYER *player = g_pActivePlayer;

    if (!self->failed && self->current < 4) {
        if (time <= config->end) {
            if (time >= config->start) {
                ButtonInfo *info = &D_L01_002AE988[self->buttons[self->current]];
                unsigned int pressed = CONTROLLER_GetButtonsPressed__FUi(0x20) & 0xF0;
                unsigned int mask = info->mask;

                if (pressed & ~mask) {
                    self->failed = 1;
                } else if (pressed & mask) {
                    player->buttonsPressed &= ~mask;
                    self->scale = 1.0f;
                    self->unk_0A = 0;
                    self->current++;
                }
            }
        } else {
            self->failed = 1;
        }
    }
}
