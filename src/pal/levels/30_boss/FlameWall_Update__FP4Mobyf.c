/* FlameWall_Update__FP4Mobyf -- 712 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the flame wall: its flames appear one after another, then the wall moves
 * until the player is out of reach, and finally it fades out and is destroyed.
 */

typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) VEC4;

typedef struct {
    VEC4 row[4];
} MATRIX4;

typedef struct AnimatedFireCard {
    char pad_00[0xC];
    float width;                 /* 0x0C */
    char pad_10[4];
    unsigned int color;          /* 0x14 */
    char pad_18[8];
    float height;                /* 0x20 */
    float scale;                 /* 0x24 */
    float unk_28;                /* 0x28 */
    float unk_2C;                /* 0x2C */
    float unk_30;                /* 0x30 */
} AnimatedFireCard;

typedef struct {
    AnimatedFireCard flames[8];  /* 0x000 */
    float flameCount;            /* 0x1A0 */
    float fade;                  /* 0x1A4 */
    unsigned char unk_1A8;       /* 0x1A8 */
} FlameWallState;

typedef struct SOUND_ASSET_HANDLE SOUND_ASSET_HANDLE;

typedef struct {
    float radius;                /* 0x00 */
} PlayerParams;

typedef struct {
    MATRIX4 matrix;              /* 0x00 */
    char pad_40[5];
    unsigned char mode;          /* 0x45 */
    char pad_46[0xE];
    PlayerParams *params;        /* 0x54 */
    FlameWallState *state;       /* 0x58 */
    char pad_5C[0x14];
    float timer;                 /* 0x70 */
} Moby;

enum {
    WALL_STARTING,
    WALL_MOVING,
    WALL_FADING
};

extern Moby *g_baPActive;
extern const SOUND_ASSET_HANDLE D_L30_0039DB40;

extern void AnimatedFire_Add__FP16AnimatedFireCard(AnimatedFireCard *card);
extern void FlameWall_Position__FP4Mobyff(Moby *self, float width, float angle);
extern void FlameWall_Collision__FP4Mobyff(Moby *self, float width, float angle);
extern void FlameWall_Move__FP4Mobyb(Moby *self, int moving);
extern void FlameWall_UpdateParticles__FP4Moby(Moby *self);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SOUND_ASSET_HANDLE *h,
    float volume, float pitch, int b, float distance, unsigned char c, int d);

static __inline__ const float *Min(const float *a, const float *b)
{
    return *a < *b ? a : b;
}

static __inline__ void AddFlames(AnimatedFireCard *flames, int from, int to)
{
    int i;

    for (i = from; i < to; i++) {
        AnimatedFire_Add__FP16AnimatedFireCard(&flames[i]);
    }
}

static __inline__ float DistanceSquaredXZ(const VEC4 *a, const VEC4 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

static __inline__ int IsPlayerInReach(const VEC4 *pos, float margin)
{
    const Moby *player = g_baPActive;
    float reach;

    if (player == 0) {
        return 0;
    }
    reach = player->params->radius + margin;
    return DistanceSquaredXZ(&player->matrix.row[3], pos) <= reach * reach;
}

void FlameWall_Update__FP4Mobyf(Moby *self, float dt)
{
    FlameWallState *state = self->state;

    switch (self->mode) {
    case WALL_STARTING: {
        int i = (int)state->flameCount;
        float next = state->flameCount + 48.0f * (1.0f / 50.0f);
        float limit = 8.0f;

        state->flameCount = *Min(&next, &limit);
        self->timer -= 1.0f;
        if (self->timer <= 0.0f) {
            self->mode = WALL_MOVING;
            self->timer = 0.0f;
            state->flameCount = 8.0f;
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L30_0039DB40, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        }
        AddFlames(state->flames, i, (int)state->flameCount);
        FlameWall_Position__FP4Mobyff(self, 5.0f, 0.18675022f);
        FlameWall_Collision__FP4Mobyff(self, 5.0f, 0.18675022f);
        FlameWall_UpdateParticles__FP4Moby(self);
        break;
    }

    case WALL_MOVING:
        FlameWall_Move__FP4Mobyb(self, 1);
        if (!IsPlayerInReach(&self->matrix.row[3], 0.5f)) {
            self->mode = WALL_FADING;
            state->fade = 1.0f;
            break;
        }
        FlameWall_UpdateParticles__FP4Moby(self);
        break;

    case WALL_FADING:
        FlameWall_Move__FP4Mobyb(self, 0);
        state->fade -= 0.125f;
        if (state->fade <= 0.0f) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        } else {
            unsigned int color = (unsigned int)(state->fade * 255.0f) << 24 | 0xFFFFFF;
            int i;

            for (i = 0; i < 8; i++) {
                state->flames[i].color = color;
            }
        }
        break;
    }
}
