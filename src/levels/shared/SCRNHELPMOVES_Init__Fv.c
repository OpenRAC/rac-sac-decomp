/* SCRNHELPMOVES_Init__Fv -- 340 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the moves help screen: the text window, the list of moves for the
 * gadget the player carries, and the buffer the movies stream into. The
 * retail code clears the list on screen before the switch that always sets it.
 */

typedef struct HUD_BoundingBox16 {
    int left;                               /* 0x00 */
    int top;                                /* 0x04 */
    int right;                              /* 0x08 */
    int bottom;                             /* 0x0C */
} HUD_BoundingBox16;

typedef struct tFontPrintWindowData {
    char pad_00[0x20];
    unsigned int flags;                     /* 0x20 */
    char pad_24[0x15];
    unsigned char autoScroll;               /* 0x39 */
} tFontPrintWindowData;

typedef struct GadgetState {
    char pad_00[0x44];
    int current;                            /* 0x44 */
} GadgetState;

typedef struct PLAYER {
    char pad_000[0x574];
    GadgetState *gadgets;                   /* 0x574 */
} PLAYER;

typedef struct MoveList {
    char pad_00[0x18];
    unsigned int texture;                   /* 0x18 */
} MoveList;

extern int HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int widget, HUD_BoundingBox16 *box, float time);
extern int GetCenterX__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetCenterY__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetWidth__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetHeight__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern void HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(tFontPrintWindowData *window, short x, short y, short width, short height, unsigned int color);
extern void *GAMEMAP_GetMapBuffer__F19eGAMEMAP_SLOTBUFFER(int slot);
extern int BACKG_TEXTSTREAMER_RegisterTarget__FUiUiPUc(unsigned int slot, unsigned int texture, unsigned char *target);
extern int func_L01_09C898(void);
extern struct { PLAYER *player; } g_pActivePlayer;
extern tFontPrintWindowData D_L01_003A6838;
extern struct { void *data; } D_L01_00262830;                /* streaming buffer */
extern MoveList D_L01_002628A0;
extern MoveList D_L01_002628C0;
extern MoveList D_L01_002628E0;
extern MoveList D_L01_00262900;
extern struct { MoveList *list; } D_L01_00262920;   /* list on screen */

void SCRNHELPMOVES_Init__Fv(void)
{
    HUD_BoundingBox16 box;

    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x102, &box, 0.0f);
    HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(&D_L01_003A6838,
        GetCenterX__17HUD_BoundingBox16(&box), GetCenterY__17HUD_BoundingBox16(&box),
        GetWidth__17HUD_BoundingBox16(&box), GetHeight__17HUD_BoundingBox16(&box), 0x40602020);
    D_L01_003A6838.flags |= 0x840;
    D_L01_003A6838.autoScroll = 0;
    D_L01_00262920.list = 0;
    switch (g_pActivePlayer.player->gadgets->current) {
    case 2:
    case 3:
        D_L01_00262920.list = &D_L01_002628E0;
        break;
    case 0:
        D_L01_00262920.list = &D_L01_002628A0;
        break;
    case 1:
        D_L01_00262920.list = &D_L01_002628C0;
        break;
    default:
        D_L01_00262920.list = &D_L01_00262900;
        break;
    }
    D_L01_00262830.data = GAMEMAP_GetMapBuffer__F19eGAMEMAP_SLOTBUFFER(1);
    BACKG_TEXTSTREAMER_RegisterTarget__FUiUiPUc(0, D_L01_00262920.list->texture, 0);
    func_L01_09C898();
}
