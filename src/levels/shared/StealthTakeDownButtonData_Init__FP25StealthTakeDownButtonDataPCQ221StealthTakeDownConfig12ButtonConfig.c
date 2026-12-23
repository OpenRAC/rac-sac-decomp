/* StealthTakeDownButtonData_Init__FP25StealthTakeDownButtonDataPCQ221StealthTakeDownConfig12ButtonConfig -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the button prompt of a stealth takedown and picks its four buttons.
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

extern void func_L01_1211E8(unsigned char *buttons, unsigned int count);

void StealthTakeDownButtonData_Init__FP25StealthTakeDownButtonDataPCQ221StealthTakeDownConfig12ButtonConfig(
    StealthTakeDownButtonData *self, const void *config)
{
    self->scale = 1.0f;
    self->failed = 0;
    self->current = 0;
    self->unk_0A = 0;
    self->unk_0B = 1;
    self->unk_0C = 4;
    func_L01_1211E8(self->buttons, 4);
}
