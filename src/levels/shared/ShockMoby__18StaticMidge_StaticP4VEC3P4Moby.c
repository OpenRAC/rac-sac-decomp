/* ShockMoby__18StaticMidge_StaticP4VEC3P4Moby -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Allocates a shock bolt, binds it to the moby and starts its electric
 * effect with a fixed lifetime value.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_16B390.c.
 */

extern int ShockBoltData_Alloc__Ff(float value);
extern char *ShockBoltData_GetPointer__FUi(unsigned int handle);
extern void MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(const void *moby, void *out, int a, int b);
extern void Electric_Start__FP13Electric_DataPC15Electric_ConfigPC4VEC3N22(
    void *data, const void *config, const void *pos, void *target, const void *up);
extern char D_L19_00278C58[];
extern char G_UpVector[];

int ShockMoby__18StaticMidge_StaticP4VEC3P4Moby(void *self, const void *pos, void *moby)
{
    int ret;
    char *obj;

    ret = ShockBoltData_Alloc__Ff(1.0f);
    obj = ShockBoltData_GetPointer__FUi(ret);
    if (obj != 0) {
        *(void **)(obj + 0x44) = moby;
        MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(moby, obj + 0x48, 0, 0);
        *(void **)(obj + 0x40) = D_L19_00278C58;
        Electric_Start__FP13Electric_DataPC15Electric_ConfigPC4VEC3N22(
            obj + 4, D_L19_00278C58, pos, obj + 0x48, G_UpVector);
        *(int *)(obj + 0x68) = 3;
        *(float *)(obj + 0x60) = 15.0f;
    }
    return ret;
}
