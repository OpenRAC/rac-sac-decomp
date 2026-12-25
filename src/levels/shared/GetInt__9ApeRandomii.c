/* GetInt__9ApeRandomii -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Scales the current random value to the range from low to high, then advances
 * the generator, whose returned state is dropped. The largest random value,
 * 0xFFFF, gives high + 1.
 */

typedef struct ApeRandom {
    unsigned int value;             /* 0x00: 16 random bits */
    unsigned int state;             /* 0x04 */
} ApeRandom;

extern unsigned int _GetNextInt__9ApeRandom(ApeRandom *self);

int GetInt__9ApeRandomii(ApeRandom *self, int low, int high)
{
    unsigned int range = high - low + 1;
    int result = low + range * (unsigned short)self->value / 0xFFFF;

    _GetNextInt__9ApeRandom(self);
    return result;
}
