/* Blaster_CreateShot__FP4MobyPC4VEC4T1Ui -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Spawns a player's shot with the damage entry that belongs to the weapon level
 * and returns whether it was created.
 */

typedef struct Moby Moby;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

extern Moby *BlasterShot_Spawn__FP4MobyPC4VEC4T1f17WEAPSTAT_DamageIDUsUcf(Moby *owner,
    const VEC4 *pos, const VEC4 *dir, float speed, int damageId, unsigned short level,
    unsigned char fromPlayer, float range);

int Blaster_CreateShot__FP4MobyPC4VEC4T1Ui(Moby *self, const VEC4 *pos, const VEC4 *dir,
    unsigned int level)
{
    int damageId;

    if (level >= 3) {
        damageId = level + 9;
    } else {
        damageId = level + 1;
    }
    return BlasterShot_Spawn__FP4MobyPC4VEC4T1f17WEAPSTAT_DamageIDUsUcf(self, pos, dir, 0.1f,
        damageId, level, 1, 1.0f) != 0;
}
