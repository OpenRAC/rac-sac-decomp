/* ThrowTieWeapon_Init__FP4Moby -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the throwing tie weapon for the active player, with no tie in the hand yet, and
 * places it in the first person view.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct PLAYER PLAYER;

typedef struct ThrowTieWeaponState {
    PLAYER *owner;                  /* 0x00 */
    struct Moby *tie;               /* 0x04 */
} ThrowTieWeaponState;

typedef struct Moby {
    char pad_00[0x46];
    unsigned char phase;            /* 0x46 */
    char pad_47[0x11];
    ThrowTieWeaponState *state;     /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
    unsigned short groupMask;       /* 0x74 */
} Moby;

extern PLAYER *g_pActivePlayer;
extern const VEC3 D_L01_002AE528;
extern const VEC3 D_L01_002AE538;

extern void FIRSTPERSON_SetGun__FP6PLAYERPC4VEC3T1fffb(PLAYER *player, const VEC3 *offset,
                                                       const VEC3 *rotation, float f0, float f1,
                                                       float f2, int flag);
extern void WEAPON_GetGroupMask__FRUsUii(unsigned short *mask, unsigned int group, int id);

int ThrowTieWeapon_Init__FP4Moby(Moby *self)
{
    ThrowTieWeaponState *state = self->state;
    PLAYER *player = g_pActivePlayer;

    state->owner = player;
    state->tie = 0;
    self->phase = 0;
    self->timer = 0.0f;
    FIRSTPERSON_SetGun__FP6PLAYERPC4VEC3T1fffb(player, &D_L01_002AE528, &D_L01_002AE538, 0.01f, 0.01f,
                                               5.0f, 0);
    WEAPON_GetGroupMask__FRUsUii(&self->groupMask, 11, -1);
    return 1;
}
