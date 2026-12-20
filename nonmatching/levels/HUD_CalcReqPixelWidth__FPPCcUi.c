/* HUD_CalcReqPixelWidth__FPPCcUi -- 108 bytes. FE.REL 0x0346C8 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x32; 4 of 27 words differ.
 * The loop index and running total have swapped callee-saved registers: the
 * attempt holds the total in the register retail uses for the index and
 * vice versa, which affects the loop body and the return. Mismatch class is
 * register allocation.
 *
 * Sums the font pixel length of each string in a counted array of strings,
 * returning 0 when the count is zero.
 *
 * Reopen only with a form outside the declaration-order and loop-shape
 * variants already tried, such as walking the array through a pointer
 * rather than indexing it.
 */
extern int HUD_FontStringPixelLength__FPCc(const char *s);

int HUD_CalcReqPixelWidth__FPPCcUi(const char **strs, unsigned int count)
{
    int total = 0;
    unsigned int i = 0;

    if (count != 0) {
        do {
            total = total + HUD_FontStringPixelLength__FPCc(strs[i]);
            i++;
        } while (i < count);
    }
    return total;
}
