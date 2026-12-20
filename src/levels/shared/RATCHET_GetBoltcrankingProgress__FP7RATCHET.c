/* RATCHET_GetBoltcrankingProgress__FP7RATCHET -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the bolt-cranking progress value while a bolt crank is held, else 0.
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_03BD58.c.
 */
typedef struct {
    char pad[0xB80];
    float progress;     /* 0xB80 */
} RATCHET;

extern void *RATCHET_GetBoltcrankingMoby__FP7RATCHET(RATCHET *self);

float RATCHET_GetBoltcrankingProgress__FP7RATCHET(RATCHET *self)
{
    return RATCHET_GetBoltcrankingMoby__FP7RATCHET(self) ? self->progress : 0.0f;
}
