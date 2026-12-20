/* func_L01_0A68B8 -- 164 bytes. LEVEL1.REL 0x0A68B8 (30 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x7E; 2 of 41 words differ.
 * Structure, loads, calls and color selection match. The loop-end
 * comparison result is placed in a different temporary register in the
 * attempt than in retail. Mismatch class: register allocation.
 *
 * Walks the 65 skill-point entries and sets the color of each pause-menu
 * text subnode: highlighted when the entry's flag bit is set, grey
 * otherwise.
 *
 * Reopen with the loop written as a pointer-bounded loop or with the loop
 * counter and entry pointer declared in the other order, or when a sibling
 * loop over the same table shows how the original indexed it.
 */
struct tPAUSEMENU;

typedef struct {
    int flagRef;           /* 0x00: packed flag index (>>3) and bit (&7) */
    char pad04[0xC];       /* 0x04..0x0F */
} SkillPointEntry;

extern SkillPointEntry SCRNSKILLPOINT_info[];
extern struct tPAUSEMENU D_L01_003A9750;
extern int GLOBAL_GetFlagBit__FUiUc(unsigned int index, unsigned char bit);
extern void PAUSEMENU_SetTextSubnodeColor__FP10tPAUSEMENUUiUiUiUiUib(struct tPAUSEMENU *menu,
    unsigned int item, unsigned int a, unsigned int colour, unsigned int colour2,
    unsigned int shadow, int flag);

void func_L01_0A68B8(void)
{
    unsigned int i;
    SkillPointEntry *e;
    int value;
    unsigned int colour;

    e = SCRNSKILLPOINT_info;
    for (i = 0; i < 0x41; i++) {
        value = e->flagRef;
        e++;
        if (GLOBAL_GetFlagBit__FUiUc((value >> 3) + 0x18, value & 7) != 0)
            colour = 0xFFFFFFFF;
        else
            colour = 0xFF808080;
        PAUSEMENU_SetTextSubnodeColor__FP10tPAUSEMENUUiUiUiUiUib(&D_L01_003A9750, i, 0,
            colour, colour, 0xFF808080, 0);
    }
}
