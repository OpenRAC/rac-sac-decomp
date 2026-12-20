/* CanActivate__10AlertMelee -- 68 bytes. LEVEL1.REL 0x237ED8 (2 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x1C; 6 of 17 words differ. The compiled body
 * is 64 bytes.
 * Same pattern as its sibling: the compiled boolean goes straight into the
 * result register, while retail routes it through v0 then copies, making
 * retail one instruction longer and moving the skip target. Mismatch class:
 * join copy and register allocation.
 *
 * Returns whether the conditional melee check passes; the check runs only
 * when the attached sub-object's type word equals 3, otherwise it returns
 * zero.
 *
 * Reopen with the result assigned in both arms of an if/else, or the check
 * moved into an inline helper whose return is the join value, since
 * temporary, ternary and conditional forms were already tried.
 */
extern int CanActivate__16ConditionalMelee(void *self, int state);

int CanActivate__10AlertMelee(unsigned char *self)
{
    int result = 0;
    void *sub = *(void **)(self + 0x18);
    int *vtable = *(int **)sub;

    if (vtable[4] == 3) {
        result = CanActivate__16ConditionalMelee(self, 3) != 0;
    }
    return result;
}
