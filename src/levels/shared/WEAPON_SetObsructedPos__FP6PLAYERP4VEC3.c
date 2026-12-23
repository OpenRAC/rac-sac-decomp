/* WEAPON_SetObsructedPos__FP6PLAYERP4VEC3 -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the point just past the obstruction in front of the player's weapon.
 * Returns whether the weapon is obstructed.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct PLAYER {
    char pad_000[0x38C];
    unsigned char obstructed;       /* 0x38C */
    char pad_38D[3];
    VEC3 obstructionPos;            /* 0x390 */
    VEC3 obstructionDir;            /* 0x39C */
} PLAYER;

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *dir, float scale)
{
    out->x += dir->x * scale;
    out->y += dir->y * scale;
    out->z += dir->z * scale;
}

int WEAPON_SetObsructedPos__FP6PLAYERP4VEC3(PLAYER *player, VEC3 *pos)
{
    if (!player->obstructed) {
        return 0;
    }
    CopyVec3(pos, &player->obstructionPos);
    AddScaled(pos, &player->obstructionDir, 0.02f);
    return 1;
}
