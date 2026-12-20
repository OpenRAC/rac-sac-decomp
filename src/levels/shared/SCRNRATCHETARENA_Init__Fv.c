/* SCRNRATCHETARENA_Init__Fv -- 288 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ratchet arena screen init: resets the prompt, lays out the font window from a
 * HUD bounding box, grabs the map buffer, registers streaming targets and
 * clears the buffer.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0D4A50.c.
 */

struct tFontPrintWindowData {
    char pad_00[0x20];
    int flags_20;
    char pad_24[0x39 - 0x24];
    unsigned char b_39;
};

extern struct tFontPrintWindowData D_L01_003A9318;
extern char D_L01_003A926D;
extern char *D_L01_00263758;

extern void HUD_PromptResetAndInit__Fb(int value);
extern void HUDSOUND_Play__F9eHUDSOUND(int a);
extern void HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int id, void *buf, float f);
extern int GetCenterX__17HUD_BoundingBox16(void *buf);
extern int GetCenterY__17HUD_BoundingBox16(void *buf);
extern int GetWidth__17HUD_BoundingBox16(void *buf);
extern int GetHeight__17HUD_BoundingBox16(void *buf);
extern void HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(struct tFontPrintWindowData *s, short a, short b, short c, short d, unsigned int e);
extern char *GAMEMAP_GetMapBuffer__F19eGAMEMAP_SLOTBUFFER(int slot);
extern void BACKG_TEXTSTREAMER_RegisterTarget__FUiUiPUc(unsigned int a, unsigned int b, unsigned char *c);
extern void *memset(void *p, int c, unsigned int n);
extern void func_L01_0A2170(void);

void SCRNRATCHETARENA_Init__Fv(void)
{
    float buf[4];
    short x;
    short y;
    short z;
    struct tFontPrintWindowData *s;

    HUD_PromptResetAndInit__Fb(0);
    D_L01_003A926D = 0;
    HUDSOUND_Play__F9eHUDSOUND(6);
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0xBA, buf, 0.0f);
    s = &D_L01_003A9318;
    x = GetCenterX__17HUD_BoundingBox16(buf);
    y = GetCenterY__17HUD_BoundingBox16(buf);
    z = GetWidth__17HUD_BoundingBox16(buf);
    HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(s, x, y, z, (short)GetHeight__17HUD_BoundingBox16(buf), 0x40602020);
    s->flags_20 |= 0x840;
    s->b_39 = 0;
    D_L01_00263758 = GAMEMAP_GetMapBuffer__F19eGAMEMAP_SLOTBUFFER(1);
    BACKG_TEXTSTREAMER_RegisterTarget__FUiUiPUc(0, 1, (unsigned char *)0);
    BACKG_TEXTSTREAMER_RegisterTarget__FUiUiPUc(1, 1, (unsigned char *)0x10000);
    memset(D_L01_00263758, 0, 0x20000);
    func_L01_0A2170();
}
