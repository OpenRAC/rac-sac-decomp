/* func_FE_088DD8 -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Multiplies two numbers and divides the product by 64, rounding toward zero.
 * The first parameter is not used.
 */

int func_FE_088DD8(void *self, int a, int b)
{
    return a * b / 64;
}
