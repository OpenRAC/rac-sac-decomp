/* PAUSEMENU_Render__FP10tPAUSEMENU -- 3716 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the visible items of a pause menu: cursor widgets, texts and icons of
 * every sub node, then the scroll bar with its two arrows when it is needed.
 */

typedef struct HUD_BoundingBox16 {
    int left;                       /* 0x0 */
    int top;                        /* 0x4 */
    int right;                      /* 0x8 */
    int bottom;                     /* 0xC */
} HUD_BoundingBox16;

typedef struct PauseMenuNode {
    int text;                       /* 0x00: string id, or a char pointer */
    unsigned int widget;            /* 0x04 */
    unsigned int boxWidget;         /* 0x08 */
    unsigned char isString;         /* 0x0C */
    char pad_0D[3];
    unsigned int icon;              /* 0x10 */
    unsigned int iconBoxWidget;     /* 0x14 */
    unsigned int color;             /* 0x18 */
    unsigned int selectedColor;     /* 0x1C */
    unsigned int inactiveColor;     /* 0x20 */
    unsigned char useNodeColor;     /* 0x24 */
    char pad_25[3];
    int justify;                    /* 0x28 */
    unsigned int iconColor;         /* 0x2C */
} PauseMenuNode;

typedef struct PauseMenuItem {
    PauseMenuNode nodes[4];         /* 0x00 */
    float scaleX;                   /* 0xC0 */
    float scaleY;                   /* 0xC4 */
    unsigned int widget;            /* 0xC8 */
    unsigned char active;           /* 0xCC */
    unsigned char visible;          /* 0xCD */
    char pad_CE[0x12];
    unsigned char useHackColor;     /* 0xE0 */
} PauseMenuItem;

typedef struct tPAUSEMENU {
    PauseMenuItem **items;          /* 0x00 */
    unsigned int numItems;          /* 0x04 */
    int selection;                  /* 0x08 */
    float textScale;                /* 0x0C */
    float selectedTextScale;        /* 0x10 */
    unsigned int flags;             /* 0x14 */
    unsigned int widgetColor;       /* 0x18 */
    unsigned int cursorColor;       /* 0x1C */
    unsigned int selectedColor;     /* 0x20 */
    char pad_24[0x24];
    int itemHeight;                 /* 0x48 */
    char pad_4C[4];
    int limitTop;                   /* 0x50 */
    int limitBottom;                /* 0x54 */
    int limitLeft;                  /* 0x58 */
    int limitRight;                 /* 0x5C */
    char pad_60[0x14];
    unsigned int itemsPerPage;      /* 0x74 */
    unsigned int separatorColor;    /* 0x78 */
    unsigned int selectedSeparatorColor; /* 0x7C */
    char pad_80[8];
    int innerTop;                   /* 0x88 */
    int innerBottom;                /* 0x8C */
    int innerLeft;                  /* 0x90 */
    int innerRight;                 /* 0x94 */
    int scrollBarMode;              /* 0x98 */
    unsigned char scrollBarOverlaps; /* 0x9C */
    char pad_9D[3];
    int scrollBarBorder;            /* 0xA0 */
} tPAUSEMENU;

extern unsigned char D_FE_000FB68C;
extern unsigned int g_PAUSEMENU_WidgetHackColor;

extern int HUD_GetUseEncodedTextColorStatus__Fv(void);
extern void HUD_SetUseEncodedTextColorTo__Fb(int use);
extern void HUD_SetScissoring__FUsUsUsUsb(unsigned short x, unsigned short y, unsigned short w, unsigned short h, int on);
extern void HUD_DisableScissoring__Fv(void);
extern void PAUSEMENU_CalculateItemsToRender__FP10tPAUSEMENUPUiT1(tPAUSEMENU *self, unsigned int *start, unsigned int *end);
extern void *HUD_DrawRectangleSimpleArea__FssssUi(short x0, short y0, short x1, short y1, unsigned int color);
extern void HUD_DrawRectangleArea__FssssffUiUiUiUif(short x, short y, short r, short b, float sx, float sy,
                unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3, float angle);
extern void HUD_DrawTriangle__FssssssUifff(short x0, short y0, short x1, short y1, short x2, short y2,
                unsigned int color, float sx, float sy, float angle);
extern int HUD_SetWidgetVisibility__FUib(unsigned int widget, int visible);
extern void HUD_DrawWidget3d__FUiUciifffUif(unsigned int widget, unsigned char mode, int x, int y, float scaleX,
                float scaleY, float angle, unsigned int color, float time);
extern void HUD_SetColorTargetColor__FUi(unsigned int color);
extern void HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int widget, HUD_BoundingBox16 *box, float time);
extern void HUD_FontSetColor__FUi(unsigned int color);
extern void HUD_FontPrintLeftScaledBounded__FssPCciff(short x, short y, const char *text, int width, float scaleX, float scaleY);
extern void HUD_FontPrintCenterScaled__FssPCcff(short x, short y, const char *text, float scaleX, float scaleY);
extern void HUD_FontPrintRightScaled__FssPCcff(short x, short y, const char *text, float scaleX, float scaleY);
extern void HUD_DrawIconSimpleArea__FUiP17HUD_BoundingBox16Ui(unsigned int icon, HUD_BoundingBox16 *box, unsigned int color);
extern int GetCenterX__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetCenterY__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetWidth__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern char *GetStr__Fi(int id);
extern char *strncpy(char *dst, const char *src, unsigned int size);
extern unsigned int fptoui(float x);

static __inline__ void SetHorizontal(HUD_BoundingBox16 *box, int left, int right)
{
    box->left = left;
    box->right = right;
}

static __inline__ void SetVertical(HUD_BoundingBox16 *box, int top, int bottom)
{
    box->top = top;
    box->bottom = bottom;
}

static __inline__ void DrawWidget(unsigned int widget, unsigned char mode, int x, int y, float scaleX, float scaleY,
                unsigned int color)
{
    HUD_DrawWidget3d__FUiUciifffUif(widget, mode, x, y, scaleX, scaleY, 0.0f, color, 0.0f);
}

void PAUSEMENU_Render__FP10tPAUSEMENU(tPAUSEMENU *self)
{
    HUD_BoundingBox16 box;
    char buffer[0x200];
    HUD_BoundingBox16 iconBox;
    unsigned int start;
    unsigned int end;
    int useEncodedColor;
    short y = 0;
    int showScrollBar;
    int scrollBarWidth;

    useEncodedColor = HUD_GetUseEncodedTextColorStatus__Fv();
    HUD_SetUseEncodedTextColorTo__Fb(0);
    if (self->flags & 2) {
        y = self->limitTop;
        y += self->itemHeight;
        if (D_FE_000FB68C)
            HUD_SetScissoring__FUsUsUsUsb(self->limitLeft, self->limitTop, self->limitRight, self->limitBottom, 1);
    }

    start = 0;
    end = 0;
    showScrollBar = 0;
    PAUSEMENU_CalculateItemsToRender__FP10tPAUSEMENUPUiT1(self, &start, &end);
    if (self->scrollBarMode == 1 || ((start != 0 || end != self->numItems) && self->scrollBarMode != 0))
        showScrollBar = 1;
    scrollBarWidth = 0;
    if (showScrollBar)
        scrollBarWidth = self->scrollBarOverlaps ? 0 : 0x13;

    if (self->flags & 4)
        HUD_DrawRectangleSimpleArea__FssssUi(self->limitLeft, self->limitTop, self->limitRight - scrollBarWidth,
                        self->limitBottom, 0x40400000);

    if (self->items != 0) {
        unsigned int i;
        unsigned int j;

        for (i = start; i < 0x400 && self->items[i] != 0 && i < end; i++) {
            unsigned char showInactive = !(unsigned char)(self->flags & 1);

            for (j = 0; j < 4; j++) {
                float scaleX;
                float scaleY;

                if (self->items[i]->visible) {
                    scaleX = j == 0 ? self->items[0]->scaleX : 1.0f;
                    scaleY = j == 0 ? self->items[0]->scaleY : 1.0f;

                    if (j == 0 && i == self->selection && self->items[i]->active && self->items[i]->widget != 0xFFFFFFFF
                                    && self->items[i]->widget != 0) {
                        if (self->flags & 0x40) {
                            HUD_SetWidgetVisibility__FUib(self->items[i]->widget, 1);
                            DrawWidget(self->items[i]->widget, 8, 0, 0, scaleX, scaleY, self->cursorColor);
                            HUD_SetWidgetVisibility__FUib(self->items[i]->widget, 0);
                        } else {
                            HUD_SetWidgetVisibility__FUib(self->items[i]->widget, 1);
                            HUD_SetColorTargetColor__FUi(self->cursorColor);
                            DrawWidget(self->items[i]->widget, 4, 0, 0, scaleX, scaleY, self->cursorColor);
                            HUD_SetWidgetVisibility__FUib(self->items[i]->widget, 0);
                        }
                    }

                    if (!(self->flags & 2)) {
                        if (i == self->selection && self->items[i]->active) {
                            if (self->items[i]->nodes[j].widget != 0) {
                                HUD_SetColorTargetColor__FUi(self->widgetColor);
                                DrawWidget(self->items[i]->nodes[j].widget, 0, 0, 0, scaleX, scaleY, 0xFFFFFFFF);
                            }
                        } else if (showInactive && self->items[i]->nodes[j].widget != 0) {
                            unsigned int color = 0xFFFFFFFF;
                            unsigned char mode = 0;

                            if ((self->flags & 0x20) && self->items[i]->useHackColor) {
                                HUD_SetColorTargetColor__FUi(g_PAUSEMENU_WidgetHackColor);
                                color = g_PAUSEMENU_WidgetHackColor;
                                mode = 4;
                            }
                            DrawWidget(self->items[i]->nodes[j].widget, mode, 0, 0, scaleX, scaleY, color);
                        }
                    }

                    if (!(self->flags & 2)) {
                        if (self->items[i]->nodes[j].text != 0 && (self->items[i]->active || showInactive)) {
                            unsigned int normalColor = self->items[i]->nodes[j].useNodeColor ? self->items[i]->nodes[j].color : 0xFFFFFFFF;
                            unsigned int selectedColor = self->items[i]->nodes[j].useNodeColor ? self->items[i]->nodes[j].selectedColor : self->selectedColor;
                            unsigned int inactiveColor = self->items[i]->nodes[j].useNodeColor ? self->items[i]->nodes[j].inactiveColor : 0xFF808080;
                            unsigned int color = self->items[i]->active ? normalColor : inactiveColor;
                            float scale;
                            char *text;

                            if (i == self->selection) {
                                if (self->items[i]->active)
                                    color = selectedColor;
                                scale = self->selectedTextScale;
                            } else {
                                scale = self->textScale;
                            }
                            if (color == 0)
                                color = normalColor;

                            if (self->items[i]->nodes[j].boxWidget == 0xFFFFFFFF) {
                                SetHorizontal(&box, 0xEE, 0xF2);
                                SetVertical(&box, i * 16 + 0x20, i * 16 + 0x2F);
                            } else {
                                HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(self->items[i]->nodes[j].boxWidget, &box, 0.0f);
                            }
                            HUD_FontSetColor__FUi(color);
                            text = self->items[i]->nodes[j].isString ? (char *)self->items[i]->nodes[j].text
                                                                     : GetStr__Fi(self->items[i]->nodes[j].text);
                            HUD_FontPrintCenterScaled__FssPCcff(GetCenterX__17HUD_BoundingBox16(&box), box.bottom, text, scale, scale);

                            if (self->items[i]->nodes[j].icon != 0) {
                                unsigned int iconColor;

                                if (self->items[i]->nodes[j].iconBoxWidget == 0xFFFFFFFF) {
                                    SetHorizontal(&box, 0x8E, 0xB2);
                                    SetVertical(&box, i * 16 + 0x20, i * 16 + 0x2F);
                                } else {
                                    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(self->items[i]->nodes[j].iconBoxWidget, &box, 0.0f);
                                }
                                iconColor = self->items[i]->nodes[j].iconColor;
                                HUD_DrawIconSimpleArea__FUiP17HUD_BoundingBox16Ui(self->items[i]->nodes[j].icon, &box, iconColor);
                            }
                        }
                    } else {
                        if (self->items[i]->nodes[j].text != 0 && (self->items[i]->active || showInactive)) {
                            unsigned int normalColor = self->items[i]->nodes[j].useNodeColor ? self->items[i]->nodes[j].color : 0xFFFFFFFF;
                            unsigned int selectedColor = self->items[i]->nodes[j].useNodeColor ? self->items[i]->nodes[j].selectedColor : 0xFFFFFFFF;
                            unsigned int inactiveColor = self->items[i]->nodes[j].useNodeColor ? self->items[i]->nodes[j].inactiveColor : 0xFF808080;
                            unsigned int color = self->items[i]->active ? normalColor : inactiveColor;
                            float scale;

                            if (i == self->selection) {
                                if (self->items[i]->active)
                                    color = selectedColor;
                                scale = self->selectedTextScale;
                            } else {
                                scale = self->textScale;
                            }

                            if (self->items[i]->nodes[j].boxWidget == 0xFFFFFFFF) {
                                SetHorizontal(&box, 0xEE, 0xF2);
                                SetVertical(&box, 0x20, 0x2F);
                            } else {
                                HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(self->items[i]->nodes[j].boxWidget, &box, 0.0f);
                            }
                            box.bottom = box.bottom - box.top + y;
                            box.top = y;
                            if (box.right > self->innerLeft)
                                box.right -= scrollBarWidth;

                            if (i == self->selection && self->items[i]->active) {
                                if (self->items[i]->nodes[j].widget != 0) {
                                    HUD_SetColorTargetColor__FUi(self->widgetColor);
                                    DrawWidget(self->items[i]->nodes[j].widget, 1,
                                                    GetCenterX__17HUD_BoundingBox16(&box), GetCenterY__17HUD_BoundingBox16(&box),
                                                    scaleX, scaleY, 0xFFFFFFFF);
                                }
                            } else if (showInactive && self->items[i]->nodes[j].widget != 0) {
                                DrawWidget(self->items[i]->nodes[j].widget, 1,
                                                GetCenterX__17HUD_BoundingBox16(&box), GetCenterY__17HUD_BoundingBox16(&box),
                                                1.0f, 1.0f, 0xFFFFFFFF);
                            }

                            if (self->flags & 8) {
                                unsigned int separatorColor = self->separatorColor;

                                if ((self->flags & 0x10) && i == self->selection)
                                    separatorColor = self->selectedSeparatorColor;
                                HUD_DrawRectangleSimpleArea__FssssUi(box.left, box.top, box.right, box.bottom, separatorColor);
                            }

                            HUD_FontSetColor__FUi(color);
                            if (self->items[i]->nodes[j].isString)
                                strncpy(buffer, (char *)self->items[i]->nodes[j].text, 0x1FF);
                            else
                                strncpy(buffer, GetStr__Fi(self->items[i]->nodes[j].text), 0x1FF);

                            if (self->items[i]->nodes[j].justify == 0)
                                HUD_FontPrintLeftScaledBounded__FssPCciff(box.left, box.bottom - 2, buffer,
                                                GetWidth__17HUD_BoundingBox16(&box), scale, scale);
                            else if (self->items[i]->nodes[j].justify == 1)
                                HUD_FontPrintCenterScaled__FssPCcff(box.left + (GetWidth__17HUD_BoundingBox16(&box) >> 1),
                                                box.bottom - 2, buffer, scale, scale);
                            else if (self->items[i]->nodes[j].justify == 2)
                                HUD_FontPrintRightScaled__FssPCcff(box.left + GetWidth__17HUD_BoundingBox16(&box) - 2,
                                                box.bottom - 2, buffer, scale, scale);

                            if (self->items[i]->nodes[j].icon != 0) {
                                unsigned int iconColor;

                                if (self->items[i]->nodes[j].iconBoxWidget == 0xFFFFFFFF) {
                                    iconBox.left = 0xEE;
                                    iconBox.right = 0xF2;
                                    iconBox.top = 0x20;
                                    iconBox.bottom = 0x2F;
                                } else {
                                    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(self->items[i]->nodes[j].iconBoxWidget, &iconBox, 0.0f);
                                }
                                iconBox.bottom = iconBox.bottom - iconBox.top + y;
                                iconBox.top = y;
                                iconColor = self->items[i]->nodes[j].iconColor;
                                HUD_DrawIconSimpleArea__FUiP17HUD_BoundingBox16Ui(self->items[i]->nodes[j].icon, &iconBox, iconColor);
                            }
                        }
                    }
                }
            }
            y += self->itemHeight + 0x10;
        }

        if (showScrollBar) {
            float step;
            int middle;
            int arrowHeight;
            int arrowOffset;

            box.left = self->innerLeft;
            box.right = self->innerRight;
            box.top = self->innerTop;
            box.bottom = self->innerBottom;
            HUD_DrawRectangleArea__FssssffUiUiUiUif(box.left, box.top, box.right, box.bottom, 1.0f, 1.0f,
                            0x40400000, 0x40400000, 0x40400000, 0x40400000, 0.0f);
            box.top += self->scrollBarBorder;
            box.bottom -= self->scrollBarBorder;
            box.right -= self->scrollBarBorder;
            box.left += self->scrollBarBorder;

            step = (float)box.bottom - (float)box.top;
            step /= (float)self->numItems;
            middle = (box.left + box.right) / 2;
            arrowHeight = self->scrollBarBorder * 2;
            if ((int)step < arrowHeight)
                arrowHeight = (int)step;
            arrowOffset = 0;
            if (arrowHeight < 4 && self->scrollBarBorder > 1) {
                arrowOffset = self->scrollBarBorder - 1;
                arrowHeight += arrowOffset;
            }

            if (start != 0) {
                int baseY = box.top + arrowHeight - arrowOffset;

                HUD_DrawTriangle__FssssssUifff(box.left, baseY, middle, box.top - arrowOffset, box.right, baseY,
                                0xFFB07050, 1.0f, 1.0f, 0.0f);
            }
            if (self->itemsPerPage + start < self->numItems) {
                int baseY = box.bottom - arrowHeight + arrowOffset;

                HUD_DrawTriangle__FssssssUifff(box.left, baseY, middle, box.bottom + arrowOffset, box.right, baseY,
                                0xFFB07050, 1.0f, 1.0f, 0.0f);
            }

            box.top += fptoui(step * (float)start);
            box.bottom = box.top + (int)((float)self->itemsPerPage * step);
            HUD_DrawRectangleArea__FssssffUiUiUiUif(box.left, box.top, box.right, box.bottom, 1.0f, 1.0f,
                            0xFFB07050, 0xFFB07050, 0xFFB07050, 0xFFB07050, 0.0f);
        }

        HUD_DisableScissoring__Fv();
        HUD_SetUseEncodedTextColorTo__Fb(useEncodedColor);
    }
}
