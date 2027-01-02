/* ThrowTie_Update__FP4Mobyf -- 1452 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the tie the player throws: spins it and picks its target while it is
 * held, moves it in flight until it hits something or gets out of range, and
 * brings it back into the player's hand.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;   /* 0x00 */
    VEC4 forward; /* 0x10 */
    VEC3 up;      /* 0x20 */
    float upW;
    VEC3 pos; /* 0x30 */
    float posW;
} MATRIX4;

typedef struct SoundHandle {
    unsigned char c[8];
} SoundHandle;

typedef struct MobyType {
    char pad_00[0x4B];
    unsigned char category; /* 0x4B */
} MobyType;

typedef struct ThrowTieContent ThrowTieContent;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    MobyType *type; /* 0x40 */
    char pad_44;
    unsigned char mode;  /* 0x45 */
    unsigned char phase; /* 0x46 */
    char pad_47[0x11];
    ThrowTieContent *state; /* 0x58 */
    char pad_5C[0x14];
    float timer; /* 0x70 */
} Moby;

typedef struct PLAYER {
    MATRIX4 matrix; /* 0x000 */
    char pad_040[0x220];
    Moby *moby; /* 0x260 */
} PLAYER;

typedef struct RIBBON_LinearPoint {
    VEC3 pos; /* 0x00 */
    char pad_0C[0x14];
} RIBBON_LinearPoint;

typedef struct RIBBON_LinearGroup {
    char pad_00[0x1C];
} RIBBON_LinearGroup;

struct ThrowTieContent {
    PLAYER *player;            /* 0x000 */
    RIBBON_LinearGroup ribbon; /* 0x004 */
    RIBBON_LinearGroup trail;  /* 0x020 */
    char pad_03C[0xD4];
    VEC3 catchPos; /* 0x110 */
    char pad_11C[0x3C];
    Moby *target; /* 0x158 */
    char pad_15C[0x68];
    float time; /* 0x1C4 */
    char pad_1C8[4];
    int sound; /* 0x1CC */
    char pad_1D0[4];
    float spin; /* 0x1D4 */
    char pad_1D8[7];
    unsigned char returning; /* 0x1DF */
    unsigned char level;     /* 0x1E0 */
};

typedef struct GadgetData {
    char pad_00[0x5C];
    unsigned int level; /* 0x5C */
} GadgetData;

typedef struct PlayerPointer {
    PLAYER *player;
} PlayerPointer;

typedef struct PLAYER_AutoAimConfig PLAYER_AutoAimConfig;

extern PlayerPointer g_pActivePlayer;
extern VEC3 g_zeroVec3;
extern SoundHandle D_L01_003B0E00[];
extern unsigned char D_L01_0026CB24;
extern unsigned char D_L01_0026CB25;
extern float D_L01_0026CB30;
extern const VEC3 D_L01_002AE358;
extern const PLAYER_AutoAimConfig D_L01_002AE3B0;

extern float floorf(float x);
extern const MATRIX4 *PLAYER_GetAimMatrix__FP6PLAYER(PLAYER *player);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SoundHandle *h, float vol, float pitch, int b, float dist, int c, int d);
extern unsigned int ThrowTieTether_GetAllOnScreen__FPP4MobyUiPC4VEC3fb(Moby **out, unsigned int max, const VEC3 *pos, float radius, int tethersOnly);
extern int FIRSTPERSON_IsActive__FP6PLAYER(PLAYER *player);
extern Moby *PLAYER_AutoAim__FP6PLAYERP4VEC3PC7MATRIX4PC4VEC3fbPC20PLAYER_AutoAimConfig(PLAYER *player, const VEC3 *dir, const MATRIX4 *aim, const VEC3 *pos, float range, int firstPerson, const PLAYER_AutoAimConfig *config);
extern void CLANK_RegisterInterestingObject__FP5CLANKP4MobyibPC4VEC3(PLAYER *clank, Moby *moby, int priority, int b, const VEC3 *offset);
extern Moby *GadgetTarget_GetClosestOnScreen__FPC4VEC3fUiPb(const VEC3 *pos, float radius, unsigned int gadget, unsigned char *marked);
extern void ThrowTie_DrawReticle__FP4Moby(Moby *self);
extern void ThrowTie_Finished__FP4Moby(Moby *self);
extern void ThrowTie_UpdateMotion__FP4MobyP15ThrowTieContentP6PLAYER(Moby *self, ThrowTieContent *state, PLAYER *player);
extern void ThrowTie_UpdateBounce__FP4MobyP15ThrowTieContentP6PLAYER(Moby *self, ThrowTieContent *state, PLAYER *player);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id, const VEC3 *pos);
extern void RIBBON_GetCurrentPoint__FPC18RIBBON_LinearGroupP18RIBBON_LinearPoint(const RIBBON_LinearGroup *group, RIBBON_LinearPoint *point);
extern void RIBBON_MoveEndpoint__FP18RIBBON_LinearGroupPC18RIBBON_LinearPointfb(RIBBON_LinearGroup *group, const RIBBON_LinearPoint *point, float width, int b);
extern int CLANK_IsCatchingThrowTie__FP6PLAYER(PLAYER *player);
extern float SECANIM_GetAnimTime__FPC6PLAYER(const PLAYER *player);
extern void ThrowTie_CaughtByPlayer__FP6PLAYERP4Moby(PLAYER *player, Moby *self);

static __inline__ float DistanceSquared(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}

static __inline__ float WrapAngle(float angle)
{
    return angle - floorf(angle * 0.159154937f + 0.5f) * 6.28318548f;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *v, float scale)
{
    out->x += v->x * scale;
    out->y += v->y * scale;
    out->z += v->z * scale;
}

static __inline__ void ScaleAdd(VEC3 *out, const VEC3 *base, const VEC3 *v, float scale)
{
    out->x = base->x + v->x * scale;
    out->y = base->y + v->y * scale;
    out->z = base->z + v->z * scale;
}

static __inline__ void TransformPoint(VEC3 *out, const MATRIX4 *m, const VEC3 *v)
{
    ScaleAdd(out, &m->pos, (const VEC3 *)&m->right, v->x);
    AddScaled(out, (const VEC3 *)&m->forward, v->y);
    AddScaled(out, &m->up, v->z);
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

/* Places the tie between the point where it was called back and the hand. */
static __inline__ void MoveToHand(const ThrowTieContent *state, VEC3 *pos, const VEC3 *hand, float t)
{
    pos->x = (hand->x - state->catchPos.x) * t + state->catchPos.x;
    pos->y = (hand->y - state->catchPos.y) * t + state->catchPos.y;
    pos->z = (hand->z - state->catchPos.z) * t + state->catchPos.z;
}

void ThrowTie_Update__FP4Mobyf(Moby *self, float dt)
{
    ThrowTieContent *state = self->state;
    PLAYER *player = state->player;
    const MATRIX4 *aim = PLAYER_GetAimMatrix__FP6PLAYER(player);

    state->time += 1.0f / 25.0f;
    state->spin += -0.32f;
    state->spin = WrapAngle(state->spin);

    switch (self->mode) {
    case 0:
        if (!SOUND_IsHandleValid__FUi(state->sound)) {
            int index = GADGET_GetData__FUi(11)->level < 3 ? 0 : 3;

            state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(
                self, &D_L01_003B0E00[index], 1.0f, 1.0f, 1, 1.0f, 0, 0);
        }
        state->target = 0;
        if (D_L01_0026CB25) {
            ThrowTieTether_GetAllOnScreen__FPP4MobyUiPC4VEC3fb(&state->target, 1, &aim->pos, 400.0f, 1);
        }
        if (state->target == 0) {
            state->target = PLAYER_AutoAim__FP6PLAYERP4VEC3PC7MATRIX4PC4VEC3fbPC20PLAYER_AutoAimConfig(
                player, &aim->up, aim, &self->matrix.pos, 15.0f, FIRSTPERSON_IsActive__FP6PLAYER(player), &D_L01_002AE3B0);
        }
        if (state->target != 0) {
            CLANK_RegisterInterestingObject__FP5CLANKP4MobyibPC4VEC3(g_pActivePlayer.player, state->target, 25, 1, &g_zeroVec3);
        }
        if (state->target == 0 || state->target->type->category == 5) {
            if (D_L01_0026CB25) {
                ThrowTieTether_GetAllOnScreen__FPP4MobyUiPC4VEC3fb(&state->target, 1, &aim->pos, 400.0f, 0);
            }
        }
        if (D_L01_0026CB24) {
            unsigned char marked = 0;
            Moby *closest = GadgetTarget_GetClosestOnScreen__FPC4VEC3fUiPb(&self->matrix.pos, 20.0f, 11, &marked);

            if (closest != 0 && (state->target == 0 || state->target->type->category == 5 || marked)) {
                state->target = closest;
            }
        }
        ThrowTie_DrawReticle__FP4Moby(self);
        break;
    case 1:
        break;
    case 2:
        self->timer += 1.0f / 25.0f;
        if (self->timer >= 5.0f) {
            ThrowTie_Finished__FP4Moby(self);
        } else if (state->returning && DistanceSquared(&player->moby->matrix.pos, &self->matrix.pos) >= 400.0f) {
            if (state->level >= 3) {
                FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(43, &self->matrix.pos);
            } else {
                FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(14, &self->matrix.pos);
            }
            ThrowTie_Finished__FP4Moby(self);
        } else {
            ThrowTie_UpdateMotion__FP4MobyP15ThrowTieContentP6PLAYER(self, state, player);
            ThrowTie_UpdateBounce__FP4MobyP15ThrowTieContentP6PLAYER(self, state, player);
        }
        break;
    case 3:
        if (self->phase == 0) {
            VEC3 hand;
            RIBBON_LinearPoint point;

            self->timer += 1.0f / (0.15f * 25.0f);
            if (self->timer > 1.0f) {
                self->timer = 1.0f;
            }
            TransformPoint(&hand, &player->matrix, &D_L01_002AE358);
            MoveToHand(state, &self->matrix.pos, &hand, self->timer);
            RIBBON_GetCurrentPoint__FPC18RIBBON_LinearGroupP18RIBBON_LinearPoint(&state->ribbon, &point);
            Copy(&point.pos, &self->matrix.pos);
            RIBBON_MoveEndpoint__FP18RIBBON_LinearGroupPC18RIBBON_LinearPointfb(&state->ribbon, &point, D_L01_0026CB30, 0);
            if (state->level != 0) {
                RIBBON_MoveEndpoint__FP18RIBBON_LinearGroupPC18RIBBON_LinearPointfb(&state->trail, &point, D_L01_0026CB30, 0);
            }
            if (self->timer >= 1.0f) {
                self->phase = 1;
            }
        } else if (!CLANK_IsCatchingThrowTie__FP6PLAYER(player) || SECANIM_GetAnimTime__FPC6PLAYER(player) >= 0.766666651f) {
            ThrowTie_CaughtByPlayer__FP6PLAYERP4Moby(player, self);
        }
        break;
    }
}
