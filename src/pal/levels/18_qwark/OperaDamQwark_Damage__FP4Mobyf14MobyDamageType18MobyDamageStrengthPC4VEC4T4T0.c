/* OperaDamQwark_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 268 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Reacts to a hit by the player or by one of his weapons on the fake damsel
 * Qwark: plays the sound, flashes the boss bar and starts the wobble.
 */

typedef struct VEC4 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
    float w;                                /* 0x0C */
} VEC4;

typedef struct MobyType {
    char pad_00[0x4B];
    unsigned char category;                 /* 0x4B */
} MobyType;

typedef struct SpringCoef {
    float coef[4];                          /* 0x00 */
} SpringCoef;

typedef struct DamQwarkState {
    char pad_00[0x20];
    float wobble;                           /* 0x20 */
    SpringCoef spring;                      /* 0x24 */
} DamQwarkState;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                               /* 0x30 */
    MobyType *type;                         /* 0x40 */
    char pad_44[1];
    unsigned char mode;                     /* 0x45 */
    char pad_46[0x12];
    DamQwarkState *state;                   /* 0x58 */
    char pad_5C[0x14];
    int target;                             /* 0x70 */
} Moby;

extern void OperaHelp_NotifyFakeDamQwarkWasHit__Fv(void);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const void *pos, float volume, float pitch, int flag, float f2, float f3, float f4);
extern void HUDBOSSBAR_Flash__FUif(unsigned int color, float time);
extern void OperaTicketManager_NotifyFakeQwarkHit__Fv(void);
extern void MU_UnderdampedSpringSetup__FP11SpringCoefffff(SpringCoef *spring, float stiffness, float damping, float step);

int OperaDamQwark_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(Moby *self, float damage, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *attacker)
{
    DamQwarkState *state = self->state;

    if (attacker != 0) {
        unsigned char category = attacker->type->category;

        if ((category == 1 || category == 9) && self->mode != 2) {
            OperaHelp_NotifyFakeDamQwarkWasHit__Fv();
            SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0x94514849, &self->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
            HUDBOSSBAR_Flash__FUif(0xFF0000FF, 0.75f);
            if (self->mode != 1) {
                OperaTicketManager_NotifyFakeQwarkHit__Fv();
                self->mode = 1;
                self->target = 0;
                MU_UnderdampedSpringSetup__FP11SpringCoefffff(&state->spring, 15.0f, 3.5f, 1.0f / 25.0f);
                state->wobble = 0.5f;
                return 2;
            }
        }
    }
    return 0;
}
