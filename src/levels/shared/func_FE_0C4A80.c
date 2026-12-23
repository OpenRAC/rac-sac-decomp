/* func_FE_0C4A80 -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Searches a buffer for the 0, 0, 0xFF, 0xFF pattern, continuing from the number
 * of pattern bytes found so far; returns the number of bytes used.
 *
 * Follows syncsearch of zlib 1.2.3 inflate.c, Copyright (C) 1995-2005 Mark Adler
 * (zlib licence).
 */

unsigned func_FE_0C4A80(unsigned *have, unsigned char *buf, unsigned len)
{
    unsigned got;
    unsigned next;

    got = *have;
    next = 0;
    while (next < len && got < 4) {
        if ((int)(buf[next]) == (got < 2 ? 0 : 0xff))
            got++;
        else if (buf[next])
            got = 0;
        else
            got = 4 - got;
        next++;
    }
    *have = got;
    return next;
}
