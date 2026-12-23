/* func_L01_1211E8 -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills an array with random numbers from 0 to 3, or with zeros while the global
 * switch is set.
 */

extern int D_L01_0026CC2C;
extern int rand(void);

static __inline__ float RandomUnit(void)
{
    return rand() * (1.0f / 2147483648.0f);
}

void func_L01_1211E8(unsigned char *out, unsigned int count)
{
    unsigned int i;

    for (i = 0; i < count; i++) {
        if (D_L01_0026CC2C != 0) {
            out[i] = 0;
        } else {
            out[i] = (int)(RandomUnit() * 4.0f);
        }
    }
}
