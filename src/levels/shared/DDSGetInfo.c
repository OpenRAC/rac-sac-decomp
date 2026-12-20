/* DDSGetInfo -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Validates a DDS image header (magic word and 124-byte header size), stores
 * its width and height through the optional output pointers, then hands the
 * header to a follow-up routine. Returns 0 on success, -1 when the header is
 * missing or not a valid DDS header.
 */

extern int D_FE_0012BED8;
extern int DDSLittleLong__Fi(int value);
extern void func_FE_088F18(void *header, void *arg);

int DDSGetInfo(void *dds, int *width, int *height, void *arg)
{
    int *hdr = (int *)dds;

    if (dds == 0) {
        return -1;
    }
    if (hdr[0] != D_FE_0012BED8) {
        return -1;
    }
    if (DDSLittleLong__Fi(hdr[1]) != 0x7C) {
        return -1;
    }
    if (width != 0) {
        *width = DDSLittleLong__Fi(hdr[4]);
    }
    if (height != 0) {
        *height = DDSLittleLong__Fi(hdr[3]);
    }
    func_FE_088F18(dds, arg);
    return 0;
}
