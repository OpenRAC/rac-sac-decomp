/* SCRNHELPCONTROLS_Init__Fv -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares the controls help screen: sends the background pictures to its texture, then
 * asks for the one that follows the current control scheme's number.
 */

typedef struct GlobalVars {
    char pad_00[0x3C];
    int controlScheme;              /* 0x3C */
} GlobalVars;

extern GlobalVars *pGV;
extern unsigned int GetPAKFile__Fv(void);

extern int BACKG_TEXTSTREAMER_RegisterTarget__FUiUiPUc(unsigned int target, unsigned int file,
                                                       unsigned char *buffer);

extern int BACKG_TEXTSTREAMER_RequestLoad__FUiUi(unsigned int target, unsigned int picture);

void SCRNHELPCONTROLS_Init__Fv(void)
{
    BACKG_TEXTSTREAMER_RegisterTarget__FUiUiPUc(0, GetPAKFile__Fv(), 0);
    BACKG_TEXTSTREAMER_RequestLoad__FUiUi(0, pGV->controlScheme + 1);
}
