/* HandleDamage__18ExpatGondola_Deathf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes this the active state and launches the enemy when the damage exceeds
 * its health; returns -1 when it does not, 0 when it is dying already.
 */

typedef struct Moby Moby;
typedef struct VEC4 VEC4;

typedef struct ExpatGondola_Death {
    int unk_00;
    struct StateMachine *machine;   /* 0x04 */
    int unk_08;
    unsigned char exploding;        /* 0x0C */
} ExpatGondola_Death;

typedef struct StateMachine {
    int unk_00;
    ExpatGondola_Death *current;    /* 0x04 */
    char pad_08[8];
    Moby *moby;                     /* 0x10 */
    char pad_14[0x1C];
} StateMachine;

typedef struct ExpatGondolaContent {
    float health;                   /* 0x000 */
    char pad_04[0x24];
    StateMachine machine;           /* 0x028 */
    char pad_58[0x204];
    ExpatGondola_Death death;       /* 0x25C */
} ExpatGondolaContent;

struct Moby {
    char pad_00[0x58];
    ExpatGondolaContent *content;   /* 0x58 */
};

extern void SetActiveState__12StateMachineP5State(StateMachine *machine, void *state);
extern void StartLaunch__18ExpatGondola_DeathPC4VEC4T1P4Moby14MobyDamageType18MobyDamageStrength(
    ExpatGondola_Death *self, const VEC4 *pos, const VEC4 *dir, Moby *attacker, int type,
    int strength);

int HandleDamage__18ExpatGondola_Deathf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
    ExpatGondola_Death *self, float damage, int type, int strength, const VEC4 *pos,
    const VEC4 *dir, Moby *attacker)
{
    ExpatGondolaContent *content = self->machine->moby->content;
    StateMachine *machine = &content->machine;

    if (machine->current == self)
        return 0;
    if (damage > content->health) {
        SetActiveState__12StateMachineP5State(machine, &content->death);
        StartLaunch__18ExpatGondola_DeathPC4VEC4T1P4Moby14MobyDamageType18MobyDamageStrength(
            &content->death, pos, dir, attacker, type, strength);
        content->death.exploding = 0;
        return 3;
    } else {
        return -1;
    }
}
