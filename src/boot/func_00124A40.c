/* func_00124A40 -- 68 bytes.
 *
 * A function of the boot executable at 0x00124A40; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Converts the marked blocks of a planar video frame to 32-bit pixels with
 * alpha. The mark bytes tell which blocks of 16 by 16 pixels have changed.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/YUV_blit_16a1bpp_mask.c.
 */

typedef struct YuvPlane YuvPlane;
typedef struct YuvFormat YuvFormat;

extern const YuvFormat D_001B78A0;
extern void func_00122750(unsigned int dest, unsigned int dest_x, unsigned int dest_y, int pitch,
                          const unsigned char *mask, int mask_pitch, const YuvPlane *planes, int src_x,
                          unsigned int src_y, unsigned int width, unsigned int height, unsigned int flags,
                          const YuvFormat *format);

void func_00124A40(unsigned int dest, unsigned int dest_x, unsigned int dest_y, int pitch,
                           const unsigned char *mask, int mask_pitch, const YuvPlane *planes, int src_x,
                           unsigned int src_y, unsigned int width, unsigned int height, unsigned int flags)
{
    func_00122750(dest, dest_x, dest_y, pitch, mask, mask_pitch, planes, src_x, src_y, width, height, flags,
                  &D_001B78A0);
}
