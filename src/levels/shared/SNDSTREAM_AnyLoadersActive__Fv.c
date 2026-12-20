/* SNDSTREAM_AnyLoadersActive__Fv -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Scans the five sound-stream loader slots and reports whether any of them is
 * flagged active.
 */

struct SndStreamLoader {
    unsigned char pad_00[0x1C];     /* 0x00 */
    unsigned int flags;             /* 0x1C; bit 4 = active */
    unsigned char pad_20[4];        /* 0x20 */
};

extern struct SndStreamLoader D_FE_00141478[];

int SNDSTREAM_AnyLoadersActive__Fv(void)
{
    unsigned int i;

    for (i = 0; i < 5; i++) {
        if ((D_FE_00141478[i].flags >> 4) & 1)
            return 1;
    }
    return 0;
}
