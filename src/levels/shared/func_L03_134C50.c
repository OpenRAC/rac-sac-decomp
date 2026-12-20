/* func_L03_134C50 -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Forwards the grindrail spark emitter update to the controller, passing
 * the controller's sub-object at offset 0xD68 as the first argument.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_056AE8.c.
 */

extern void GrindrailController_UpdateSparkEmitters__FP33GrindrailController_SparkEmittersPC7MATRIX4PC4VEC3N22(
    void *emitters, void *a, void *b, void *c, void *d);

void func_L03_134C50(char *a, void *b, void *c, void *d)
{
    GrindrailController_UpdateSparkEmitters__FP33GrindrailController_SparkEmittersPC7MATRIX4PC4VEC3N22(
        a + 0xD68, a, b, c, d);
}
