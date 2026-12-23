/* BOLTACTOR_DetectMagnet__FPUcPC4VEC3 -- 340 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a bolt is close enough to the player, to the secondary magnet
 * position or to a registered magnet; the magnet number is 0 for the player.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
} PLAYER;

typedef struct BoltMagnet {
    VEC3 pos;                   /* 0x00 */
    char pad_0C[0x18 - 0xC];
    float radius;               /* 0x18 */
    char pad_1C[0x28 - 0x1C];
} BoltMagnet;

typedef struct BoltGlobals {
    char pad_0000[0x288];
    unsigned char magnetCount;  /* 0x0288 */
    char pad_0289[0x298 - 0x289];
    float magnetRadius2;        /* 0x0298 */
} BoltGlobals;

extern BoltGlobals g_boltActor;
extern BoltMagnet D_L01_003B1738[];
extern PLAYER *g_pActivePlayer;
extern VEC3 g_player_secondaryBoltMagnetPos;

static __inline__ float DistanceSquared(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}

int BOLTACTOR_DetectMagnet__FPUcPC4VEC3(unsigned char *magnet, const VEC3 *pos)
{
    float radius2 = g_boltActor.magnetRadius2;
    unsigned char i;

    *magnet = 0;
    if (DistanceSquared(&g_pActivePlayer->pos, pos) < radius2)
        return 1;
    if (DistanceSquared(&g_player_secondaryBoltMagnetPos, pos) < radius2)
        return 1;
    for (i = 0; i < g_boltActor.magnetCount; i++) {
        float radius = D_L01_003B1738[i].radius;

        if (DistanceSquared(&D_L01_003B1738[i].pos, pos) < radius * radius) {
            *magnet = i + 1;
            return 1;
        }
    }
    return 0;
}
