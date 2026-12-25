/* ScrewChunk_MoveToY__FP4Mobyf -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the height of the chunk and lets the chunk react to its new place.
 */

typedef struct Moby {
    char pad_00[0x34];
    float height;               /* 0x34 */
} Moby;

extern void ScrewChunk_Moved__FP4Moby(Moby *self);

void ScrewChunk_MoveToY__FP4Mobyf(Moby *self, float y)
{
    self->height = y;
    ScrewChunk_Moved__FP4Moby(self);
}
