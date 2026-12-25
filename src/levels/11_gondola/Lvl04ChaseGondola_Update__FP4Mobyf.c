/* Lvl04ChaseGondola_Update__FP4Mobyf -- 692 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the chase gondola along its curve, carrying the player who stands on it,
 * notes whether he is within reach of the enemies, and runs its sounds and engines.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct CurvePoint {
    char pad_00[0xC];
    int forceShot;                  /* 0x0C */
} CurvePoint;

typedef struct Curve {
    char pad_00[4];
    CurvePoint *points;             /* 0x04 */
} Curve;

typedef struct ChaseGondolaState {
    char pad_00[0x18];
    struct Moby *copter;            /* 0x18 */
    Curve *curve;                   /* 0x1C */
    char pad_20[0xC];
    float speed;                    /* 0x2C */
    int unk_30;                     /* 0x30 */
    unsigned char segment;          /* 0x34 */
    VEC3 movement;                  /* 0x38 */
    VEC3 playerMovement;            /* 0x44 */
    char pad_50[0x1D];
    unsigned char playerInBounds;   /* 0x6D */
    int sounds[2];                  /* 0x70 */
} ChaseGondolaState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[9];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    ChaseGondolaState *state;       /* 0x58 */
} Moby;

typedef struct GadgetState {
    char pad_00[0x44];
    int unk_44;                     /* 0x44 */
} GadgetState;

typedef struct PLAYER {
    char pad_000[0x30];
    VEC4 pos;                       /* 0x030 */
    char pad_040[0x1F0];
    Moby *ground;                   /* 0x230 */
    char pad_234[0x94];
    VEC3 unk_2C8;                   /* 0x2C8 */
    char pad_2D4[0xD4];
    VEC3 unk_3A8;                   /* 0x3A8 */
    char pad_3B4[0x1C0];
    GadgetState *gadgets;           /* 0x574 */
} PLAYER;

extern int G_invalidSoundHandle;
extern PLAYER *g_pActivePlayer;
extern const SOUND_ASSET_HANDLE D_L11_003CA120;
extern const SOUND_ASSET_HANDLE D_L11_003CA128;
extern const VEC3 D_L11_002C5F7C;

extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(
    Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int b, float distance,
    unsigned char c, int d);
extern int MOBY_PlaySoundWithOffset__FP4MobyRC18SOUND_ASSET_HANDLEPC4VEC3ffbfT5(
    Moby *moby, const SOUND_ASSET_HANDLE *sound, const VEC3 *offset, float volume, float pitch,
    int b, float distance, int c);
extern int GU_FollowCurve__FP4VEC3PC5CurvePUcfbT0PfT4(
    VEC3 *pos, const Curve *curve, unsigned char *segment, float speed, int a, VEC3 *direction,
    float *b, int c);
extern void MOBY_DestroyMoby__FP4MobybN21(struct Moby *moby, int flag1, int flag2, int flag3);
extern void HellaCopter_ForceShootNow__FP4MobyT0(Moby *copter, Moby *target);
extern unsigned char CLANK_IsOnGround__FP6PLAYER(PLAYER *player);
extern int Lvl04ChaseGondola_IsInEnemyBounds__FP4MobyP4VEC3b(Moby *gondola, VEC4 *position,
                                                             int clamp);
extern void Lvl04ChaseGondola_Moved__FP4Moby(Moby *self);
extern void Lvl04ChaseGondola_UpdateCareen__FP4Moby(Moby *self);
extern void Lvl04ChaseGondola_DrawEngines__FP4Moby(Moby *self);

static __inline__ int IsInState(const GadgetState *gadget, int state)
{
    return gadget->unk_44 == state;
}

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Add(VEC3 *v, const VEC3 *offset)
{
    v->x += offset->x;
    v->y += offset->y;
    v->z += offset->z;
}

void Lvl04ChaseGondola_Update__FP4Mobyf(Moby *self, float dt)
{
    ChaseGondolaState *state = self->state;
    PLAYER *player = g_pActivePlayer;

    if (state->sounds[0] == G_invalidSoundHandle)
        state->sounds[0] = MOBY_PlaySoundWithOffset__FP4MobyRC18SOUND_ASSET_HANDLEPC4VEC3ffbfT5(
            self, &D_L11_003CA128, &D_L11_002C5F7C, 1.0f, 1.0f, 1, 1.0f, 0);
    if (state->sounds[1] == G_invalidSoundHandle)
        state->sounds[1] = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(
            self, &D_L11_003CA120, 1.0f, 1.0f, 1, 1.0f, 0, 0);

    switch (self->mode) {
    case 0:
        if (!IsInState(g_pActivePlayer->gadgets, 1))
            return;
        if (state->curve != 0) {
            VEC3 previous;
            unsigned char segment;
            unsigned char current;

            CopyVector(&previous, &self->pos);
            segment = state->segment;
            if (GU_FollowCurve__FP4VEC3PC5CurvePUcfbT0PfT4(&self->pos, state->curve,
                                                           &state->segment, state->speed, 1, 0, 0,
                                                           1)) {
                MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
                return;
            }
            current = state->segment;
            if (segment != current) {
                if (state->curve->points[current].forceShot != 0)
                    HellaCopter_ForceShootNow__FP4MobyT0(state->copter, self);
            }
            Subtract(&state->movement, &self->pos, &previous);
            if (player->ground == self) {
                Add(&player->unk_2C8, &state->movement);
                CopyVector(&state->playerMovement, &state->movement);
                Add(&player->unk_3A8, &state->movement);
            }
            Lvl04ChaseGondola_Moved__FP4Moby(self);
        }
        if (CLANK_IsOnGround__FP6PLAYER(player) && player->ground == self) {
            int inBounds = Lvl04ChaseGondola_IsInEnemyBounds__FP4MobyP4VEC3b(
                self, &player->pos, state->playerInBounds);

            if (inBounds)
                state->playerInBounds = inBounds;
        } else {
            state->playerInBounds = 0;
        }
        break;
    case 1:
        Lvl04ChaseGondola_UpdateCareen__FP4Moby(self);
        break;
    }
    Lvl04ChaseGondola_DrawEngines__FP4Moby(self);
}
