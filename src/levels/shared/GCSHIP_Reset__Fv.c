/* GCSHIP_Reset__Fv -- 600 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts the player into the ship and returns the ship, its camera, weapons,
 * jets and sounds to their starting state.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct GCSHIP_State { int words[18]; } GCSHIP_State;

typedef struct Moby {
    char pad_00[0x58];
    GCSHIP_State *state;                    /* 0x58 */
    char pad_5C[0x08];
    int flags;                              /* 0x64 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                             /* 0x260 */
    char pad_264[0x08];
    int vehicle;                            /* 0x26C */
    char pad_270[0xD4];
    int state;                              /* 0x344 */
    int unk_348;                            /* 0x348 */
    char pad_34C[0x14];
    int unk_360;                            /* 0x360 */
    char pad_364[0x50];
    int unk_3B4;                            /* 0x3B4 */
    char pad_3B8[0x1BC];
    GCSHIP_State *vehicleState;             /* 0x574 */
} PLAYER;

typedef struct GCSHIP {
    Moby *moby;                             /* 0x000 */
    PLAYER *player;                         /* 0x004 */
    char pad_008[0x24];
    float health;                           /* 0x02C */
    unsigned char unk_30;                   /* 0x030 */
    char pad_031[0xCB];
    VEC3 unk_FC;                            /* 0x0FC */
    VEC3 unk_108;                           /* 0x108 */
    VEC3 unk_114;                           /* 0x114 */
    char pad_120[0x18];
    float unk_138;                          /* 0x138 */
    float unk_13C;                          /* 0x13C */
    char pad_140[0x1C];
    float unk_15C;                          /* 0x15C */
    char pad_160[0x228];
    float unk_388;                          /* 0x388 */
} GCSHIP;

extern GCSHIP g_gcship;
extern PLAYER *g_pActivePlayer;
extern GCSHIP_State D_L24_0025C9C8;
extern VEC3 D_L24_0025C890;
extern VEC3 D_L24_0025C8A0;

extern void PLAYER_ShowPlayerWeapon__Fb(int show);
extern void GCSHIP_AnimReset__Fv(void);
extern void GCSHIP_AnimSetActive__F10GCS_AnimIDf(int anim, float blend);
extern void GCSHIP_StateReset__Fv(void);
extern void GCSHIP_SetLocalCenter__FPC4VEC3(const VEC3 *center);
extern void GCS_CAM_SetTarget__FPC4VEC3(const VEC3 *target);
extern void GCSHIP_WeaponReset__Fv(void);
extern void GCSHIP_JetReset__Fv(void);
extern void GCSHIP_SoundReset__Fv(void);

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Clear(VEC3 *out)
{
    out->x = out->y = out->z = 0.0f;
}

static __inline__ void Midpoint(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    Set(out, (a->x + b->x) * 0.5f, (a->y + b->y) * 0.5f, (a->z + b->z) * 0.5f);
}

void GCSHIP_Reset__Fv(void)
{
    GCSHIP_State *state = g_gcship.moby->state;
    PLAYER *player = g_pActivePlayer;
    VEC3 center;

    g_gcship.player = player;
    *state = D_L24_0025C9C8;

    if (player->moby != 0) {
        PLAYER_ShowPlayerWeapon__Fb(0);
        player->moby->flags &= ~0x20;
    }
    player->vehicleState = state;
    player->unk_360 = 0;
    player->unk_3B4 = 0;
    player->state = 0;
    player->unk_348 = 0;
    player->vehicle = 1;

    GCSHIP_AnimReset__Fv();
    GCSHIP_AnimSetActive__F10GCS_AnimIDf(2, 0.0f);
    GCSHIP_StateReset__Fv();

    Midpoint(&center, &D_L24_0025C890, &D_L24_0025C8A0);
    GCSHIP_SetLocalCenter__FPC4VEC3(&center);
    GCS_CAM_SetTarget__FPC4VEC3(&center);

    Set(&g_gcship.unk_FC, 0.0f, 0.0f, 0.0f);
    Clear(&g_gcship.unk_108);
    Clear(&g_gcship.unk_114);
    g_gcship.health = 100.0f;
    g_gcship.unk_138 = 1.0f;
    g_gcship.unk_13C = 0.0f;
    g_gcship.unk_15C = 0.0f;
    g_gcship.unk_30 = 0;

    GCSHIP_WeaponReset__Fv();
    GCSHIP_JetReset__Fv();
    GCSHIP_SoundReset__Fv();
    g_gcship.unk_388 = 0.0f;
}
