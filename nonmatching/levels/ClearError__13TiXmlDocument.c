/* FE.REL 0x0D90E8, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x0D90EA (32 bytes linked).
 * Confirm the field types and the source ordering before retrying.
 */

/* Access the fields addressed by this method. */

void ClearError__13TiXmlDocument(unsigned char *self)
{
    int field0 = *(const int *)((self) + 0x24);
    *(unsigned int *)((self) + 0x28) = 0;
    *(unsigned int *)((self) + 0x2C) = 0;
    *(unsigned int *)((self) + 0x24) = ((unsigned int)(((unsigned int)(field0) & (unsigned int)(-2))) & (unsigned int)(-1021));
}
