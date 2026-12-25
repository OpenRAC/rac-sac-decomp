/* FinalBossFightController_GetSuitTorsoDirection__FP4MobyT0P4VEC2 -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Asks the given suit for the direction of its torso.
 */

typedef struct BossParams {
    char pad_00[0x4];
    struct Moby *klunk; /* 0x04 */
    struct Moby *kingpin; /* 0x08 */
    struct Moby *roboRatchet; /* 0x0C */
    struct Moby *nefarious; /* 0x10 */
    struct Moby *arena; /* 0x14 */
} BossParams;

typedef struct Moby {
    char pad_00[0x54];
    BossParams *params; /* 0x54 */
} Moby;


typedef struct VEC2 {
    float x;
    float y;
} VEC2;

extern void KlunkKingpin_GetTorsoDir__FP4MobyP4VEC2(Moby *suit, VEC2 *direction);
extern void RoboRatchet_GetTorsoDir__FP4MobyP4VEC2(Moby *suit, VEC2 *direction);
extern void Nefarious_GetTorsoDir__FP4MobyP4VEC2(Moby *suit, VEC2 *direction);

void FinalBossFightController_GetSuitTorsoDirection__FP4MobyT0P4VEC2(Moby *self, Moby *suit, VEC2 *direction)
{
    BossParams *params = self->params;

    if (suit == params->kingpin) {
        KlunkKingpin_GetTorsoDir__FP4MobyP4VEC2(suit, direction);
    } else if (suit == params->roboRatchet) {
        RoboRatchet_GetTorsoDir__FP4MobyP4VEC2(suit, direction);
    } else if (suit == params->nefarious) {
        Nefarious_GetTorsoDir__FP4MobyP4VEC2(suit, direction);
    }
}
