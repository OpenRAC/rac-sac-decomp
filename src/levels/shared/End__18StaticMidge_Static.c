/* End__18StaticMidge_Static -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Frees the three shock-bolt data handles stored at +0x28 of the object.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_16ABC8.c.
 */

extern void ShockBoltData_Free__FUi(unsigned int handle);

void End__18StaticMidge_Static(char *self)
{
    unsigned int *p;
    unsigned int i;

    i = 0;
    p = (unsigned int *)(self + 0x28);
    do {
        ShockBoltData_Free__FUi(*p);
        i++;
        p++;
    } while (i < 3);
}
