/* GU_SwapSpring_V4__FP9SPRING_V4T0 -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Exchanges the full contents of two vector springs through a temporary.
 */

typedef struct {
    float data[16]; /* 0x00 */
} SPRING_V4;

extern void GU_CopySpring_V4__FP9SPRING_V4T0b(SPRING_V4 *dst, SPRING_V4 *src, int copyAll);

void GU_SwapSpring_V4__FP9SPRING_V4T0(SPRING_V4 *a, SPRING_V4 *b)
{
    SPRING_V4 tmp;

    GU_CopySpring_V4__FP9SPRING_V4T0b(&tmp, b, 1);
    GU_CopySpring_V4__FP9SPRING_V4T0b(b, a, 1);
    GU_CopySpring_V4__FP9SPRING_V4T0b(a, &tmp, 1);
}
