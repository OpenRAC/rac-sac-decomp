/* CanActivate__22AlertFireProjectileLOS -- 68 bytes. LEVEL1.REL 0x237E20 (2 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x1C; 6 of 17 words differ. The compiled body
 * is 64 bytes.
 * Retail's skip branch lands one instruction further and the boolean is
 * normalised with sltu into the return register then copied to the result
 * register; the attempt normalises straight into the result register.
 * Mismatch class: join copy / boolean-result codegen shape.
 *
 * Reports whether the fire-projectile line-of-sight check passes, evaluated
 * only when the attached sub-object's state (read through its first word's
 * table entry at index 4) equals 3.
 *
 * Reopen with a temporary-variable or ternary form on this function itself:
 * only its sibling alert check was retried, with five source variants.
 */
extern int CanActivate__17FireProjectileLOS(void *self, int state);

int CanActivate__22AlertFireProjectileLOS(unsigned char *self)
{
    int result = 0;
    void *sub = *(void **)(self + 0x18);
    int *vtable = *(int **)sub;

    if (vtable[4] == 3) {
        result = CanActivate__17FireProjectileLOS(self, 3) != 0;
    }
    return result;
}
