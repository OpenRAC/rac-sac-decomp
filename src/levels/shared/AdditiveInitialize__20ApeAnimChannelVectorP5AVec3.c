/* AdditiveInitialize__20ApeAnimChannelVectorP5AVec3 -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts an additive blend of vector keys: from one for the channel whose
 * identifier marks a scale, from zero for all others.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct ApeAnimChannelVector {
    char pad_00[0x28];
    unsigned int id;        /* 0x28 */
} ApeAnimChannelVector;

extern const u128 _10AVec3Const$ONE;
extern const u128 _10AVec3Const$ZERO;

void AdditiveInitialize__20ApeAnimChannelVectorP5AVec3(ApeAnimChannelVector *self, u128 *sum)
{
    if (self->id == 0x4B1112A) {
        *sum = _10AVec3Const$ONE;
    } else {
        *sum = _10AVec3Const$ZERO;
    }
}
