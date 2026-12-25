/* func_L03_155800 -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the slow motion of an arena enemy: both flags and the time are cleared
 * and the rate and the two other factors return to one.
 */

typedef struct SlowMotion {
    unsigned char active;   /* 0x00 */
    unsigned char unk_01;   /* 0x01 */
    float unk_04;           /* 0x04 */
    float rate;             /* 0x08 */
    float unk_0C;           /* 0x0C */
    float time;             /* 0x10 */
} SlowMotion;

void func_L03_155800(SlowMotion *self)
{
    self->unk_01 = 0;
    self->unk_04 = 1.0f;
    self->time = 0.0f;
    self->unk_0C = 1.0f;
    self->active = 0;
    self->rate = 1.0f;
}
