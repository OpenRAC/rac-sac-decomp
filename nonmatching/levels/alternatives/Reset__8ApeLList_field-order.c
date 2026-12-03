/* FE.REL 0x0D8DD0, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x0D8DD0 (16 bytes linked).
 * Confirm the field types and the source ordering before retrying.
 */

/* Access the fields addressed by this method. */

void Reset__8ApeLList(unsigned char *self)
{
    *(unsigned int *)((self) + 0x8) = 0;
    *(unsigned int *)((self) + 0x4) = 0;
    *(unsigned int *)((self)) = 0;
}
