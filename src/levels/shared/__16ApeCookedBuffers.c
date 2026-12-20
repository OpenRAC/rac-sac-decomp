/* __16ApeCookedBuffers -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Cooked-buffer constructor: constructs the four 12-byte cooked buffer
 * records that make up the object, then returns the object pointer.
 *
 * Adapted from OpenRAC/rac-sac-decomp src/levels/shared/__15AglMaterialAnim.c.
 */

extern void __15ApeCookedBuffer(void *buffer);

void *__16ApeCookedBuffers(void *self)
{
    char *b = (char *)self;
    int n = 3;

    do {
        n--;
        __15ApeCookedBuffer(b);
        b += 0xC;
    } while (n != -1);
    return self;
}
