/* SCRNWRENCH_Init__Fv -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Links the five wrench power entries into a ring and shows the wrench widget.
 */

struct WrenchPowerEntry {
    struct WrenchPowerEntry *next;  /* 0x00 */
    char pad_04[8];
    unsigned int gadget;            /* 0x0C */
};

extern struct WrenchPowerEntry D_L01_002670B0[];

extern int HUD_SetWidgetVisibility__FUib(unsigned int widget, int visible);

void SCRNWRENCH_Init__Fv(void)
{
    unsigned int i;

    for (i = 0; i < 5; i++) {
        struct WrenchPowerEntry *next = &D_L01_002670B0[(i + 1) % 5];

        D_L01_002670B0[i].next = next;
    }
    HUD_SetWidgetVisibility__FUib(0x31, 1);
}
