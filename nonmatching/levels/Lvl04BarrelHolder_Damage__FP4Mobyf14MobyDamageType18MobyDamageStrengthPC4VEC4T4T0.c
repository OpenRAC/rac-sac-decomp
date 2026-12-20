/* Lvl04BarrelHolder_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 60 bytes. LEVEL10.REL 0x0F39B8 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0xE; 5 of 15 words differ.
 * Register allocation and base register differ. Retail keeps the 32-bit
 * kind constant in $v1, loads the linked object pointer through $t1, loads
 * the object's id into $a0, and compares that id against the constant in
 * $v1. The attempt keeps the constant in $v0 and loads through the moby
 * argument, so every register in that stretch shifts. Since the function
 * never writes $t1, retail must read the pointer from an incoming argument
 * register.
 *
 * Damage handler for a barrel holder. If the object linked from the moby
 * carries the barrel holder's kind id, it calls the explosion routine on
 * the moby. It always returns 0.
 *
 * Reopen with the full parameter list the mangled name implies: seven
 * parameters, the last two of which repeat earlier types. Under the usual
 * argument-register order, $t1 is the sixth integer argument, so try
 * reading the linked object through the sixth parameter for the id test
 * while still passing the first moby to the explosion routine.
 */
struct Moby;

typedef struct BarrelHolderObj {
    char pad[0x30];
    unsigned int id;                    /* 0x30 */
} BarrelHolderObj;

typedef struct BarrelHolderMoby {
    char pad[0x40];
    BarrelHolderObj *obj;               /* 0x40 */
} BarrelHolderMoby;

extern void Lvl04BarrelHolder_Asplode__FP4Moby(struct Moby *moby);

int Lvl04BarrelHolder_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(
    struct Moby *self, float damage, int damageType, int damageStrength, const void *pos)
{
    BarrelHolderObj *obj = ((BarrelHolderMoby *)self)->obj;

    if (obj->id == 0xA36B73B4) {
        Lvl04BarrelHolder_Asplode__FP4Moby(self);
    }
    return 0;
}
