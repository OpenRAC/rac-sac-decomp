/* GLOBALVARS_GetLevelToLoad__Fv -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the requested level when it is positive, otherwise the word before
 * it.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_027C40.c.
 */

extern int pGV[];

struct Object {
    char pad[0xECC];
    int fECC;
    int fED0;
};

int GLOBALVARS_GetLevelToLoad__Fv(void)
{
    struct Object *object = (struct Object *)pGV[0];
    int count = object->fED0;

    if (count > 0)
        return count;
    return object->fECC;
}
