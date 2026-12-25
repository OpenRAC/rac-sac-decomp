/* func_0011D818 -- 56 bytes.
 *
 * A function of the boot executable at 0x0011D818; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Copies the whole picture of a movie to a buffer: calls the rectangle copy
 * with the source corner 0, 0 and the size of the movie.
 */

typedef struct Bink {
    unsigned int width;
    unsigned int height;
} Bink;

extern int func_0011AA98(Bink *bink, unsigned char *dest, int pitch, unsigned int dest_height,
                         unsigned int dest_x, unsigned int dest_y, unsigned int src_x, unsigned int src_y,
                         unsigned int width, unsigned int height, unsigned int flags);

int func_0011D818(Bink *bink, unsigned char *dest, int pitch, unsigned int dest_height, unsigned int dest_x,
                  unsigned int dest_y, unsigned int flags)
{
    return func_0011AA98(bink, dest, pitch, dest_height, dest_x, dest_y, 0, 0, bink->width, bink->height, flags);
}
