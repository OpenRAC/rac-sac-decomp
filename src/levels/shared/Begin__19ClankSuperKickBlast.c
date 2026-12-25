/* Begin__19ClankSuperKickBlast -- 332 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the blast of the super kick: plays its animation, clears the data of the
 * state and damages everything around a point given relative to the player, then around
 * the player's position at the height of the floor when there is one. The result of the
 * gadget test is not used.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[3]; VEC3 pos; float w; } MATRIX4;
typedef struct Moby Moby;

typedef struct ClankRocketData {
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0C;
    int unk_10;
    int unk_14;
} ClankRocketData;

typedef struct PLAYER {
    MATRIX4 matrix;                 /* 0x000 */
    char pad_040[0x70];
    float jumpSpeed;                /* 0x0B0 */
    char pad_0B4[0x1AC];
    Moby *moby;                     /* 0x260 */
    char pad_264[0x158];
    unsigned int anim;              /* 0x3BC */
    char pad_3C0[0xE31];
    unsigned char unk_11F1;         /* 0x11F1 */
} PLAYER;

typedef struct StateMachine {
    char pad_00[0xC];
    ClankRocketData *data;          /* 0x0C */
    PLAYER *player;                 /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} State;

extern const VEC3 D_L01_002AB528;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern float sqrtf(float x);
extern int GADGET_PlayerHasGadget__FUi(unsigned int gadget);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern void DamageSphere__19ClankSuperKickBlastPC4VEC3f(State *self, const VEC3 *center, float radius);
extern int GU_IsOnFloor__FPC4VEC3fPfbii(const VEC3 *pos, float height, float *floor, int a, int b, int c);

static __inline__ void PlayAnim(PLAYER *player, unsigned int anim, float blend)
{
    player->anim = anim;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, anim, blend, 0, 1, 0.0f);
}

static __inline__ void ClearRocketData(ClankRocketData *data)
{
    data->unk_00 = 0;
    data->unk_04 = 0;
    data->unk_08 = 0;
    data->unk_0C = 0;
    data->unk_10 = 0;
    data->unk_14 = 0;
}

void Begin__19ClankSuperKickBlast(State *self)
{
    PLAYER *player = self->machine->player;
    const VEC3 *pos;
    float radius;
    VEC3 center;
    float floor;

    PlayAnim(player, 0x70, 0.15f);
    player->jumpSpeed = sqrtf(0.00248f);
    ClearRocketData(self->machine->data);
    GADGET_PlayerHasGadget__FUi(0x27);
    radius = 1.0f;
    pos = &player->matrix.pos;
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&center, &player->matrix, &D_L01_002AB528);
    DamageSphere__19ClankSuperKickBlastPC4VEC3f(self, &center, radius);
    floor = player->matrix.pos.y;
    if ((unsigned char)GU_IsOnFloor__FPC4VEC3fPfbii(pos, 0.0f, &floor, 1, 0x38, 0))
        center.y = floor;
    center.x = pos->x;
    center.z = pos->z;
    DamageSphere__19ClankSuperKickBlastPC4VEC3f(self, &center, radius);
    player->unk_11F1 = 0;
}
