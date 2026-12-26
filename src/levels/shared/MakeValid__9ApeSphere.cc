/* MakeValid__9ApeSphere -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Raises the radius of the sphere to at least 0.001.
 */

typedef struct ApeSphere {
    float x, y, z;                          /* 0x00 */
    float radius;                           /* 0x0C */
} ApeSphere;

extern "C" void MakeValid__9ApeSphere(ApeSphere *self)
{
    self->radius = self->radius >? 0.001f;
}
