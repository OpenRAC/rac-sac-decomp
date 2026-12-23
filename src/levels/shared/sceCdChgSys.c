/* sceCdChgSys -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prints a message and returns 2.
 */

extern const char D_FE_0013F0E0[];
extern int scePrintf(const char *, ...);

int sceCdChgSys(void)
{
    scePrintf(D_FE_0013F0E0);
    return 2;
}
