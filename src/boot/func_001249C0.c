/* func_001249C0 -- 52 bytes.
 *
 * A function of the boot executable at 0x001249C0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Converts a rectangle of a planar video frame to 32-bit pixels with alpha.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/YUV_blit_16a1bpp.c.
 */

typedef struct YuvPlane YuvPlane;
typedef struct YuvFormat YuvFormat;

extern const YuvFormat D_001B78A0;
extern void func_00122210(unsigned int dest, unsigned int dest_x, unsigned int dest_y, int pitch,
                          const YuvPlane *planes, unsigned int src_x, unsigned int src_y, unsigned int width,
                          unsigned int height, unsigned int flags, const YuvFormat *format);

void func_001249C0(unsigned int dest, unsigned int dest_x, unsigned int dest_y, int pitch, const YuvPlane *planes,
                      unsigned int src_x, unsigned int src_y, unsigned int width, unsigned int height,
                      unsigned int flags)
{
    func_00122210(dest, dest_x, dest_y, pitch, planes, src_x, src_y, width, height, flags, &D_001B78A0);
}
