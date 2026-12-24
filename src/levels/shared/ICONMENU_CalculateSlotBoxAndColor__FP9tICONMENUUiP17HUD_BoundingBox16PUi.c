/* ICONMENU_CalculateSlotBoxAndColor__FP9tICONMENUUiP17HUD_BoundingBox16PUi -- 1304 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the screen box and colour of one slot of an icon menu; while the menu
 * scrolls, the slot about to be selected grows from the small to the large box.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0D8788.c.
 */
typedef struct {
    int left;
    int top;
    int right;
    int bottom;
} HUD_BoundingBox16;

typedef struct {
    int field_00;
    unsigned int count;
    unsigned int visible;
    char pad_0C[0x0C];
    int spacing;
    char pad_1C[4];
    float length;
    float scroll;
    char pad_28[4];
    unsigned int flags;       /* 0x2C, bit 0: horizontal */
    HUD_BoundingBox16 closed; /* 0x30 */
    HUD_BoundingBox16 open;   /* 0x40 */
    int mode;                 /* 0x50 */
} tICONMENU;

typedef struct {
    unsigned int color0; /* 0x00 */
    unsigned int color1; /* 0x04 */
    char pad_08[0x20];
} tHUDCYCLEFX;

extern tHUDCYCLEFX PAUSEMODE_G_CursorCycleFx[];
extern tHUDCYCLEFX PAUSEMODE_G_CursorCycleFxUpperLight[];

extern int GetHeight__17HUD_BoundingBox16(HUD_BoundingBox16 *rect);
extern int HUDFXCYCLE_GetCurrentColor__FP11tHUDCYCLEFX(tHUDCYCLEFX *fx);

typedef struct { unsigned char value; } Bool;
static __inline__ Bool IsInMode(tICONMENU *menu, int mode)
{
    Bool result;

    if (menu->mode == mode)
        result.value = 1;
    else
        result.value = 0;
    return result;
}
static __inline__ Bool IsResting(tICONMENU *menu)
{
    Bool result;

    result.value = !IsInMode(menu, 3).value && !IsInMode(menu, 2).value;
    return result;
}
static __inline__ void StepSlot(tICONMENU *menu, unsigned int *slot)
{
    if (menu->mode == 3) {
        --*slot;
    } else {
        unsigned int next = *slot + 1;

        if (menu->mode == 2)
            *slot = next;
    }
}

static __inline__ int Ease(float t, const int *from, const int *to)
{
    float square;

    if (t <= 0.0001f) {
        return *from;
    }
    if (t >= 0.999f) {
        return *to;
    }
    square = t * t;
    return (int)((float)(*to - *from) * (square * -2.0f * t + square * 3.0f)) + *from;
}

static __inline__ void SetBox(HUD_BoundingBox16 *rect, int left, int top, int right, int bottom)
{
    rect->left = left;
    rect->top = top;
    rect->right = right;
    rect->bottom = bottom;
}

void ICONMENU_CalculateSlotBoxAndColor__FP9tICONMENUUiP17HUD_BoundingBox16PUi(tICONMENU *menu, unsigned int index, HUD_BoundingBox16 *out, unsigned int *color)
{
    HUD_BoundingBox16 rect;
    unsigned int middle;
    int offset;

    *color = 0xFFFFFFFF;
    rect = menu->closed;
    if (index >= menu->visible) {
        SetBox(&rect, 0, 0, 480, 272);
        *out = rect;
        return;
    }
    middle = menu->visible / 2;
    offset = 0;
    if (index != middle) {
        int rows = index - middle;

        offset = rows * (GetHeight__17HUD_BoundingBox16(&menu->closed) + menu->spacing);
    }
    if (menu->flags & 1) {
        rect.left += offset;
        rect.right += offset;
        rect.left += (int)menu->scroll;
        rect.right += (int)menu->scroll;
    } else {
        rect.top += offset;
        rect.bottom += offset;
        rect.top += (int)menu->scroll;
        rect.bottom += (int)menu->scroll;
    }
    if (IsResting(menu).value) {
        if (middle == index) {
            rect = menu->open;
            if (menu->mode == 1) {
                *color = HUDFXCYCLE_GetCurrentColor__FP11tHUDCYCLEFX(PAUSEMODE_G_CursorCycleFxUpperLight);
            }
        }
    } else {
        unsigned int selected = middle;

        if (menu->count == 2) {
            selected = index != 1;
        } else if (menu->count >= 3) {
            StepSlot(menu, &selected);
        }
        if (index == selected) {
            float scroll = menu->scroll;
            float t;
            HUD_BoundingBox16 eased;

            if (scroll < 0.0f) {
                scroll = -scroll;
            }
            if (menu->length == 0.0f) {
                menu->length = 1.0f;
            }
            t = scroll / menu->length;
            if (t > 1.0f) {
                t = 1.0f;
            }
            eased.left = Ease(t, &rect.left, &menu->open.left);
            eased.right = Ease(t, &rect.right, &menu->open.right);
            eased.top = Ease(t, &rect.top, &menu->open.top);
            eased.bottom = Ease(t, &rect.bottom, &menu->open.bottom);
            rect = eased;
            *color = HUDFXCYCLE_GetCurrentColor__FP11tHUDCYCLEFX(PAUSEMODE_G_CursorCycleFx);
        }
    }
    *out = rect;
}
