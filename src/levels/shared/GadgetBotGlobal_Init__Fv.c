/* GadgetBotGlobal_Init__Fv -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Walks the three 0x24-byte section entries of the gadget-bot table and
 * locks each section by its first word.
 *
 * Adapted from rac5-sm-decomp src/levels/10_quodrona/LEVEL_10_18E018.c.
 */

typedef struct {
    int f00;            /* 0x00 */
    char pad04[0x20];   /* 0x04 */
} GadgetBotSection;     /* size 0x24 */

extern GadgetBotSection D_L01_002B4ED0[];
extern void GadgetBotGlobal_SetSectionLocked__FbUiUi(int locked, unsigned int a, int value);

void GadgetBotGlobal_Init__Fv(void)
{
    GadgetBotSection *p = D_L01_002B4ED0;
    GadgetBotSection *end = p + 3;

    do {
        GadgetBotGlobal_SetSectionLocked__FbUiUi(0, 0, p->f00);
        p++;
    } while (p < end);
}
