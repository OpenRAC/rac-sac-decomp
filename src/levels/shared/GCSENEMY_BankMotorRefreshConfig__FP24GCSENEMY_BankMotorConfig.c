/* Adapted from OpenRAC/rac5-sm-decomp, 6772c31caa36.
 * src/levels/15_giant_clank_metalis/LEVEL_15_0FDC38.c
 */

/* LEVEL_15:0x0FDC38 -- asks the erased routine for a float and stores it in
   the caller's record at +0x0C. */
typedef struct {
    char pad[8];
    float f_08;
    float f_0C;
} Rec;

extern float expf(float a0);

void GCSENEMY_BankMotorRefreshConfig__FP24GCSENEMY_BankMotorConfig(Rec *a0)
{
    a0->f_0C = expf(-a0->f_08);
}
