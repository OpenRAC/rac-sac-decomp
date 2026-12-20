/* AllocRegion__6ApePVS -- 36 bytes, FE.REL:0x0AFA78 (31 placements).
 * Not a match.
 *
 * Returns the next free 0x60-byte region of the table and increments the
 * byte count at 0x10; there is no bound check.
 *
 * Profile gnu-ee-20261015 (-O2 -G0): first difference at body byte 0x8. The retail keeps the old count with a
 * plain register copy; every post-increment form here zero-extends it
 * (andi 0xFF), and forms with a separate index drop the copy.
 *
 * Reopen with a source form that keeps the unextended count live across the increment
 * (for example the C++ inline accessor that built the address).
 */

typedef struct ApePVSRegion {
    unsigned char regionID;     /* 0x00 */
    char pad_01[0x5F];
} ApePVSRegion;

typedef struct ApePVS {
    char pad_00[0x10];
    unsigned char regionCount;  /* 0x10 */
    char pad_11[0xF];
    ApePVSRegion regions[1];    /* 0x20 */
} ApePVS;

ApePVSRegion *AllocRegion__6ApePVS(ApePVS *self)
{
    return &self->regions[self->regionCount++];
}
