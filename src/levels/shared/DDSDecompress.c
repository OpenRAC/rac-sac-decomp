/* DDSDecompress -- 308 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Unpacks the image of a DDS file to 32-bit colours. An unknown format gives a white image.
 */

extern int DDSGetInfo(const void *file, int *width, int *height, unsigned int *format);
extern int F_089BD8(const void *file, int width, int height, void *out);
extern int F_0897F8(const void *file, int width, int height, void *out);
extern int F_089B98(const void *file, int width, int height, void *out);
extern int F_089908(const void *file, int width, int height, void *out);
extern int F_089BB8(const void *file, int width, int height, void *out);
extern int F_089A50(const void *file, int width, int height, void *out);
extern void *memset(void *dest, int value, unsigned int size);

int DDSDecompress(const void *file, void *out)
{
    int width;
    int height;
    unsigned int format;
    int result;

    result = DDSGetInfo(file, &width, &height, &format);
    if (result != 0)
        return result;
    switch (format) {
    case 0:
        return F_089BD8(file, width, height, out);
    case 1:
        return F_0897F8(file, width, height, out);
    case 2:
        return F_089B98(file, width, height, out);
    case 3:
        return F_089908(file, width, height, out);
    case 4:
        return F_089BB8(file, width, height, out);
    case 5:
        return F_089A50(file, width, height, out);
    case 6:
    default:
        memset(out, 0xFF, width * height * 4);
        return -1;
    }
}
