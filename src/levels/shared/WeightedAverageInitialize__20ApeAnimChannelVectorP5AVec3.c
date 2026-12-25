/* WeightedAverageInitialize__20ApeAnimChannelVectorP5AVec3 -- 20 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a weighted average of vector keys from zero.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

extern const u128 _10AVec3Const$ZERO;

void WeightedAverageInitialize__20ApeAnimChannelVectorP5AVec3(void *self, u128 *sum)
{
    *sum = _10AVec3Const$ZERO;
}
