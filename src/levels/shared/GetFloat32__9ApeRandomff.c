/* GetFloat32__9ApeRandomff -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns a random float between two limits.
 */

struct ApeRandom;

extern float GetFloat32U__9ApeRandom(struct ApeRandom *self);

float GetFloat32__9ApeRandomff(struct ApeRandom *self, float min, float max)
{
    return min + (max - min) * GetFloat32U__9ApeRandom(self);
}
