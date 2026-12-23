/* MayBeKitten_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 228 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reacts to the first hit on a kitten: draws at random, among the ones left,
 * whether it is the real one, then plays its hit animation.
 */

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;   /* 0x45 */
    char pad_46[0x12];
    void *state;          /* 0x58 */
} Moby;

typedef struct KittenState {
    char pad_00[0x18];
    unsigned char isKitten;   /* 0x18 */
} KittenState;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

extern unsigned char D_L31_00389D90;
extern int D_L31_00389D8C;

extern int rand(void);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float t);

static __inline__ int RandomInt(int n)
{
    return (float)rand() * (1.0f / 2147483648.0f) * (float)n;
}

int MayBeKitten_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(Moby *moby, float damage, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *source)
{
    KittenState *state = moby->state;

    if (moby->mode == 0) {
        state->isKitten = !D_L31_00389D90 && RandomInt(D_L31_00389D8C) < 1;
        if (state->isKitten) {
            D_L31_00389D90 = 1;
        }
        MOBY_SnapMobyAnim__FP4MobyUif(moby, 1, 0.0f);
        moby->mode = 1;
        D_L31_00389D8C--;
        return 2;
    }
    return 0;
}
