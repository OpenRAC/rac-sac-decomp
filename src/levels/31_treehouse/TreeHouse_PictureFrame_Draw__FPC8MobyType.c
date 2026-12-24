/* TreeHouse_PictureFrame_Draw__FPC8MobyType -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fades the screen in or out while the picture frame changes the view.
 */

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode; /* 0x45 */
    char pad_46[0x2A];
    float timer; /* 0x70 */
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys; /* 0x0C */
} MobyType;

extern void TreeHouse_PictureFrame_ScreenFade__Ff(float strength);

void TreeHouse_PictureFrame_Draw__FPC8MobyType(const MobyType *type)
{
    Moby *moby = type->mobys;
    float t = moby->timer * 0.666666687f;

    switch (moby->mode) {
    case 2:
    case 5:
        TreeHouse_PictureFrame_ScreenFade__Ff(1.0f - t);
        break;
    case 1:
    case 4:
        TreeHouse_PictureFrame_ScreenFade__Ff(t);
        break;
    }
}
