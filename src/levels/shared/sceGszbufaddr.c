/* sceGszbufaddr -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the page where the depth buffer starts for a frame buffer of the given
 * pixel format and size: behind one frame buffer in interlaced frame mode, else
 * behind two.
 *
 * Ported from OpenRAC/rac5-sm-decomp, src/boot/sceGszbufaddr.c.
 */

typedef struct GsParam {
    short interlace;
    short outputMode;
    short frameMode;
    short version;
} GsParam;

extern GsParam *sceGsGetGParam(void);

short sceGszbufaddr(short format, short width, short height)
{
    GsParam *parameters;
    int pagesWide;
    int pagesHigh;

    parameters = sceGsGetGParam();
    pagesWide = (width + 63) / 64;
    if (format & 2) {
        pagesHigh = (height + 63) / 64;
    } else {
        pagesHigh = (height + 31) / 32;
    }
    if ((*(unsigned long *)parameters & 0x0000FFFF0000FFFFUL) == 1) {
        return pagesWide * pagesHigh;
    }
    return pagesWide * pagesHigh * 2;
}
