/* MAGNABOOTS_FaceDamager__FP7RATCHETff -- 56 bytes. LEVEL3.REL 0x13DD90 (5 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x1C; 6 of 14 words differ. The compiled body
 * is 52 bytes.
 * Retail emits one more instruction. It loads a float from the player
 * object into the first float argument register in the delay slot of the
 * second call, so the movement update takes a float argument that the
 * attempt's two-argument prototype lacks. The attempt has no such load
 * there, and its epilogue shifts up by one instruction. This is a
 * call-argument mismatch, not scheduling.
 *
 * Builds a four-float vector for the player into a stack buffer through a
 * helper call, then passes that vector to the player movement update.
 *
 * Reopen once the movement update's true prototype is known (it probably
 * takes a trailing float) and the player struct layout around that field is
 * mapped. Then type the self parameter as the player struct and pass that
 * field as the extra argument.
 */
struct Vec4 {
    float v[4];
};

extern void func_L03_13DC70(void *self, struct Vec4 *out);
extern void MAGNABOOTS_UpdateMovement__FP7RATCHETP4VEC4f(void *self, struct Vec4 *vec);

void MAGNABOOTS_FaceDamager__FP7RATCHETff(void *self, float a, float b)
{
    struct Vec4 vec;

    func_L03_13DC70(self, &vec);
    MAGNABOOTS_UpdateMovement__FP7RATCHETP4VEC4f(self, &vec);
}
