/* FE.REL 0x0E2B80, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x0E2B81 (32 bytes linked).
 * Confirm the field types and the source ordering before retrying.
 */

/* Access the fields addressed by this method. */

void Set__10AglVtxRGBAUi(unsigned char *self, unsigned int arg1)
{
    *(unsigned char *)((self) + 0x3) = arg1;
    *(unsigned char *)((self)) = ((unsigned int)(arg1) >> 24);
    *(unsigned char *)((self) + 0x1) = ((unsigned int)(arg1) >> 16);
    *(unsigned char *)((self) + 0x2) = ((unsigned int)(arg1) >> 8);
}
