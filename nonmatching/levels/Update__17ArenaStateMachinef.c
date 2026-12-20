/* Update__17ArenaStateMachinef -- 64 bytes. LEVEL3.REL 0x156028 (5 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x10; 2 of 16 words differ.
 * The only difference is the prologue: retail copies the float argument
 * into its saved float register before saving the return address, while the
 * compiled code saves the return address first. The call sequence is
 * identical. Mismatch class: instruction scheduling in the prologue.
 *
 * Runs a helper on the arena's sub-object, then calls the base
 * state-machine update with the same delta time.
 *
 * Reopen by copying the float argument into a local at the top of the
 * function and passing that local to the base update after the helper call,
 * so the value must survive the call and the compiler may place its copy
 * ahead of the return-address save.
 */
extern void func_L03_155830(void *obj);
extern void Update__12StateMachinef(void *self, float dt);

void Update__17ArenaStateMachinef(void *self, float dt) {
    func_L03_155830((char *)self + 0x14);
    Update__12StateMachinef(self, dt);
}
