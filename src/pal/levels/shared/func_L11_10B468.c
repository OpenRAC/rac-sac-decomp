/* func_L11_10B468 -- 120 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Refreshes the fade overlay and counts a timer field down each frame; once
 * the timer passes zero it sets the state byte, reloads the timer and
 * switches the controller to context 2.
 *
 * Adapted from rac-sac-decomp src/levels/shared/func_L11_10B4E0.c.
 */

typedef struct {
    char pad_00[0x45];
    unsigned char state;        /* 0x45 */
    char pad_46[0x2A];
    float timer;                /* 0x70 */
} Obj;

extern void FADEOVERLAY_Refresh__FUiUcUcUcb(unsigned int color, unsigned char up, unsigned char down,
                                            unsigned char hold, int fade);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);

void func_L11_10B468(Obj *self)
{
    FADEOVERLAY_Refresh__FUiUcUcUcb(0xFF000000, 1, 0x20, 2, 0);
    self->timer = self->timer - 1.0f;
    if (self->timer <= 0.0f) {
        self->state = 3;
        self->timer = 25.0f;
        CONTROLLER_SetActiveContext__FUi(2);
    }
}
