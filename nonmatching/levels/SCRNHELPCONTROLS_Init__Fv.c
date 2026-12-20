/* SCRNHELPCONTROLS_Init__Fv -- 68 bytes. LEVEL1.REL 0x09C388 (30 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x22; 3 of 17 words differ.
 * Calls and arguments match. The only difference is register allocation for
 * the global-pointer load: retail puts the high address half in one
 * register and the loaded pointer in another, and the attempt has the two
 * swapped, which carries through the following field load and the call
 * argument setup.
 *
 * Registers the help-controls background text-streamer target using the pak
 * file, then requests the next background load, one past the value stored
 * in the global state.
 *
 * Reopen by dropping the local g and reading the global directly in the
 * second argument expression, so the load is not held in a named temporary.
 * The increment is already folded into that call, so this is the remaining
 * variant to try. Also check whether a sibling Init function that matches
 * shows the original local-versus-direct form.
 */
struct HelpGlobals {
    char pad_00[0x3C];
    int w3C;                /* 0x3C */
};

extern struct HelpGlobals *pGV;

extern unsigned int GetPAKFile__Fv(void);
extern void BACKG_TEXTSTREAMER_RegisterTarget__FUiUiPUc(unsigned int a, unsigned int b, unsigned char *c);
extern void BACKG_TEXTSTREAMER_RequestLoad__FUiUi(unsigned int a, unsigned int b);

void SCRNHELPCONTROLS_Init__Fv(void)
{
    struct HelpGlobals *g;

    BACKG_TEXTSTREAMER_RegisterTarget__FUiUiPUc(0, GetPAKFile__Fv(), 0);
    g = pGV;
    BACKG_TEXTSTREAMER_RequestLoad__FUiUi(0, g->w3C + 1);
}
