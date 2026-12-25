/* func_00113C90 -- 96 bytes.
 *
 * A function of the boot executable at 0x00113C90; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Registers the texture of a wad file: its data starts 0xC0 bytes into the
 * file and the header holds its size. Returns the index of the texture, or
 * 0xFFFFFFFF without a header or when all 128 places are taken. The value that
 * func_00113CF0 gives back through its last argument is not used; it is set to 0
 * before the call, as in the retail code.
 */

typedef struct {
    char pad_00[0x68];
    unsigned int size;          /* 0x68 */
    char pad_6C[0x54];
    unsigned char data[1];      /* 0xC0 */
} WadHeader;

extern int D_001B1AB4; /* number of registered textures */
extern const char D_001FB938[]; /* "No wad file header for load texture" */

extern int func_00186368(const char *format, ...); /* printf */
extern unsigned int func_00113CF0(void *data, unsigned int size, int count, int *out);

unsigned int func_00113C90(WadHeader *header)
{
    int result;

    if (header == 0) {
        func_00186368(D_001FB938);
        return 0xFFFFFFFF;
    }
    if (D_001B1AB4 >= 128)
        return 0xFFFFFFFF;
    result = 0;
    return func_00113CF0(header->data, header->size, 1, &result);
}
