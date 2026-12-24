/* ElectricFloorSwitch_Push__FP4Moby -- 220 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the push of an electric floor switch: the active player plays the push animation,
 * placed at a fixed offset from the switch and turned against its up axis. The player is first
 * placed at the switch itself, as the retail code does.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct AnimState {
    char pad_00[0x10];
    float speed;                    /* 0x10 */
} AnimState;

typedef struct Moby {
    float matrix[2][4];             /* 0x00 */
    VEC3 up;                        /* 0x20 */
    char pad_2C[4];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[9];
    unsigned char mode;             /* 0x45 */
    char pad_46[2];
    AnimState *anim;                /* 0x48 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
    char pad_264[0x158];
    int animId;                     /* 0x3BC */
    char pad_3C0[0x6F4];
    int machine;                    /* 0xAB4 */
    char pad_AB8[0x200];
    int busyState;                  /* 0xCB8 */
} PLAYER;

typedef struct ActivePlayer {
    PLAYER *player;                 /* 0x00 */
} ActivePlayer;

extern ActivePlayer g_pActivePlayer;
extern const VEC4 D_L29_002C0158;

extern void SetActiveState__12StateMachineP5State(void *machine, void *state);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int loop, int force, float start);
extern void PLAYER_SetPosition__FPC4VEC3(const VEC3 *position);
extern void PLAYER_SetDirection__FPC4VEC3P6PLAYER(const VEC3 *direction, PLAYER *player);
extern void VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(VEC4 *out, const void *m, const VEC4 *v);

static __inline__ void Negate(VEC3 *out, const VEC3 *v)
{
    out->x = -v->x;
    out->y = -v->y;
    out->z = -v->z;
}

void ElectricFloorSwitch_Push__FP4Moby(Moby *self)
{
    PLAYER *player;
    VEC4 pos;
    VEC3 dir;

    self->mode = 1;
    player = g_pActivePlayer.player;
    SetActiveState__12StateMachineP5State(&player->machine, &player->busyState);
    player->animId = 0x6D;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 0x6D, 0.2f, 0, 1, 0.0f);
    player->moby->anim->speed = 1.0f;
    PLAYER_SetPosition__FPC4VEC3(&self->pos);
    VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(&pos, self, &D_L29_002C0158);
    PLAYER_SetPosition__FPC4VEC3((const VEC3 *)&pos);
    Negate(&dir, &self->up);
    PLAYER_SetDirection__FPC4VEC3P6PLAYER(&dir, player);
}
