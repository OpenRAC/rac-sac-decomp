/* func_L01_017B00 -- 64 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Calls MU_UnderdampedSpringSetup with the address of a module-local spring
 * coefficient object (not exported by the symbol table) and three float
 * constants: 0x427B53D1 = 62.831853 (20*pi), 0x41A00000 = 20.0 and 0x3D23D70A
 * = 0.04 (1/25). The constants are written as the exact decimal values
 * the retail holds, because the compiler's own folding of 20*pi is one ulp
 * off.
 */

typedef struct SpringCoeffs SpringCoeffs;

extern SpringCoeffs g_springCoefficients_L01_31A668;

extern void MU_UnderdampedSpringSetup__FP11SpringCoefffff(SpringCoeffs *coefficients,
                                                          float frequency,
                                                          float damping,
                                                          float ratio);

void func_L01_017B00(void)
{
    MU_UnderdampedSpringSetup__FP11SpringCoefffff(&g_springCoefficients_L01_31A668,
                                                   62.831851959228516f,
                                                   20.0f,
                                                   0.04f);
}
