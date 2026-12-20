/* IntroMovie_Update__FP4Mobyf -- 152 bytes. LEVEL1.REL 0x0E3D78 (11 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x3A; 4 of 38 words differ.
 * The calls and constants match. The counter byte is reloaded into a
 * different register than retail, and its store comes before the timer
 * store in the compiled code but after it in retail. Mismatch class is
 * register allocation with a small store reordering.
 *
 * Updates the intro movie object. On the first call it requests the movie
 * named by one of its bytes and arms a 20.0 timer while bumping a counter
 * byte; on later calls it counts the timer down and destroys the object
 * when the timer reaches zero.
 *
 * Reopen with the counter incremented by an explicit load, add and store
 * into a separate local after the timer assignment, or as a post-increment,
 * since the compiler is hoisting the byte store above the timer store here.
 */
typedef struct Obj {
    char pad0[0x45];
    unsigned char b45;       /* 0x45 */
    unsigned char b46;       /* 0x46 */
    char pad47[0x29];
    float timer;             /* 0x70 */
} Obj;

extern void VID_MovieRequest__FUibPFPv_vPviT1(unsigned int id, int loop, void (*cb)(void *),
                       void *ctx, int a4, int a5);
extern void MOBY_DestroyMoby__FP4MobybN21(Obj *o, int a1, int a2, int a3);

void IntroMovie_Update__FP4Mobyf(Obj *self, float unused)
{
    if (self->b46 == 0) {
        VID_MovieRequest__FUibPFPv_vPviT1(self->b45, 0, 0, 0, 0, 1);
        self->timer = 20.0f;
        self->b46 += 1;
    } else {
        self->timer = self->timer - 1.0f;
        if (self->timer <= 0.0f) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }
    }
}
