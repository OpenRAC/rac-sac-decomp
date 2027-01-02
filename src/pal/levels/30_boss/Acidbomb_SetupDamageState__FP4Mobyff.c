/* Acidbomb_SetupDamageState__FP4Mobyff -- 140 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Arms an acid bomb after it has been hit: explodes it, runs the damage handler,
 * stores the given position value and timers, and sets the state flag.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_136F10.c.
 */
struct AcidbombObj {
    char pad_00[0x0C];
    float timer_0C;          /* 0x0C */
    char pad_10[0x24];
    float timer_34;          /* 0x34 */
};

struct Moby {
    char pad_00[0x34];
    float pos_34;            /* 0x34 */
    char pad_38[0x0D];
    unsigned char active_45; /* 0x45 */
    char pad_46[0x12];
    unsigned char *obj_58;   /* 0x58 */
    char pad_5C[0x08];
    unsigned int flags_64;   /* 0x64 */
};

extern void Acidbomb_Explode__FP4Moby(struct Moby *moby);
extern void Acidbomb_HandleDamage__FP4Mobyf(struct Moby *moby, float amount);

void Acidbomb_SetupDamageState__FP4Mobyff(struct Moby *self, float x, float y)
{
    struct AcidbombObj *obj = (struct AcidbombObj *)self->obj_58;

    Acidbomb_Explode__FP4Moby(self);
    Acidbomb_HandleDamage__FP4Mobyf(self, y);
    self->pos_34 = x;
    obj->timer_34 = 2.0f * (1.0f / 25.0f);
    self->flags_64 |= 0x20;
    obj->timer_0C = 116.0f * (1.0f / 25.0f);
    self->active_45 = 1;
}
