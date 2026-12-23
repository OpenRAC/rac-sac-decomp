/* HEALTHUP_SparkSprite_Update__FP8Particle -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps a health-up spark at its offset from the active player in the ground
 * plane, then runs the common spark update.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct SparkData {
    char pad_00[0x34];
    float offsetX;                          /* 0x34 */
    float offsetZ;                          /* 0x38 */
} SparkData;

typedef struct Particle {
    char pad_00[0xC];
    VEC3 pos;                               /* 0x0C */
    char pad_18[0xC];
    SparkData data;                         /* 0x24 */
} Particle;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern void SparkSprite_Update__FP8Particle(Particle *particle);

void HEALTHUP_SparkSprite_Update__FP8Particle(Particle *particle)
{
    SparkData *data = &particle->data;
    PLAYER *player = g_pActivePlayer;

    particle->pos.x = player->pos.x + data->offsetX;
    particle->pos.z = player->pos.z + data->offsetZ;
    SparkSprite_Update__FP8Particle(particle);
}
