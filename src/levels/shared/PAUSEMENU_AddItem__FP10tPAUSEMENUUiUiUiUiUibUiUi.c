/* PAUSEMENU_AddItem__FP10tPAUSEMENUUiUiUiUiUibUiUi -- 412 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Appends one item to a pause menu and returns 1. The first of its four text
 * layers is filled from the arguments and the other three are reset. Returns 0
 * when the menu is locked or its item buffer is full. As in the retail code, the
 * end of the buffer is tested again after the item is added, although the first
 * test already guarantees the room.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/shared/FRONTEND_012848.c.
 */

typedef struct {
    int unk_00;
    unsigned int unk_04;
    unsigned int unk_08;
    unsigned char unk_0C;
    char padC[3];
    int unk_10;
    unsigned int unk_14;
    unsigned int unk_18;
    char pad1C[0x24 - 0x1C];
    unsigned char unk_24;
    char pad25[3];
    int unk_28;
    int unk_2C;
} ItemLayer;

typedef struct {
    ItemLayer layers[4];
    float unk_C0;
    float unk_C4;
    unsigned int unk_C8;
    unsigned char unk_CC;
    unsigned char unk_CD;
    char padCE[2];
    int unk_D0;
    int unk_D4;
    int unk_D8;
    int unk_DC;
    int unk_E0;
} PauseMenuItem;

typedef struct {
    char pad0[0x28];
    unsigned int end;
    PauseMenuItem *cur;
    int unk_30;
    int cnt;
    char pad38[4];
    int unk_3C;
    float unk_40;
    float unk_44;
    char pad48[4];
    unsigned char unk_4C;
    unsigned char unk_4D;
    char pad4E[0x6C - 0x4E];
    int unk_6C;
    int unk_70;
} tPAUSEMENU;

int PAUSEMENU_AddItem__FP10tPAUSEMENUUiUiUiUiUibUiUi(tPAUSEMENU *p, unsigned int a1, unsigned int a2, unsigned int a3, unsigned int a4, unsigned int a5, int a6, unsigned int a7, unsigned int a8)
{
    PauseMenuItem *r;
    unsigned int k;

    if (p->unk_30)
        return 0;
    if (p->end - sizeof(PauseMenuItem) < (unsigned int)p->cur)
        return 0;
    r = p->cur;
    r->unk_CC = p->unk_4C;
    r->unk_CD = p->unk_4D;
    r->unk_C0 = p->unk_40;
    r->unk_C4 = p->unk_44;
    r->unk_C8 = 0xFFFFFFFF;
    r->unk_D0 = a2;
    r->unk_D4 = a3;
    r->unk_D8 = a4;
    r->unk_DC = a5;
    r->layers[0].unk_08 = p->unk_70;
    r->layers[0].unk_14 = p->unk_6C;
    r->layers[0].unk_10 = a7;
    r->layers[0].unk_0C = a6;
    r->layers[0].unk_00 = a1;
    r->layers[0].unk_04 = p->unk_3C;
    r->layers[0].unk_24 = 0;
    r->layers[0].unk_2C = a8;
    r->layers[0].unk_28 = 0;
    for (k = 1; k < 4; k++) {
        r->layers[k].unk_08 = 0xFFFFFFFF;
        r->layers[k].unk_14 = 0xFFFFFFFF;
        r->layers[k].unk_10 = 0;
        r->layers[k].unk_0C = 0;
        r->layers[k].unk_00 = 0;
        r->layers[k].unk_04 = 0xFFFFFFFF;
        r->layers[k].unk_18 = 0xFFFFFFFF;
        r->layers[k].unk_24 = 0;
        r->layers[k].unk_2C = a8;
        r->layers[k].unk_28 = 0;
    }
    p->cnt++;
    p->cur++;
    if (p->end < (unsigned int)p->cur) {
        p->cur = (PauseMenuItem *)p->end;
        return 0;
    }
    return 1;
}
