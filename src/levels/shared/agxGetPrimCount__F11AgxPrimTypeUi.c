/* agxGetPrimCount__F11AgxPrimTypeUi -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the number of primitives that a run of vertices makes: points, separate
 * lines, a line strip, separate triangles, a strip or a fan.
 */

unsigned int agxGetPrimCount__F11AgxPrimTypeUi(int type, unsigned int count)
{
    switch (type) {
    case 0:
        return count;
    case 1:
        return count / 2;
    case 2:
        return count - 1;
    case 3:
        return count / 3;
    case 4:
    case 5:
        return count - 2;
    default:
        return 0;
    }
}
