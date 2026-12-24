/* func_L01_17BBA0 -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Records the current position as the previous one, puts the player back to its
 * defaults and sets the lighting of its model.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y, z, w; } VEC4;

typedef struct {
    char pad_00[0x64];
    int flags; /* 0x64 */
} Moby;

typedef struct {
    char pad_000[0x30];
    VEC4 pos;               /* 0x030 */
    char pad_040[0x130];
    VEC4 previousPos;       /* 0x170 */
    char pad_180[0xE0];
    Moby *moby;             /* 0x260 */
    int flags;              /* 0x264 */
} PLAYER;

extern void PLAYER_SetDefaults__FP6PLAYER(PLAYER *player);
extern void LWMODEL_SetLighting__FPC4VEC314LIGHTING_MODEL(const VEC4 *pos, int model);

static __inline__ void CopyVec4(VEC4 *out, const VEC4 *in) {
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

void func_L01_17BBA0(PLAYER *player) {
    CopyVec4(&player->previousPos, &player->pos);
    PLAYER_SetDefaults__FP6PLAYER(player);
    if (player->moby != 0) {
        LWMODEL_SetLighting__FPC4VEC314LIGHTING_MODEL(&player->pos, (player->moby->flags >> 22) & 1);
    }
    if (player->flags & 0x800000) {
        player->flags &= ~1;
    }
}
