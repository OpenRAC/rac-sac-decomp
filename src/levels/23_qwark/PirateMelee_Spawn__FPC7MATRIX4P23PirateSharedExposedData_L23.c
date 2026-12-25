/* PirateMelee_Spawn__FPC7MATRIX4P23PirateSharedExposedData -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a melee pirate at a matrix, from a copy of the shared pirate
 * configuration and three more values of the exposed data.
 */

struct MATRIX4;
struct Moby;
struct MobyType;

typedef struct PirateConfig {
    int words[13];
} PirateConfig;

typedef struct PirateSharedExposedData {
    const PirateConfig *config;         /* 0x00 */
    int field_04;
    int field_08;
    int field_0C;
} PirateSharedExposedData;

typedef struct PirateSpawnData {
    PirateConfig config;                /* 0x00 */
    int field_34;
    int field_38;
    int field_3C;
} PirateSpawnData;

extern struct MobyType *D_L23_0020C80C;

extern struct Moby *MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(const struct MobyType *type,
    unsigned int uid, const struct MATRIX4 *mtx, unsigned int flags, void *data);

struct Moby *PirateMelee_Spawn__FPC7MATRIX4P23PirateSharedExposedData(
    const struct MATRIX4 *mtx, PirateSharedExposedData *exposed)
{
    PirateSpawnData data;

    data.config = *exposed->config;
    data.field_34 = exposed->field_04;
    data.field_38 = exposed->field_08;
    data.field_3C = exposed->field_0C;
    return MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(D_L23_0020C80C, 0xBE9BF356, mtx, 2, &data);
}
