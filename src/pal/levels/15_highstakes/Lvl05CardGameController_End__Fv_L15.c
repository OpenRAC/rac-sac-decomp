/* Lvl05CardGameController_End__Fv -- 144 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Ends the card game: awards its skill point when it is not marked yet, requests
 * movie 3 and sets a flag of the controller. The result of the movie request is not used.
 */

struct AglMovie;

typedef struct Moby {
    char pad_00[0x64];
    unsigned int flags; /* 0x64 */
} Moby;

extern Moby *D_L15_0025A1F4;
extern unsigned char g_skillPointTempData[];

extern void HUD_oneLiner__FPCcUi(const char *text, unsigned int id);
extern void GLOBAL_SetFlagBit__FUiUcUc(unsigned int index, unsigned char value, unsigned char bit);
extern void Lvl05CardGameController_MovieFinishedCB__FPv(void *data);
extern struct AglMovie *VID_MovieRequest__FUibPFPv_vPviT1(unsigned int movie, unsigned char flag, void (*callback)(void *),
    void *data, int arg, unsigned char last);

void Lvl05CardGameController_End__Fv(void)
{
    Moby *self = D_L15_0025A1F4;

    if (g_skillPointTempData[13] != 0x80) {
        HUD_oneLiner__FPCcUi(0, 0x765);
        GLOBAL_SetFlagBit__FUiUcUc(27, 0xFF, 5);
        g_skillPointTempData[13] = 0x40;
    }
    VID_MovieRequest__FUibPFPv_vPviT1(3, 1, Lvl05CardGameController_MovieFinishedCB__FPv, 0, 0, 1);
    self->flags |= 0x10;
}
