/* ExpatShared_CalcShirtType__FUiPUc -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the shirt an expat wears: the wanted one of four, or a random one when the
 * number is out of range. The result is cut to three bits although it already fits, as
 * in the original code.
 */

extern int rand(void);

static __inline__ float Random(void)
{
    return rand() * (1.0f / 2147483648.0f);
}

void ExpatShared_CalcShirtType__FUiPUc(unsigned int shirt, unsigned char *out)
{
    if (out != 0) {
        if (shirt >= 4)
            shirt = (int)(Random() * 4.0f);
        *out = shirt & 7;
    }
}
