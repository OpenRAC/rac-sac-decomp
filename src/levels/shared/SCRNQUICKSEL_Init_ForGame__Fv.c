/* SCRNQUICKSEL_Init_ForGame__Fv -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares the quick select ring when a game starts: no weapon, slot, layout or
 * gadget list is chosen yet, the ring stands in its closed phase, its widget is
 * the shared cycle display and the quick select is enabled.
 */

/* State of the quick select ring. */
typedef struct QuickSelectStruc {
    int field_00;                   /* 0x00 */
    int field_04;                   /* 0x04 */
    unsigned int previousWeapon;    /* 0x08 */
    int phase;                      /* 0x0C */
    int slot;                       /* 0x10 */
    void *layout;                   /* 0x14 */
    unsigned int *gadgets;          /* 0x18 */
    int field_1C;                   /* 0x1C */
    int lastButtons;                /* 0x20 */
    struct tHUDCYCLEFX *cycle;      /* 0x24 */
    int refresh;                    /* 0x28 */
    int mode;                       /* 0x2C */
    int timer;                      /* 0x30 */
    int lastRing;                   /* 0x34 */
} QuickSelectStruc;

extern QuickSelectStruc D_L01_003A9228;

/* Quick select enabled. */
extern unsigned char D_L01_002636C8;

/* The cycle display of the ring. */
extern struct tHUDCYCLEFX D_L01_00263730;

void SCRNQUICKSEL_Init_ForGame__Fv(void)
{
    D_L01_003A9228.phase = 3;
    D_L01_003A9228.previousWeapon = 0;
    D_L01_003A9228.lastRing = -1;
    D_L01_003A9228.field_1C = -1;
    D_L01_003A9228.slot = -1;
    D_L01_003A9228.layout = 0;
    D_L01_003A9228.gadgets = 0;
    D_L01_003A9228.refresh = 0;
    D_L01_003A9228.mode = -1;
    D_L01_003A9228.cycle = &D_L01_00263730;
    D_L01_002636C8 = 1;
}
