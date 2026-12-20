/* CAMDRIVER_SetBasisUp__FPC4VEC3b -- 136 bytes. LEVEL1.REL 0x00C3C8 (30 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x56; 7 of 34 words differ.
 * The copy and the call match, but in the tail the compiled code loads the
 * first two vector components into the float registers in the opposite
 * roles from retail, and it also places the integer clear one slot earlier
 * relative to the float stores. Mismatch class: float register allocation
 * plus a minor store-scheduling difference.
 *
 * Copies the given vector into the camera's stored up-basis block and, when
 * the flag is set, runs the look-at routine, then copies the vector into a
 * second block and clears a word just past the first block.
 *
 * Reopen with the tail written as an assignment from the whole source
 * struct or with the clear performed before the component copies, and
 * without the intermediate pointer, so the two float temporaries are
 * allocated in the other order.
 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

extern char D_L01_002D5BE4[];
extern void VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3N22(float *a, float *b, const float *c,
                        const float *d, const float *e);

void CAMDRIVER_SetBasisUp__FPC4VEC3b(const Vec3 *src, int flag)
{
    char *base = D_L01_002D5BE4;
    Vec3 *dst;

    *(Vec3 *)base = *src;
    if (flag != 0) {
        VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3N22((float *)(base + 0x10), (float *)(base + 0x28),
                                              (const float *)src, (float *)(base + 0x28),
                                              (float *)(base + 0x10));
        dst = (Vec3 *)(base + 0x1C);
        dst->x = src->x;
        dst->y = src->y;
        *(int *)(base + 0x0C) = 0;
        dst->z = src->z;
    }
}
