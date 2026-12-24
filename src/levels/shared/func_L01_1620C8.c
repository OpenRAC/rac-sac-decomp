/* func_L01_1620C8 -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears three pairs of words, the first word to zero and the second to all ones,
 * and returns the object.
 */

typedef struct {
    int value;       /* 0x0 */
    unsigned int id; /* 0x4 */
} ValueIdPair;

typedef struct {
    ValueIdPair pair[3]; /* 0x00 */
} PairSet;

static __inline__ void ClearPair(ValueIdPair *self) {
    self->value = 0;
    self->id = 0xFFFFFFFF;
}

PairSet *func_L01_1620C8(PairSet *self) {
    ClearPair(&self->pair[0]);
    ClearPair(&self->pair[1]);
    ClearPair(&self->pair[2]);
    return self;
}
