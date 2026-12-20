/* SetTargetCollisionFilter__15StealthTakeDownii -- 72 bytes. LEVEL1.REL 0x120CE8 (14 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x2A; 4 of 18 words differ.
 * The instruction sequence is identical to retail except that the vtable
 * pointer and the function pointer swap temporary registers: the compiler
 * puts the vtable in one temporary and the function pointer in the other,
 * retail does the reverse. The class is register allocation.
 *
 * Forwards two integer filter arguments to a virtual setter on the
 * collision controller reached through the target, using the controller
 * found at one field if a flag bit is set on the holder and otherwise a
 * null pointer.
 *
 * Reopen with the vtable accessed through a typed struct member and the
 * function pointer fetched into its own local before the this-adjustment is
 * computed, which may change which temporary the allocator hands the first
 * load.
 */
typedef void (*CollisionSetFilterFn)(char *self, int a, int b);

void SetTargetCollisionFilter__15StealthTakeDownii(char *self, int a, int b)
{
    char *obj = *(char **)(self + 0x10);
    char *holder = *(char **)(*(char **)(obj + 0x40) + 0x10);
    char *ctl = 0;
    char *vt;

    if (*(unsigned int *)(holder + 0x3C) & 0x4000) {
        ctl = *(char **)(obj + 0x58);
    }
    vt = *(char **)(ctl + 4);
    ((CollisionSetFilterFn)(*(void **)(vt + 0x14)))(ctl + *(short *)(vt + 0x10), a, b);
}
