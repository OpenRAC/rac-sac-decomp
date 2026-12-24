/* CrateTeleporter_Spawn__FPC7MATRIX413CTP_SpawnTypePFP4MobyP4Moby_vP4Moby -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a crate teleporter and starts it at once; a teleporter that started
 * is marked as spawned. Returns the new moby.
 */

struct MATRIX4;

typedef struct CrateTeleporterState {
    char pad_00[0x10];
    unsigned char spawned;      /* 0x10 */
} CrateTeleporterState;

typedef struct Moby {
    char pad_00[0x58];
    CrateTeleporterState *state;        /* 0x58 */
} Moby;

typedef void (*CTP_Callback)(Moby *teleporter, Moby *other);

extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const struct MATRIX4 *m, int n);
extern int CrateTeleporter_Go__FP4Moby13CTP_SpawnTypePFP4MobyP4Moby_vT0(Moby *self, int spawnType,
    CTP_Callback callback, Moby *other);

Moby *CrateTeleporter_Spawn__FPC7MATRIX413CTP_SpawnTypePFP4MobyP4Moby_vP4Moby(
    const struct MATRIX4 *matrix, int spawnType, CTP_Callback callback, Moby *other)
{
    Moby *teleporter = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xAA456197, 0xAA456197, matrix, 0);

    if (teleporter != 0) {
        if (CrateTeleporter_Go__FP4Moby13CTP_SpawnTypePFP4MobyP4Moby_vT0(teleporter, spawnType, callback, other)) {
            teleporter->state->spawned = 1;
        }
    }
    return teleporter;
}
