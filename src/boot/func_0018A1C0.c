/* func_0018A1C0 -- 40 bytes.
 *
 * A function of the boot executable at 0x0018A1C0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls the buffered descriptor writer with the descriptor of a stream, no
 * data and the flush argument 2, and returns its result. With these arguments
 * the writer writes nothing and returns 0; the retail code makes the call anyway.
 */

/* The part of a stdio stream that is used here. */
typedef struct {
    char pad_00[0x0E];
    short file; /* 0x0E */
} Stream;

extern int func_0018A1E8(int fd, const unsigned char *source, unsigned int size, int flush);

int func_0018A1C0(Stream *stream)
{
    return func_0018A1E8(stream->file, 0, 0, 2);
}
