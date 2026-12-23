/* func_L03_155830 -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts the timer down and switches the fade off when it runs out, then moves
 * the level down to its minimum while the fade is active and not held, and back
 * up to one otherwise.
 */

#define FADE_STEP 0.05f

typedef struct Fade {
    unsigned char active; /* 0x00 */
    unsigned char held;   /* 0x01 */
    char pad_02[2];
    float level;    /* 0x04 */
    float minLevel; /* 0x08 */
    float unk_0C;
    float timer; /* 0x10 */
} Fade;

void func_L03_155830(Fade *self, float dt)
{
    self->timer -= dt;
    if (self->timer <= 0.0f) {
        self->timer = 0.0f;
        self->active = 0;
    }

    if (self->active && !self->held) {
        self->level -= FADE_STEP;
        if (self->level < self->minLevel) {
            self->level = self->minLevel;
        }
    } else if (self->level < 1.0f) {
        self->level += FADE_STEP;
        if (self->level > 1.0f) {
            self->level = 1.0f;
        }
    }
}
