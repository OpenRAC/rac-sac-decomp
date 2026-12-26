/* GetLogging__7ApeFile -- 16 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 */

extern unsigned char _7ApeFile$s_Globals;

int GetLogging__7ApeFile(void)
{
    return _7ApeFile$s_Globals & 1;
}
