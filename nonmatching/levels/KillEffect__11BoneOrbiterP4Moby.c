/* KillEffect__11BoneOrbiterP4Moby -- 72 bytes. LEVEL5.REL 0x0E0908 (3 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x12; 4 of 18 words differ.
 * The code is the same shape, but the effect pointer and the callback
 * pointer are held in swapped temporaries (v0 and v1) compared with retail,
 * which changes the load, the half-word read and the indirect call
 * registers. The store and counter tail matches. Mismatch class is register
 * allocation.
 *
 * Calls the effect object's kill callback with the effect's adjusted
 * position (self plus a stored offset), clears a field at offset 0x30 on
 * the object, and decrements a module-wide live-effect counter.
 *
 * Reopen with the effect typed as a struct that has the callback and the
 * offset as real members, and the call written directly through that member
 * instead of a local function pointer, then re-measure the two swapped
 * temporaries.
 */
extern int D_L05_002039A0;

void KillEffect__11BoneOrbiterP4Moby(unsigned char *self)
{
    unsigned char *effect = *(unsigned char **)(self + 0x8);
    void (*kill)(void *pos) = *(void (**)(void *))(effect + 0x24);

    kill(self + *(short *)(effect + 0x20));
    *(int *)(self + 0x30) = 0;
    D_L05_002039A0--;
}
