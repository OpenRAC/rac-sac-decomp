/* func_FE_088BF8 -- 364 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sends an image to the memory of the graphics chip, in bands that fit one transfer.
 */

typedef struct sceGsLoadImage {
    int words[24];
} sceGsLoadImage;

extern int sceGsSetDefLoadImage(sceGsLoadImage *image, short dbp, short dbw, short dpsm, short x, short y, short w, short h);
extern void FlushCache(int operation);
extern int sceGsExecLoadImage(sceGsLoadImage *image, void *source);
extern int sceGsSyncPath(int mode, unsigned short timeout);

void func_FE_088BF8(int format, int address, int bufferWidth, int width, int height, char *pixels)
{
    sceGsLoadImage image;
    int pitch;
    int rows;
    int y;

    switch (format) {
    case 0:
    case 48:
        pitch = width * 4;
        break;
    case 1:
    case 49:
        pitch = width * 3;
        break;
    case 2:
    case 10:
    case 50:
    case 58:
        pitch = width * 2;
        break;
    case 19:
    case 27:
        pitch = width;
        break;
    case 20:
    case 36:
    case 44:
        pitch = width / 2;
        break;
    default:
        return;
    }
    rows = 0x7FFC0 / pitch;
    y = 0;
    while (y < height) {
        char *source;

        if (y + rows > height)
            rows = height - y;
        sceGsSetDefLoadImage(&image, address, bufferWidth, format, 0, y, width, rows);
        source = pixels + pitch * y;
        FlushCache(0);
        sceGsExecLoadImage(&image, source);
        sceGsSyncPath(0, 0);
        y += rows;
    }
}
