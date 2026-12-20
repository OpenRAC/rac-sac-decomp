/* func_L01_0094C0 -- 268 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Dispatches a selector to a moby animation blend, using the four packed
 * byte entries of the argument record and the current entry value.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_031A70.c.
 */

typedef struct {
    unsigned char b0, b1, b2, b3;
} Bytes_t;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(void *obj, int id, int a, int b, float f, float g);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(void *obj, int flag);

void func_L01_0094C0(void *obj, int sel, Bytes_t s, int cur)
{
    switch (sel) {
    case 1:
        if (cur == s.b0)
            return;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(obj, s.b0, 0, 1, 0.15f, 0.0f);
        break;
    case 3:
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(obj, s.b3, 0, 1, 0.15f, 0.0f);
        break;
    case 4:
        if (cur == s.b3) {
            if (MOBY_CheckMobyAnimDone__FPC4Mobyb(obj, 1) == 0)
                return;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(obj, s.b1, 0, 1, 0.15f, 0.0f);
        } else {
            if (cur == s.b1)
                return;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(obj, s.b1, 0, 1, 0.15f, 0.0f);
        }
        break;
    case 5:
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(obj, s.b2, 0, 1, 0.15f, 0.0f);
        break;
    }
}
