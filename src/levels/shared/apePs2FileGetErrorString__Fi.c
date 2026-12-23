/* apePs2FileGetErrorString__Fi -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the text for a PS2 file system error code, or a formatted
 * "unknown" message when the code is not in the table.
 */

typedef struct ApePs2FileError {
    int code;          /* 0x00 */
    const char *text;  /* 0x04 */
} ApePs2FileError;

extern ApePs2FileError D_FE_0010A530[35];
extern const char D_FE_00132480[];

extern const char *Make__9ApeStringPCce(const char *format, ...);

const char *apePs2FileGetErrorString__Fi(int code)
{
    unsigned int i;

    for (i = 0; i < 35; i++) {
        if (code == D_FE_0010A530[i].code) {
            return D_FE_0010A530[i].text;
        }
    }
    return Make__9ApeStringPCce(D_FE_00132480, code);
}
