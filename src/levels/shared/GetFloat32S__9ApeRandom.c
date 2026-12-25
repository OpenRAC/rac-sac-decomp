/* GetFloat32S__9ApeRandom -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns a random number between -1 and 1.
 */

typedef struct ApeRandom ApeRandom;

extern float GetFloat32U__9ApeRandom(ApeRandom *self);

float GetFloat32S__9ApeRandom(ApeRandom *self)
{
    return GetFloat32U__9ApeRandom(self) * 2.0f - 1.0f;
}
