/* Drone_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 180 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Lets the drone's state machine handle a hit and starts the knockback when
 * the result asks for it.
 */

struct Vec4;
struct Moby;
struct EnemyStateMachine;
struct Navigate;
struct LaunchAnims;

typedef struct DroneContent {
    char pad_00[0xFC];
    char machine[0xC4];             /* 0x0FC */
    char getHit[0x18];              /* 0x1C0 */
} DroneContent;

typedef struct Moby {
    char pad_00[0x54];
    struct Navigate *params;        /* 0x54 */
    DroneContent *state;            /* 0x58 */
} Moby;

extern const char D_L16_002B8BF8[];

extern int HandleDamage__17EnemyStateMachinef14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
    struct EnemyStateMachine *machine, float damage, int type, int strength,
    const struct Vec4 *direction, const struct Vec4 *impact, struct Moby *source);
extern void StartKnockback__11BasicGetHitP8NavigatefffPC4VEC4T5P4MobyPC11LaunchAnims(void *self,
    struct Navigate *navigate, float speed, float height, float time,
    const struct Vec4 *direction, const struct Vec4 *impact, struct Moby *source,
    const struct LaunchAnims *anims);

int Drone_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(Moby *self, float damage,
    int type, int strength, const struct Vec4 *direction, const struct Vec4 *impact,
    Moby *source)
{
    DroneContent *content = self->state;
    struct Navigate *navigate = self->params;
    int result;

    result = HandleDamage__17EnemyStateMachinef14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
        (struct EnemyStateMachine *)content->machine, damage, type, strength, direction, impact,
        source);
    if (result == 3) {
        StartKnockback__11BasicGetHitP8NavigatefffPC4VEC4T5P4MobyPC11LaunchAnims(content->getHit,
            navigate, 10.0f, 30.0f * (1.0f / 50.0f), 6.0f * (1.0f / 50.0f), direction, impact, source,
            (const struct LaunchAnims *)D_L16_002B8BF8);
    }
    return result;
}
