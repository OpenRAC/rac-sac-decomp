/* CanActivate__13Tyranoid_Jeer -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reports whether the time since the last jeer has passed the chosen delay.
 */

struct Tyranoid_Jeer {
    char pad_00[0x14];
    float elapsed;                  /* 0x14 */
    float delay;                    /* 0x18 */
};

int CanActivate__13Tyranoid_Jeer(struct Tyranoid_Jeer *self)
{
    return self->elapsed > self->delay;
}
