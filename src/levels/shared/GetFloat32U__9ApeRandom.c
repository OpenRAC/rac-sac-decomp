/* GetFloat32U__9ApeRandom -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the current random value scaled to the range zero to one and
 * advances the generator.
 */

typedef struct ApeRandom {
    int value;  /* 0x00 */
    int seed;   /* 0x04 */
} ApeRandom;

extern unsigned int _GetNextInt__9ApeRandom(ApeRandom *random);

float GetFloat32U__9ApeRandom(ApeRandom *self)
{
    float result = self->value * (1.0f / 65535.0f);

    _GetNextInt__9ApeRandom(self);
    return result;
}
