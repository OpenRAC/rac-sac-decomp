/* Update__11ClankBouncef -- 352 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves Clank along the parabola of the bounce, plays the flight animation after the
 * start and holds him on the landing place; without one, sends him back by the
 * teleport state. The w component stored into each of the two positions given to
 * PLAYER_SetPosition is not read in this function.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct Moby Moby;

typedef struct State {
    int unk_00;
    struct StateMachine *machine;   /* 0x04 */
} State;

typedef struct MU_ParabolaConfig {
    float duration;                 /* 0x00 */
    VEC3 start;                     /* 0x04 */
    VEC3 end;                       /* 0x10 */
    VEC3 velocity;                  /* 0x1C */
    VEC3 gravity;                   /* 0x28 */
    char pad_34[0x18];
} MU_ParabolaConfig;

typedef struct BounceData {
    MU_ParabolaConfig path;         /* 0x00 */
    VEC3 land;                      /* 0x4C */
    float time;                     /* 0x58 */
    float rate;                     /* 0x5C */
    unsigned char landed;           /* 0x60 */
    unsigned char found;            /* 0x61 */
} BounceData;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
    char pad_264[0x10F];
    unsigned char unk_373;          /* 0x373 */
    char pad_374[0x48];
    unsigned int anim;              /* 0x3BC */
    char pad_3C0[0x6F4];
    char states[0x268];             /* 0xAB4 */
    State port;                     /* 0xD1C */
} PLAYER;

typedef struct StateMachine {
    char pad_00[0xC];
    BounceData *data;               /* 0x0C */
    PLAYER *player;                 /* 0x10 */
} StateMachine;

extern void SetActiveState__12StateMachineP5State(void *machine, State *state);
extern void SetTeleportPos__9ClankPortPC4VEC3(State *port, const VEC3 *position);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern VEC3 *MU_Parabola__FP17MU_ParabolaConfigf(MU_ParabolaConfig *config, float time);
extern void PLAYER_SetPosition__FPC4VEC3(const VEC4 *position);

static __inline__ void PlayAnim(PLAYER *player, unsigned int anim, float blend)
{
    player->anim = anim;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, anim, blend, 0, 1, 0.0f);
}

static __inline__ void CopyVec(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void Update__11ClankBouncef(State *self, float dt)
{
    PLAYER *player = self->machine->player;
    BounceData *data = self->machine->data;
    VEC4 position;

    player->unk_373 = 1;
    if (!data->found) {
        CopyVec((VEC3 *)&position, &data->land);
        SetActiveState__12StateMachineP5State(player->states, &player->port);
        SetTeleportPos__9ClankPortPC4VEC3(&player->port, (VEC3 *)&position);
        return;
    }
    data->time += data->rate;
    if (data->time >= data->path.duration)
        data->landed = 1;
    if (player->anim == 0x89 && MOBY_CheckMobyAnimDone__FPC4Mobyb(player->moby, 1))
        PlayAnim(player, 0x8A, 0.15f);
    if (!data->landed) {
        VEC4 next;

        CopyVec((VEC3 *)&next, MU_Parabola__FP17MU_ParabolaConfigf(&data->path, data->time));
        next.w = 0.0f;
        PLAYER_SetPosition__FPC4VEC3(&next);
    } else {
        CopyVec((VEC3 *)&position, &data->land);
        position.w = 1.0f;
        PLAYER_SetPosition__FPC4VEC3(&position);
    }
}
