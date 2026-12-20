/* CanActivate__14BasicKnockback -- 56 bytes. LEVEL1.REL 0x237B58 (18 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x10; 6 of 14 words differ. The compiled body
 * is 52 bytes.
 * The skip branch in the attempt lands one instruction earlier than retail.
 * Retail normalises the call result with sltu into the return register and
 * then copies it into the result register before the join; the attempt
 * normalises directly into the result register and omits the extra copy.
 * Mismatch class: result copy at the join (register allocation).
 *
 * Reports whether a knockback can activate: if a flag byte in the attached
 * record is clear, it returns the boolean result of the knockback validity
 * check, otherwise zero.
 *
 * Reopen with an early-return layout: return zero directly on the flagged
 * path, and return the validity check's boolean result on the other path,
 * so the normalised value never passes through a shared result variable.
 * The ternary and temporary-variable forms were already tried.
 */
extern int IsValid__14BasicKnockback(void *self);

int CanActivate__14BasicKnockback(void *self)
{
    int result;

    result = 0;
    if (*(unsigned char *)(*(char **)((char *)self + 0xC) + 0x30) == 0) {
        result = IsValid__14BasicKnockback(self) ? 1 : 0;
    }
    return result;
}
