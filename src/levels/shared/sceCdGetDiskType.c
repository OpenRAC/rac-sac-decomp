/* sceCdGetDiskType -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the disk type, or 0 when the query gives -1.
 */

extern int sceCdGetDiskType2(void);

int sceCdGetDiskType(void)
{
    int type = sceCdGetDiskType2();

    return type == -1 ? 0 : type;
}
