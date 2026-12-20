/* Ratchet_Init__FP4Moby -- 80 bytes. LEVEL3.REL 0x1199D0 (5 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x4; 2 of 20 words differ.
 * Retail loads the 0x1400 size argument before clearing the fill-value
 * argument register; the compiled code does those argument setups in the
 * opposite order. The rest of the body matches, so this is an
 * argument-setup scheduling mismatch.
 *
 * Points the moby's context at an embedded 0x1400-byte block that starts
 * 0x10 bytes in, zeroes that block with memset, and binds it to the moby.
 *
 * Reopen with the 0x1400 length written as sizeof of the block's struct
 * type rather than a literal, keeping the zero fill as a literal, since the
 * order of the argument loads may follow how the length expression is
 * produced.
 */
typedef struct RI_Moby {
    char pad_00[0x58];
    char *ctx;                  /* 0x58 */
} RI_Moby;

extern void *memset(void *s, int c, unsigned int n);
extern void RATCHET_SetMoby__FP7RATCHETP4Moby(void *ratchet, RI_Moby *moby);

void Ratchet_Init__FP4Moby(RI_Moby *moby)
{
    char *ctx = moby->ctx;
    char *ratchet = ctx + 0x10;

    *(char **)ctx = ratchet;
    memset(ratchet, 0, 0x1400);
    RATCHET_SetMoby__FP7RATCHETP4Moby(ratchet, moby);
}
