/* PLAYER_GetGround__FPfP4VEC3P15CollSurfaceInfoP4Moby -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the ground under a player: its height, its normal and its surface, each one only
 * when asked for. Returns whether the player has ground under it.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct CollSurfaceInfo {
    int words[6];                   /* 0x00 */
} CollSurfaceInfo;

typedef struct GroundProbe {
    char pad_00[0x55];
    unsigned char valid;            /* 0x55 */
    char pad_56[0xE];
    float height;                   /* 0x64 */
    VEC3 normal;                    /* 0x68 */
    CollSurfaceInfo surface;        /* 0x74 */
} GroundProbe;

typedef struct PLAYER {
    char pad_000[0x1D4];
    GroundProbe ground;             /* 0x1D4 */
} PLAYER;

typedef struct PlayerState {
    PLAYER *player;                 /* 0x00 */
} PlayerState;

typedef struct Moby {
    char pad_00[0x58];
    PlayerState *state;             /* 0x58 */
} Moby;

static __inline__ PLAYER *GetPlayer(const Moby *moby)
{
    return moby->state->player;
}

static __inline__ const CollSurfaceInfo *GetSurface(const PLAYER *player)
{
    return &player->ground.surface;
}

int PLAYER_GetGround__FPfP4VEC3P15CollSurfaceInfoP4Moby(float *height, VEC3 *normal,
                                                        CollSurfaceInfo *surface, const Moby *moby)
{
    PLAYER *player = GetPlayer(moby);
    GroundProbe *ground;

    if (player == 0)
        return 0;
    ground = &player->ground;
    if (!ground->valid)
        return 0;
    if (height != 0)
        *height = ground->height;
    if (normal != 0)
        *normal = player->ground.normal;
    if (surface != 0)
        *surface = *GetSurface(player);
    return 1;
}
