/* WeaponPickup_PlayerPostAnimCallback__FP4Moby -- 460 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs after the player is animated: moves the pickup with the hand bone while
 * the player lifts it.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct Moby Moby;

typedef struct WeaponPickupState {
    char pad_00[0x78];
    float lastHeight;           /* 0x78 */
    float lastSide;             /* 0x7C */
    void (*callback)(Moby *);   /* 0x80 */
} WeaponPickupState;

struct Moby {
    VEC4 right;                 /* 0x00 */
    VEC4 up;                    /* 0x10 */
    VEC4 forward;               /* 0x20 */
    VEC4 pos;                   /* 0x30 */
    char pad_40[0x18];
    WeaponPickupState *state;   /* 0x58 */
};

typedef struct GadgetState {
    char pad_00[0x44];
    int character;              /* 0x44 */
} GadgetState;

typedef struct PLAYER {
    char pad_000[0x574];
    GadgetState *gadgets;       /* 0x574 */
} PLAYER;

extern struct ActivePickup {
    Moby *moby;
} D_L01_0026CB8C;
extern PLAYER *g_pActivePlayer;
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(const Moby *moby, VEC3 *out, unsigned int bone, int a3, int a4);

static __inline__ void AddScaled(VEC3 *out, const VEC3 *dir, float scale)
{
    out->x += dir->x * scale;
    out->y += dir->y * scale;
    out->z += dir->z * scale;
}

static __inline__ int GetPickupBone(int character)
{
    int bone = 0;

    if (character == 1) {
        bone = 0x29;
    } else if (character == 0) {
        bone = 0x38;
    }
    return bone;
}

void WeaponPickup_PlayerPostAnimCallback__FP4Moby(Moby *moby)
{
    WeaponPickupState *state = D_L01_0026CB8C.moby->state;
    unsigned int bone;
    float time;

    state->callback(moby);
    bone = GetPickupBone(g_pActivePlayer->gadgets->character);
    time = MOBY_GetMobyAnimTime__FPC4Moby(moby);
    if (time >= 16.0f / 30.0f && time <= 0.9f) {
        VEC3 pos;
        float side = 0.0f;
        float height = 0.0f;

        MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(moby, &pos, bone, 1, 0);
        if (state->lastHeight == 0.0f) {
            state->lastHeight = pos.y;
            state->lastSide = pos.x;
        } else {
            height = pos.y - state->lastHeight;
            state->lastHeight = pos.y;
            side = pos.x - state->lastSide;
            state->lastSide = pos.x;
        }
        AddScaled((VEC3 *)&D_L01_0026CB8C.moby->pos, (VEC3 *)&moby->up, height * 1.7f);
        AddScaled((VEC3 *)&D_L01_0026CB8C.moby->pos, (VEC3 *)&moby->forward, side);
    }
}
