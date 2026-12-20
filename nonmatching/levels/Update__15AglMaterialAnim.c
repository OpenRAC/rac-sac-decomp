/* Update__15AglMaterialAnim -- 120 bytes. FE.REL 0x06DBB0 (31 placements).
 *
 * Not a match. Profile divpad:-O2 -G0.
 * First difference: body byte 0x32; 5 of 30 words differ.
 * The prologue, early return and calls match. Retail stores the new word
 * before loading the time delta, whereas the compiled code loads the delta
 * first, and the delta load addresses the shared static differently.
 * Mismatch class: instruction scheduling of a load against a store.
 *
 * Refreshes the material animation's stored word from the engine instance
 * when it changed, then advances its three channels by the shared time
 * delta; returns early if the word is unchanged.
 *
 * Reopen with the delta read directly as the argument of the first channel
 * update (kept alive across calls by the compiler) so the load follows the
 * store; also needs the retail definition of the manager's static to check
 * the symbol reference.
 */
struct AglMaterialAnim {
    int instanceWord;               /* 0x00 */
    unsigned char pad004[4];
    unsigned char channel0[0x30];   /* 0x08 */
    unsigned char channel1[0x30];   /* 0x38 */
    unsigned char channel2[0x30];   /* 0x68 */
};

extern int *Inst__3Ape(void);
extern void Update__22AglMaterialAnimChannelf(void *channel, float dt);
extern float _18AglMaterialAnimMgr$s_timeDelta;

void Update__15AglMaterialAnim(struct AglMaterialAnim *self)
{
    float dt;

    if (self->instanceWord == *Inst__3Ape()) {
        return;
    }
    self->instanceWord = *Inst__3Ape();
    dt = _18AglMaterialAnimMgr$s_timeDelta;
    Update__22AglMaterialAnimChannelf(self->channel0, dt);
    Update__22AglMaterialAnimChannelf(self->channel1, dt);
    Update__22AglMaterialAnimChannelf(self->channel2, dt);
}
