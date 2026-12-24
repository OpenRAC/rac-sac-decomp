/* SetGlowAlpha__8TeleportUi -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts an alpha value in the colour that rises during the first eight
 * frames of the effect and stays full afterwards.
 */

typedef struct Teleport {
    char pad_00[0x1C];
    unsigned int frames;            /* 0x1C */
} Teleport;

unsigned int SetGlowAlpha__8TeleportUi(Teleport *self, unsigned int color)
{
    unsigned char alpha = 0xFF;

    color &= 0xFFFFFF;
    if (self->frames < 8) {
        unsigned char level = self->frames;

        alpha = level | ((level << 5) | (level << 3));
    }
    return color | (alpha << 24);
}
