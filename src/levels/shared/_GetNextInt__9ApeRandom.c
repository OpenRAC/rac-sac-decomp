/* _GetNextInt__9ApeRandom -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Advances the generator: mixes two rotations of the state with a constant,
 * keeps the upper 16 bits as the current value and returns the new state.
 */

typedef struct ApeRandom {
    unsigned int value;             /* 0x00: 16 random bits */
    unsigned int state;             /* 0x04 */
} ApeRandom;

static __inline__ unsigned int SwapHalves(unsigned int value)
{
    unsigned int high = value >> 16;
    unsigned int low = value << 16;

    return high | low;
}

unsigned int _GetNextInt__9ApeRandom(ApeRandom *self)
{
    unsigned int state = self->state;
    unsigned int mixed;

    mixed = (state << 4) | (state >> 28);
    mixed += SwapHalves(state);
    mixed ^= 0x87654321;
    self->state = (mixed << 16) | (mixed >> 16);
    self->value = self->state >> 16;
    return self->state;
}
