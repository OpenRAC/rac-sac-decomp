/* func_L01_1620F0 -- 24 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears a pair of words, the first to zero and the second to all ones, and returns
 * the object.
 */

typedef struct {
    int value;       /* 0x0 */
    unsigned int id; /* 0x4 */
} ValueIdPair;

ValueIdPair *func_L01_1620F0(ValueIdPair *self) {
    self->value = 0;
    self->id = 0xFFFFFFFF;
    return self;
}
