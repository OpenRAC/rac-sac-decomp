/* Tim2GetUserData__FP18TIM2_PICTUREHEADERPi -- 88 bytes. FE.REL 0x087698 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x2F; 2 of 22 words differ.
 * Retail uses ordinary conditional branches with the return-value moves
 * placed in their delay slots, while the compiled code emits the
 * branch-likely forms for the tag test and the size-pointer test. The
 * delay-slot instructions are otherwise the same. Mismatch class: branch
 * layout.
 *
 * Finds the user space of a TIM2 picture. If it carries the expected tag,
 * it optionally reports the stored size and returns the data after a
 * 16-byte header; otherwise it returns the user space itself, or null when
 * there is none.
 *
 * Reopen with a single return-value variable assigned in each arm and one
 * return at the end (or the null and tag tests merged into one condition),
 * which could steer the compiler away from branch-likely; earlier hoisted
 * variants changed register allocation, so combine it with leaving the user
 * pointer's register choice alone.
 */
typedef struct TIM2_PICTUREHEADER TIM2_PICTUREHEADER;

extern char *Tim2GetUserSpace__FP18TIM2_PICTUREHEADERPi(TIM2_PICTUREHEADER *header, int *size);

void *Tim2GetUserData__FP18TIM2_PICTUREHEADERPi(TIM2_PICTUREHEADER *header, int *size)
{
    char *user;

    user = Tim2GetUserSpace__FP18TIM2_PICTUREHEADERPi(header, size);
    if (user == 0) {
        return 0;
    }
    if (*(int *)user == 0x745865) {
        if (size) {
            *size = *(int *)(user + 8);
        }
        return user + 16;
    }
    return user;
}
