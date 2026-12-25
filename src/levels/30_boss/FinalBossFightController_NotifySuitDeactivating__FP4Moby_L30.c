/* FinalBossFightController_NotifySuitDeactivating__FP4Moby -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Marks the current suit as deactivating and tells Klunk to change suits.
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


extern void FinalBossFightController_SetSuitStatus__FP4Moby9SuitState(Moby *self, int state);
extern void Klunk_NotifySuitChange__FP4Moby(Moby *klunk);

void FinalBossFightController_NotifySuitDeactivating__FP4Moby(Moby *self)
{
    BossParams *params = self->params;

    FinalBossFightController_SetSuitStatus__FP4Moby9SuitState(self, 1);
    Klunk_NotifySuitChange__FP4Moby(params->klunk);
}
