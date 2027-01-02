/* func_L11_10B4E0 -- 128 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Refreshes the fade overlay, counts a timer field down each frame and, once
 * it reaches zero, sets a state byte from whether the active player's record
 * matches the record referenced by this object.
 */

typedef struct {
    unsigned int pad_00;
    unsigned int f04;           /* 0x04 */
} Ref54;

typedef struct {
    char pad_00[0x45];
    unsigned char state;        /* 0x45 */
    char pad_46[0x0E];
    Ref54 *ref54;               /* 0x54 */
    char pad_58[0x18];
    float timer;                /* 0x70 */
} Obj;

extern struct PLAYER *g_pActivePlayer;
extern void FADEOVERLAY_Refresh__FUiUcUcUcb(unsigned int color, unsigned char up, unsigned char down,
                                            unsigned char hold, int fade);

void func_L11_10B4E0(Obj *self)
{
    FADEOVERLAY_Refresh__FUiUcUcUcb(0, 0x19, 0x20, 2, 0);
    self->timer = self->timer - 1.0f;
    if (self->timer <= 0.0f) {
        if (*(unsigned int *)((char *)g_pActivePlayer + 0x260) == self->ref54->f04) {
            self->state = 4;
        } else {
            self->state = 0;
        }
    }
}
