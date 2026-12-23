/* HandleDamage__18ReaperBeast_Porkedf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ignores damage of type 9 while the reaper beast is in one particular form;
 * any other damage is handled like for every transformed arena enemy.
 */

typedef struct VEC4 VEC4;

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int id;            /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;            /* 0x04 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;             /* 0x40 */
    unsigned char form;         /* 0x44 */
} Moby;

typedef struct Enemy {
    char pad_00[0x10];
    Moby *moby;                 /* 0x10 */
} Enemy;

typedef struct PorkedState {
    char pad_00[4];
    Enemy *enemy;               /* 0x04 */
} PorkedState;

extern int HandleDamage__11ArenaPorkedf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(PorkedState *self, float damage, int type, int strength, const VEC4 *position, const VEC4 *direction, Moby *source);

int HandleDamage__18ReaperBeast_Porkedf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(PorkedState *self, float damage, int type, int strength, const VEC4 *position, const VEC4 *direction, Moby *source)
{
    Moby *moby = self->enemy->moby;

    if (moby->type->forms[moby->form].id == 0x93DC5219 && type == 9)
        return -1;
    return HandleDamage__11ArenaPorkedf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(self, damage, type, strength, position, direction, source);
}
