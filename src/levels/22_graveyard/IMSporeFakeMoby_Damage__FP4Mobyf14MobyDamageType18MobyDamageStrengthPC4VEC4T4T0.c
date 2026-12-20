/* IMSporeFakeMoby_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Subtracts the damage from the spore record's timer and explodes the spore
 * through the record's owner pointer once the timer is spent.
 *
 * Adapted from rac5-sm-decomp src/levels/19_multiplayer_04/LEVEL_19_148138.c.
 */

typedef struct {
    float timer_00;
    char pad_04[0x20 - 0x04];
    char *owner_20;
} Rec;

typedef struct {
    char pad_00[0x58];
    Rec *rec_58;
} Obj;

extern void ImmatureSpore_Explode__FP4Moby(char *moby);

int IMSporeFakeMoby_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(char *moby, float dmg, int type, int strength, const void *pos, const void *a5, char *a6)
{
    Obj *o = (Obj *)moby;
    Rec *r = o->rec_58;
    float t = r->timer_00 - dmg;

    r->timer_00 = t;
    if (t <= 0.0f) {
        ImmatureSpore_Explode__FP4Moby(r->owner_20);
    }
    return 0;
}
