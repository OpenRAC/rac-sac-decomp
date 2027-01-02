/* ICONHORMENU_Render__FP12tICONHORMENU -- 2180 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws the visible entries of the horizontal icon menu: background icon, up
 * to three tinted mod icons (or an empty socket widget), and the level and
 * name of the selected mod.
 * The original wraps the entry index in a helper and then assigns the returned
 * index again, even when it did not change.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0D9DD0.c.
 */
typedef struct {
    int left;
    int top;
    int right;
    int bottom;
} HUD_BoundingBox16;

typedef struct {
    int id;
    int icon;
    int part_icon1;
    int part_icon2;
    int part_icon3;
    unsigned int color;
    unsigned int part_color1;
    unsigned int part_color2;
    unsigned int part_color3;
    int kind;
    int item1;
    int item2;
    int item3;
    int value1;
    int value2;
    int value3;
} tICONHORMENU_NODE;

typedef struct {
    tICONHORMENU_NODE *entries;
    unsigned int count;
    int visible;
    int selected;
    int field_10;
    int part;
    char pad_18[0xB8];   /* 0x18 */
    HUD_BoundingBox16 scissor; /* 0xD0 */
} tICONHORMENU;

typedef struct {
    char pad_00[0x10];
    int name;          /* 0x10 */
} ItemDef;

extern const char D_L01_002A0250[];

extern void ICONHORMENU_CalculateCellRangeToRender__FiUiUiPiT3(int count, int visible, int selected, int *first, int *last);
extern int func_L01_0B2280(tICONHORMENU *menu, unsigned int count, unsigned int slots);
extern void HUD_SetScissoring__FP17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern void ICONHORMENU_CalculateSlotBoxAndColor__FP12tICONHORMENUUiP17HUD_BoundingBox16PUiT2N62(tICONHORMENU *menu, unsigned int slot, HUD_BoundingBox16 *back, unsigned int *color, HUD_BoundingBox16 *part1, HUD_BoundingBox16 *part2, HUD_BoundingBox16 *part3,
                        HUD_BoundingBox16 *badge, HUD_BoundingBox16 *empty1, HUD_BoundingBox16 *empty2, HUD_BoundingBox16 *empty3);
extern unsigned int ICONHORMENU_GetSubSlotColor__FP12tICONHORMENUP17tICONHORMENU_NODEUiUi(tICONHORMENU *menu, tICONHORMENU_NODE *entry, int part, unsigned int color);
extern void HUD_DrawIconSimpleArea__FUiP17HUD_BoundingBox16Ui(int icon, HUD_BoundingBox16 *rect, unsigned int color);
extern void HUD_DisableScissoring__Fv(void);
extern int HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int id, HUD_BoundingBox16 *out, float value);
extern char *GetStr__Fi(int key);
extern int sprintf(char *out, const char *format, ...);
extern void HUD_FontPrintLeft__FssPCc(short x, short y, char *text);
extern int ICONHORMENU_IsScrolling__FP12tICONHORMENU(tICONHORMENU *menu);
extern int GetCenterX__17HUD_BoundingBox16(HUD_BoundingBox16 *rect);
extern int GetCenterY__17HUD_BoundingBox16(HUD_BoundingBox16 *rect);
extern ItemDef *GADGET_GetModDef__FUi(unsigned int mod);
extern void HUD_FontPrintCenter__FssPCc(short x, short y, char *text);
extern int HUD_SetWidgetVisibility__FUib(unsigned int index, int enable);
extern void HUD_DrawWidget3d__FUiUciifffUif(unsigned int widget, unsigned char mode, int x, int y, float scaleX, float scaleY, float angle, unsigned int color, float time);

static __inline__ unsigned int Tint(unsigned int color, unsigned int tint)
{
    return ((((color >> 24 & 0xFF) * ((tint >> 24 & 0xFF) + 1)) >> 8) << 24)
        | ((((color >> 16 & 0xFF) * ((tint >> 16 & 0xFF) + 1)) >> 8) << 16)
        | ((((color >> 8 & 0xFF) * ((tint >> 8 & 0xFF) + 1)) >> 8) << 8)
        | (((color & 0xFF) * ((tint & 0xFF) + 1)) >> 8);
}

static __inline__ void DrawSprite(int id, int align, int x, int y)
{
    HUD_DrawWidget3d__FUiUciifffUif(id, align, x, y, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
}

static __inline__ int WrapIndex(int *index, int count)
{
    if (*index >= count) {
        *index = 0;
        return 0;
    }
    return *index;
}

void ICONHORMENU_Render__FP12tICONHORMENU(tICONHORMENU *menu)
{
    HUD_BoundingBox16 back, part1, part2, part3, badge, empty1, empty2, empty3;
    HUD_BoundingBox16 line;
    char text[0x80];
    int first;
    int last;
    unsigned int color;
    int index;
    int slot;
    int first_slot;
    int drawn;
    int done;
    tICONHORMENU_NODE *entry;
    unsigned int shade;

    if (menu->count != 0) {
        first = 0;
        last = menu->count;
        ICONHORMENU_CalculateCellRangeToRender__FiUiUiPiT3(menu->count, menu->visible, menu->selected, &first, &last);
        done = 0;
        drawn = 0;
        first_slot = func_L01_0B2280(menu, menu->count, 4);
        HUD_SetScissoring__FP17HUD_BoundingBox16(&menu->scissor);
        slot = first_slot;
        index = first;
        do {
            entry = menu->entries + index;
            ICONHORMENU_CalculateSlotBoxAndColor__FP12tICONHORMENUUiP17HUD_BoundingBox16PUiT2N62(menu, slot, &back, &color, &part1, &part2, &part3, &badge, &empty1, &empty2, &empty3);
            if (entry->kind != 1) {
                shade = (menu->entries + menu->selected == entry) ? color : 0xFF808080;
                HUD_DrawIconSimpleArea__FUiP17HUD_BoundingBox16Ui(entry->icon, &back, Tint(shade, entry->color));
                if (entry->part_icon1 != 0) {
                    shade = ICONHORMENU_GetSubSlotColor__FP12tICONHORMENUP17tICONHORMENU_NODEUiUi(menu, entry, 0, color);
                    HUD_DrawIconSimpleArea__FUiP17HUD_BoundingBox16Ui(entry->part_icon1, &part1, Tint(shade, entry->part_color1));
                    if (index == menu->selected && menu->part == 0) {
                        HUD_DisableScissoring__Fv();
                        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1B7, &line, 0.0f);
                        sprintf(text, D_L01_002A0250, GetStr__Fi(0x6F9), entry->value1);
                        HUD_FontPrintLeft__FssPCc(line.left, line.bottom, text);
                        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1BA, &line, 0.0f);
                        if (ICONHORMENU_IsScrolling__FP12tICONHORMENU(menu) == 0)
                            HUD_FontPrintCenter__FssPCc(GetCenterX__17HUD_BoundingBox16(&line), line.bottom, GetStr__Fi(GADGET_GetModDef__FUi(entry->item1)->name));
                        HUD_SetScissoring__FP17HUD_BoundingBox16(&menu->scissor);
                    }
                } else {
                    HUD_SetWidgetVisibility__FUib(0x3A7, 1);
                    DrawSprite(0x3A7, 1, GetCenterX__17HUD_BoundingBox16(&empty1), GetCenterY__17HUD_BoundingBox16(&empty1));
                    HUD_SetWidgetVisibility__FUib(0x3A7, 0);
                }
                if (entry->part_icon2 != 0) {
                    shade = ICONHORMENU_GetSubSlotColor__FP12tICONHORMENUP17tICONHORMENU_NODEUiUi(menu, entry, 1, color);
                    HUD_DrawIconSimpleArea__FUiP17HUD_BoundingBox16Ui(entry->part_icon2, &part2, Tint(shade, entry->part_color2));
                    if (index == menu->selected && menu->part == 1) {
                        HUD_DisableScissoring__Fv();
                        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1B7, &line, 0.0f);
                        sprintf(text, D_L01_002A0250, GetStr__Fi(0x6F9), entry->value2);
                        HUD_FontPrintLeft__FssPCc(line.left, line.bottom, text);
                        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1BA, &line, 0.0f);
                        HUD_FontPrintCenter__FssPCc(GetCenterX__17HUD_BoundingBox16(&line), line.bottom, GetStr__Fi(GADGET_GetModDef__FUi(entry->item2)->name));
                        HUD_SetScissoring__FP17HUD_BoundingBox16(&menu->scissor);
                    }
                } else {
                    HUD_SetWidgetVisibility__FUib(0x3A8, 1);
                    DrawSprite(0x3A8, 1, GetCenterX__17HUD_BoundingBox16(&empty2), GetCenterY__17HUD_BoundingBox16(&empty2));
                    HUD_SetWidgetVisibility__FUib(0x3A8, 0);
                }
                if (entry->part_icon3 != 0) {
                    shade = ICONHORMENU_GetSubSlotColor__FP12tICONHORMENUP17tICONHORMENU_NODEUiUi(menu, entry, 2, color);
                    HUD_DrawIconSimpleArea__FUiP17HUD_BoundingBox16Ui(entry->part_icon3, &part3, Tint(shade, entry->part_color3));
                    if (index == menu->selected && menu->part == 2) {
                        HUD_DisableScissoring__Fv();
                        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1B7, &line, 0.0f);
                        sprintf(text, D_L01_002A0250, GetStr__Fi(0x6F9), entry->value3);
                        HUD_FontPrintLeft__FssPCc(line.left, line.bottom, text);
                        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1BA, &line, 0.0f);
                        HUD_FontPrintCenter__FssPCc(GetCenterX__17HUD_BoundingBox16(&line), line.bottom, GetStr__Fi(GADGET_GetModDef__FUi(entry->item3)->name));
                        HUD_SetScissoring__FP17HUD_BoundingBox16(&menu->scissor);
                    }
                } else {
                    HUD_SetWidgetVisibility__FUib(0x3A9, 1);
                    DrawSprite(0x3A9, 1, GetCenterX__17HUD_BoundingBox16(&empty3), GetCenterY__17HUD_BoundingBox16(&empty3));
                    HUD_SetWidgetVisibility__FUib(0x3A9, 0);
                }
                HUD_SetWidgetVisibility__FUib(0x3A3, 1);
                DrawSprite(0x3A3, 1, GetCenterX__17HUD_BoundingBox16(&badge), GetCenterY__17HUD_BoundingBox16(&badge));
                HUD_SetWidgetVisibility__FUib(0x3A3, 0);
                HUD_DisableScissoring__Fv();
            }
            HUD_SetWidgetVisibility__FUib(0x3B1, 1);
            drawn++;
            DrawSprite(0x3B1, 0, 0, 0);
            HUD_SetWidgetVisibility__FUib(0x3B1, 0);
            if (menu->count == 4) {
                if (drawn > 4)
                    done = 1;
            } else if (menu->count < 4 && drawn >= menu->visible) {
                done = 1;
            } else if (drawn > 4) {
                done = 1;
            }
            index++;
            slot++;
            index = WrapIndex(&index, menu->count);
        } while (!done);
    }
}
