/* FE.REL 0x0D8DE8, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x0D8DF4 (32 bytes linked).
 * Confirm the field types and the source ordering before retrying.
 */

/* Access the fields addressed by this method. */

void SetARGB__7ApeRGBAUi(unsigned char *self, unsigned int arg1)
{
    *(unsigned char *)((self) + 0x3) = ((unsigned int)(arg1) >> 24);
    *(unsigned char *)((self) + 0x1) = ((unsigned int)(arg1) >> 8);
    *(unsigned char *)((self)) = ((unsigned int)(arg1) >> 16);
    *(unsigned char *)((self) + 0x2) = arg1;
}
