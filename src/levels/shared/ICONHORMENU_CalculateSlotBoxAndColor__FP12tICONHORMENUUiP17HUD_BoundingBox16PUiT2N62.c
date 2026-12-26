/* ICONHORMENU_CalculateSlotBoxAndColor__FP12tICONHORMENUUiP17HUD_BoundingBox16PUiT2N62 -- 1292 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Works out where one slot of the icon menu is drawn and in which colour: shifts the menu's
 * eight template boxes by the slot's distance from the middle one and by the scroll offset,
 * and lets the selected slot's colour pulse. Slots past the fifth get full-screen boxes.
 * The retail code also starts to work out a fade from the scroll offset (it still compares
 * the offset with zero) but never uses the value.
 */

typedef struct HUD_BoundingBox16 {
    int x0;
    int y0;
    int x1;
    int y1;
} __attribute__((packed)) HUD_BoundingBox16;

typedef struct tICONHORMENU {
    char pad_00[4];
    int state;                          /* 0x04 */
    char pad_08[0x20];
    float distance;                     /* 0x28 */
    float scroll;                       /* 0x2C */
    float spacing;                      /* 0x30 */
    char pad_34[4];
    HUD_BoundingBox16 boxes[8];         /* 0x38 */
    char pad_B8[0x10];
    int mode;                           /* 0xC8 */
} tICONHORMENU;

typedef struct tHUDCYCLEFX tHUDCYCLEFX;

typedef struct Bool {
    unsigned char value;
} Bool;

extern tHUDCYCLEFX PAUSEMODE_G_CursorCycleFx;
extern tHUDCYCLEFX PAUSEMODE_G_CursorCycleFxUpperLight;
extern unsigned int ICONHORMENU_GetMiddleSlot__FP12tICONHORMENU(tICONHORMENU *menu);
extern unsigned int HUDFXCYCLE_GetCurrentColor__FP11tHUDCYCLEFX(tHUDCYCLEFX *effect);

static __inline__ int IsMode(const tICONHORMENU *menu, int mode)
{
    return menu->mode == mode;
}

static __inline__ Bool IsResting(const tICONHORMENU *menu)
{
    Bool resting;

    resting.value = 0;
    if (!IsMode(menu, 3))
        resting.value = !IsMode(menu, 2);
    return resting;
}

static __inline__ float GetDistance(tICONHORMENU *menu)
{
    if (menu->distance == 0.0f)
        menu->distance = 1.0f;
    return menu->distance;
}

void ICONHORMENU_CalculateSlotBoxAndColor__FP12tICONHORMENUUiP17HUD_BoundingBox16PUiT2N62(tICONHORMENU *menu,
    unsigned int slot, HUD_BoundingBox16 *back, unsigned int *color, HUD_BoundingBox16 *part1,
    HUD_BoundingBox16 *part2, HUD_BoundingBox16 *part3, HUD_BoundingBox16 *badge, HUD_BoundingBox16 *empty1,
    HUD_BoundingBox16 *empty2, HUD_BoundingBox16 *empty3)
{
    HUD_BoundingBox16 box0;
    HUD_BoundingBox16 box1;
    HUD_BoundingBox16 box2;
    HUD_BoundingBox16 box3;
    HUD_BoundingBox16 box4;
    HUD_BoundingBox16 box5;
    HUD_BoundingBox16 box6;
    HUD_BoundingBox16 box7;
    unsigned int middle;
    int offset;
    int scroll;
    Bool resting;

    *color = 0xFFFFFFFF;
    box0 = menu->boxes[0];
    box1 = menu->boxes[1];
    box2 = menu->boxes[2];
    box3 = menu->boxes[3];
    box4 = menu->boxes[4];
    box5 = menu->boxes[5];
    box6 = menu->boxes[6];
    box7 = menu->boxes[7];
    if (slot >= 5) {
        box0.x1 = 480;
        box0.y1 = 272;
        box0.x0 = 0;
        box0.y0 = 0;
        *back = box0;
        *part1 = box0;
        *part2 = box0;
        return;
    }
    middle = ICONHORMENU_GetMiddleSlot__FP12tICONHORMENU(menu);
    offset = 0;
    if (slot != middle)
        offset = (int)((int)(slot - middle) * menu->spacing);
    scroll = (int)menu->scroll;
    box0.x0 = box0.x0 + offset + scroll;
    box0.x1 = box0.x1 + offset + scroll;
    box1.x0 = box1.x0 + offset + scroll;
    box1.x1 = box1.x1 + offset + scroll;
    box2.x0 = box2.x0 + offset + scroll;
    box2.x1 = box2.x1 + offset + scroll;
    box3.x0 = box3.x0 + offset + scroll;
    box3.x1 = box3.x1 + offset + scroll;
    box4.x0 = box4.x0 + offset + scroll;
    box4.x1 = box4.x1 + offset + scroll;
    box5.x0 = box5.x0 + offset + scroll;
    box5.x1 = box5.x1 + offset + scroll;
    box6.x0 = box6.x0 + offset + scroll;
    box6.x1 = box6.x1 + offset + scroll;
    box7.x0 = box7.x0 + offset + scroll;
    box7.x1 = box7.x1 + offset + scroll;
    resting = IsResting(menu);
    if (resting.value) {
        if (middle == slot && menu->mode == 1)
            *color = HUDFXCYCLE_GetCurrentColor__FP11tHUDCYCLEFX(&PAUSEMODE_G_CursorCycleFxUpperLight);
    } else {
        unsigned int selected = middle;
        float fade;

        if (menu->state == 2)
            selected = slot != 1;
        fade = menu->scroll;
        if (slot == selected) {
            if (fade < 0.0f)
                fade = 1.0f + fade / GetDistance(menu);
            else
                fade = 1.0f - fade / GetDistance(menu);
            if (fade < 0.0f)
                fade = 0.0f;
            *color = HUDFXCYCLE_GetCurrentColor__FP11tHUDCYCLEFX(&PAUSEMODE_G_CursorCycleFx);
        }
    }
    *back = box0;
    *part1 = box1;
    *part2 = box2;
    *part3 = box3;
    *badge = box4;
    *empty1 = box5;
    *empty2 = box6;
    *empty3 = box7;
}
