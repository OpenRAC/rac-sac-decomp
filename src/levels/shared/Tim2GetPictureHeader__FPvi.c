/* Tim2GetPictureHeader__FPvi -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the header of picture number index in a TIM2 block, or 0 with
 * a message when the index is out of range.
 */

typedef struct Tim2Header {
    char pad_00[5];
    unsigned char field_05;         /* +0x5 */
    unsigned short count_06;        /* +0x6 */
} Tim2Header;

extern int printf(const char *fmt, ...);
extern char D_FE_0012BB88[];

void *Tim2GetPictureHeader__FPvi(void *data, int index)
{
    Tim2Header *hdr = data;
    unsigned char *p;
    int i;

    if (index >= hdr->count_06) {
        printf(D_FE_0012BB88, index);
        return 0;
    }
    if (hdr->field_05 == 0) {
        p = (unsigned char *)data + 0x10;
    } else {
        p = (unsigned char *)data + 0x80;
    }
    for (i = 0; i < index; i++) {
        p += *(unsigned int *)p;
    }
    return p;
}
