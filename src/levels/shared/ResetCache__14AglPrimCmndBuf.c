/* ResetCache__14AglPrimCmndBuf -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Invalidates the cached render state of the command buffer.
 */

struct AglPrimCmndBuf {
    char pad_00[0x30];
    unsigned int cache30;            /* 0x30 */
    unsigned int cache34;            /* 0x34 */
    char pad_38[8];
    float cache40;          /* 0x40 */
    char pad_44[0x3C];
    int cache80;            /* 0x80 */
    unsigned short cache84; /* 0x84 */
};

void ResetCache__14AglPrimCmndBuf(struct AglPrimCmndBuf *self)
{
    self->cache30 = 0xFFFFFFFF;
    self->cache34 = 0xFFFFFFFF;
    self->cache40 = 100000.0f;
    self->cache80 = -1;
    self->cache84 = 0xFFFF;
}
