/* GCSENEMY_KnockMotorRefreshConfig__FP25GCSENEMY_KnockMotorConfig -- 52 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Sets up the overdamped spring of a knock motor from its two settings and the
 * time step of 1/25 second.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_FD9C8.c.
 */

typedef struct {
    float a;
    float b;
    char sub[8];
} S;

extern void MU_OverdampedSpringSetup__FP11SpringCoefffff(char *sub, float x, float y, float z);

void GCSENEMY_KnockMotorRefreshConfig__FP25GCSENEMY_KnockMotorConfig(S *p)
{
    MU_OverdampedSpringSetup__FP11SpringCoefffff(p->sub, p->a, p->b, 1.0f / 25.0f);
}
