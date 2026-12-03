/* Run the existing handlers in their original order. */

extern void HUD_FontSetColor__FUi(void *);
extern void HUD_FontPrintCenterScaled__FssPCcff(float, float, short, short, int);
extern int GetStr__Fi(int);

void CLANK_MissionFailedText__FPv(void)
{
    int value1;

    HUD_FontSetColor__FUi(0xff0000ff);
    value1 = GetStr__Fi(0x3a6);
    HUD_FontPrintCenterScaled__FssPCcff(1.5,1.5,0xf0,0x88,(long)value1);
    HUD_FontSetColor__FUi(0xffffffff);
}
