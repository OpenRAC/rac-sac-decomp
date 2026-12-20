/* func_L03_136960 -- 60 bytes. LEVEL3.REL 0x136960 (5 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0xF; 1 of 15 words differ.
 * The only difference is how the address of a small stack array is formed:
 * retail uses a bitwise or against the stack pointer where the attempt uses
 * an add. Mismatch class: instruction selection for a stack address.
 *
 * Lowers a float field in a state object by a delta and clamps it at zero.
 *
 * Reopen with the two-element array declared with an explicit alignment
 * attribute, so the stack address is known to be aligned, then check
 * whether the compiler selects the bitwise-or form for it.
 */
void func_L03_136960(float decrement, char *state)
{
    float *field = (float *)(state + 0x274);
    float current = *field;
    float zero = 0.0f;
    float options[2];
    float *selected = &options[1];

    options[0] = current - decrement;
    options[1] = zero;
    if (zero < options[0]) {
        selected = options;
    }
    *field = *selected;
}
