/* PAUSEMENU_SetScreenLimits__FP10tPAUSEMENUP17HUD_BoundingBox16 -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies a bounding box into the menu's screen limits and scroll bar area.
 */

struct HUD_BoundingBox16 {
    int left;                   /* 0x0 */
    int top;                    /* 0x4 */
    int right;                  /* 0x8 */
    int bottom;                 /* 0xC */
};

typedef struct tPAUSEMENU {
    char pad_00[0x50];
    int limitTop;               /* 0x50 */
    int limitBottom;            /* 0x54 */
    int limitLeft;              /* 0x58 */
    int limitRight;             /* 0x5C */
    char pad_60[0x28];
    int innerTop;              /* 0x88 */
    int innerBottom;           /* 0x8C */
    int innerLeft;             /* 0x90 */
    int innerRight;            /* 0x94 */
    int unk_98;            /* 0x98 */
    unsigned char unk_9C;   /* 0x9C */
    char pad_9D[3];
    int unk_A0;            /* 0xA0 */
} tPAUSEMENU;

int PAUSEMENU_SetScreenLimits__FP10tPAUSEMENUP17HUD_BoundingBox16(tPAUSEMENU *menu,
                struct HUD_BoundingBox16 *box)
{
    menu->limitTop = box->top;
    menu->limitBottom = box->bottom;
    menu->limitLeft = box->left;
    menu->limitRight = box->right;
    menu->innerBottom = box->bottom;
    menu->innerTop = box->top;
    menu->innerLeft = box->right - 16;
    menu->innerRight = box->right;
    menu->unk_98 = 2;
    menu->unk_9C = 0;
    menu->unk_A0 = 3;
    return 1;
}
