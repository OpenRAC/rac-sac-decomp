/* Ps2BinkBufferSetOffset__8AglMovieP13PS2BINKBUFFERii -- 24 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the movie picture on the screen, rounded down to multiples of eight pixels.
 */

typedef struct AglMovie {
    char pad_00[0x14];
    int offsetX;                    /* 0x14 */
    int offsetY;                    /* 0x18 */
} AglMovie;

void Ps2BinkBufferSetOffset__8AglMovieP13PS2BINKBUFFERii(AglMovie *self, int x, int y)
{
    x &= ~7;
    y &= ~7;
    self->offsetX = x;
    self->offsetY = y;
}
