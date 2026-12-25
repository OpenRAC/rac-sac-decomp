/* IsReadMode__7ApeFilePCc -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether an open mode string asks for reading.
 */

extern char *Strchr__9ApeStringPCci(const char *s, int c);

int IsReadMode__7ApeFilePCc(const char *mode)
{
    return Strchr__9ApeStringPCci(mode, 'r') != 0;
}
