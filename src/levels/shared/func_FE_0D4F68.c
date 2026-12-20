/* func_FE_0D4F68 -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Steps a three-byte cycle state held in the object, using a 12-byte table
 * copied to a local buffer.
 */

struct CycleState {
    char pad_00[5];
    unsigned char b5;               /* 0x05 */
    unsigned char b6;               /* 0x06 */
    unsigned char b7;               /* 0x07 */
};

struct CycleTable {
    char b[12];
};

extern char D_FE_0013F118[];

void func_FE_0D4F68(struct CycleState *self)
{
    struct CycleTable buf;

    buf = *(struct CycleTable *)D_FE_0013F118;
    self->b5 = self->b5 - 1;
    if ((self->b7 & 3) == 0) {
        buf.b[1] = 0x1D;
    }
    if (self->b5 == 0) {
        self->b6 = self->b6 - 1;
        if (self->b6 == 0) {
            if (self->b7 == 0) {
                self->b7 = 0x63;
            } else {
                self->b7 = self->b7 - 1;
            }
            self->b6 = 12;
        }
        self->b5 = buf.b[self->b6 - 1];
    }
}
