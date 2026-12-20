/* End__9OperaSpew -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * When the spew's timer has run out, reloads it from the owner's period
 * scaled by the global enemy attack delay coefficient.
 */

struct OperaSpew;

struct OperaSpewOwner {
    unsigned char pad_00[0x14];                           /* 0x00 */
    float period;                                         /* 0x14 */
};

struct OperaSpew {
    unsigned char pad_00[0x0C];                           /* 0x00 */
    struct OperaSpewOwner *owner;                         /* 0x0C */
    unsigned char pad_10[0x04];                           /* 0x10 */
    float timer;                                          /* 0x14 */
};

extern float MobyUtil_GetEnemyAttackDelayCoefficient__Fv(void);

void End__9OperaSpew(struct OperaSpew *self)
{
    struct OperaSpewOwner *owner = self->owner;

    if (self->timer <= 0.0f) {
        float coefficient = MobyUtil_GetEnemyAttackDelayCoefficient__Fv();

        self->timer = owner->period * coefficient;
    }
}
