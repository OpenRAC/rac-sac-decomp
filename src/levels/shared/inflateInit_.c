/* inflateInit_ -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initializes an inflate stream with the largest window.
 *
 * Follows zlib 1.2.3 inflate.c, Copyright (C) 1995-2005 Mark Adler (zlib licence).
 */

#define DEF_WBITS 15

typedef struct z_stream_s *z_streamp;

extern int inflateInit2_(z_streamp strm, int windowBits, const char *version, int stream_size);

int inflateInit_(z_streamp strm, const char *version, int stream_size)
{
    return inflateInit2_(strm, DEF_WBITS, version, stream_size);
}
