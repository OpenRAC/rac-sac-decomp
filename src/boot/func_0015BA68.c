/* func_0015BA68 -- 60 bytes.
 *
 * A function of the boot executable at 0x0015BA68; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sets the length of one mixing block of a system and, from the number of
 * blocks, the length of the whole buffer. Returns 0, 32 once the system is
 * initialised, or 37 for a length of 0 or fewer than two blocks.
 */

typedef struct System {
    char pad_000[0x10];
    int initialised;
    char pad_014[0x504];
    unsigned int blockLength;
    unsigned int bufferLength;
} System;

int func_0015BA68(System *self, unsigned int blockLength, int blockCount)
{
    if (self->initialised) return 32;
    if (!blockLength || blockCount < 2) return 37;
    self->blockLength = blockLength;
    self->bufferLength = blockLength * blockCount;
    return 0;
}
