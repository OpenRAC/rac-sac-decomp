/* Lvl07Gear_Update__FP4Mobyf -- 1072 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs a gear: raises it from the floor, plays its turning sound, slows it down until
 * it stops, and turns it. A player standing on the gear is carried round with it and
 * pushed outwards. The height difference to the player is stored and then cleared.
 * The handle of the sound played while rising is not kept.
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

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    unsigned int door;              /* 0x5C */
    char pad_60[4];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct SoundHandle {
    unsigned int id;                /* 0x00 */
} SoundHandle;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct GearState {
    char pad_00[0x58];
    float angle;                    /* 0x58 */
    float angleStep;                /* 0x5C */
    float restHeight;               /* 0x60 */
    SoundHandle sound;              /* 0x64 */
    unsigned char risePlayed;       /* 0x68 */
} GearState;

typedef struct GearParams {
    char pad_00[4];
    float speed;                    /* 0x04 */
} GearParams;

typedef struct PLAYER {
    MATRIX4 matrix;                 /* 0x000 */
    char pad_40[0x1EC];
    Moby *ground;                   /* 0x22C */
    char pad_230[0x98];
    VEC3 push;                      /* 0x2C8 */
} PLAYER;

/* A matrix row seen as a vector of three. */
#define ROW(matrix, index) ((VEC3 *)&(matrix)->row[index])

extern PLAYER *g_pActivePlayer;
extern SoundHandle G_invalidSoundHandle;
extern SOUND_ASSET_HANDLE D_L19_003BF060[];
extern SOUND_ASSET_HANDLE D_L19_003BF070;

extern float sqrtf(float x);
extern float fabsf(float x);
extern unsigned int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int flag, float distance, unsigned char group, int loop);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern void Lvl07Gear_Moved__FP4Moby(Moby *moby);
extern void Lvl07Gear_CheckForBlossom__FP4Moby(Moby *moby);
extern int CLANK_IsOnGround__FP6PLAYER(PLAYER *player);
extern int VEC_InverseMat4__FP7MATRIX4PC7MATRIX4(MATRIX4 *out, const MATRIX4 *in);
extern void VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(MATRIX4 *out, const MATRIX4 *a, const MATRIX4 *b);
extern void VEC_rotateMatrix4AroundY__FP7MATRIX4f(MATRIX4 *matrix, float angle);
extern void PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(PLAYER *player, const MATRIX4 *matrix);

static __inline__ void VEC_Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void VEC_Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void VEC_AddScaled(VEC3 *out, const VEC3 *v, float scale)
{
    out->x += v->x * scale;
    out->y += v->y * scale;
    out->z += v->z * scale;
}

static __inline__ float VEC_LengthSquared(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void VEC_Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void VEC_Scale(VEC3 *v, float scale)
{
    VEC_Set(v, scale * v->x, scale * v->y, scale * v->z);
}

/* Uses the fallback when the vector is too short to have a direction. */
static __inline__ void VEC_NormalizeOr(VEC3 *v, const VEC3 *fallback)
{
    float lengthSquared = VEC_LengthSquared(v);

    if (lengthSquared < 9.53674316e-07f)
        VEC_Copy(v, fallback);
    else
        VEC_Scale(v, 1.0f / sqrtf(lengthSquared));
}

/* Turns the gear about the vertical axis through its own position. */
static __inline__ void Rotate(Moby *self, const GearState *state)
{
    VEC3 pos;

    VEC_Copy(&pos, ROW(&self->matrix, 3));
    VEC_rotateMatrix4AroundY__FP7MATRIX4f(&self->matrix, state->angle);
    VEC_Copy(ROW(&self->matrix, 3), &pos);
}

static __inline__ int IsStandingOn(PLAYER *player, const Moby *moby)
{
    return player->ground == moby && CLANK_IsOnGround__FP6PLAYER(player);
}

/* Ends the turning and its sound. */
static __inline__ void Stop(Moby *self, GearState *state)
{
    state->angle = 0.0f;
    self->mode = 2;
    self->flags |= 0x10;
    if (state->sound.id != 0) {
        MOBY_StopSound__FUi(state->sound.id);
        state->sound = G_invalidSoundHandle;
    }
}

void Lvl07Gear_Update__FP4Mobyf(Moby *self, float dt)
{
    GearState *state = self->state;
    PLAYER *player;

    if (self->mode == 3)
        return;
    if (self->mode == 4) {
        self->matrix.row[3].y += 0.1f;
        if (self->matrix.row[3].y >= state->restHeight) {
            self->matrix.row[3].y = state->restHeight;
            self->mode = 0;
        } else if (!state->risePlayed && self->matrix.row[3].y >= state->restHeight - 1.0f) {
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L19_003BF070, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            state->risePlayed = 1;
        }
        Lvl07Gear_Moved__FP4Moby(self);
    }
    if (self->mode == 2)
        return;
    if (state->sound.id == G_invalidSoundHandle.id) {
        GearParams *params = self->params;
        int slow = params->speed >= 0.1f ? 0 : 1;

        state->sound.id = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L19_003BF060[slow], 1.0f, 1.0f, 1, 1.0f, 0, 0);
    }
    if (self->mode == 1) {
        state->angle -= state->angleStep;
        if (((GearParams *)self->params)->speed >= 0.0f) {
            if (state->angle <= 0.0f)
                Stop(self, state);
        } else {
            if (state->angle >= 0.0f)
                Stop(self, state);
        }
    } else if (self->mode == 0) {
        Lvl07Gear_CheckForBlossom__FP4Moby(self);
    }

    player = g_pActivePlayer;
    if (IsStandingOn(player, self)) {
        {
            MATRIX4 inverse;
            MATRIX4 local;
            VEC3 pos;
            VEC3 outward;

            if (!VEC_InverseMat4__FP7MATRIX4PC7MATRIX4(&inverse, &self->matrix))
                return;
            VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(&local, &player->matrix, &inverse);
            VEC_Copy(&pos, ROW(&self->matrix, 3));
            VEC_rotateMatrix4AroundY__FP7MATRIX4f(&self->matrix, state->angle);
            VEC_Copy(ROW(&self->matrix, 3), &pos);
            VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(&local, &local, &self->matrix);
            PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(g_pActivePlayer, &local);
            VEC_Subtract(&outward, ROW(&player->matrix, 3), ROW(&self->matrix, 3));
            outward.y = 0.0f;
            VEC_NormalizeOr(&outward, ROW(&self->matrix, 2));
            VEC_AddScaled(&player->push, &outward, fabsf(state->angle * 0.5f));
        }
    } else {
        Rotate(self, state);
    }
}
