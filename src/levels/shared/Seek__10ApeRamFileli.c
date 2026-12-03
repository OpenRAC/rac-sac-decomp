/* Change the RAM file position for an absolute seek.
 * The compiler passes the long argument in a 64-bit register, but the
 * file stores and returns a signed 32-bit position.
 */

struct ApeRamFile {
    unsigned char unknown[0x100];
    int position;
};

long Seek__10ApeRamFileli(struct ApeRamFile *self, long offset, int origin)
{
    if (origin == 0)
        self->position = (int)offset;
    return self->position;
}
