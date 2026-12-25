/* ArenaMolotovManager_IsWaveOver__FP4Moby -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the wave of the linked controller is over; only level 3 has
 * waves.
 */

struct Moby;

typedef struct ManagerParams {
    char pad_00[0x14];
    struct Moby *controller;         /* 0x14 */
} ManagerParams;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;              /* 0x45 */
    char pad_46[0xE];
    ManagerParams *params;           /* 0x54 */
} Moby;

extern int G_levelId;

int ArenaMolotovManager_IsWaveOver__FP4Moby(Moby *self)
{
    Moby *controller = self->params->controller;

    if (controller == 0 || G_levelId != 3)
        return 0;
    return controller->mode == 4;
}
