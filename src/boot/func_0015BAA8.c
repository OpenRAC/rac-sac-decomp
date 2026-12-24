/* func_0015BAA8 -- 60 bytes.
 *
 * A function of the boot executable at 0x0015BAA8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Gives the length of one mixing block of a system and the number of blocks
 * in its buffer, each only when a place for it is given. Returns 0.
 */

typedef struct System {
    char pad_000[0x518];
    unsigned int blockLength;
    unsigned int bufferLength;
} System;

int func_0015BAA8(System *self, unsigned int *blockLength, int *blockCount)
{
    if (blockLength) *blockLength = self->blockLength;
    if (blockCount) *blockCount = self->bufferLength / self->blockLength;
    return 0;
}
