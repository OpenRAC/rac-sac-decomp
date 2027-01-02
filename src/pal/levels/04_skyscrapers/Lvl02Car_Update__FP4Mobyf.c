/* Lvl02Car_Update__FP4Mobyf -- 1404 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Lets the hovering car sink and swing on its springs when the player lands on it,
 * carrying the player along, counts the landings that open the secret, and brings
 * the car back up after it.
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

typedef struct MATRIX4 {
    VEC4 right; /* 0x00 */
    VEC4 up; /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos; /* 0x30 */
} MATRIX4;

typedef struct SpringCoef {
    float posPos; /* 0x00 */
    float posVel; /* 0x04 */
    float velPos; /* 0x08 */
    float velVel; /* 0x0C */
} SpringCoef;

typedef struct CarState {
    char pad_00[0x18];
    SpringCoef landSpring; /* 0x18 */
    float landVelocity; /* 0x28 */
    float landOffset; /* 0x2C */
    SpringCoef swingSpring; /* 0x30 */
    float swingVelocityX; /* 0x40 */
    float swingVelocityZ; /* 0x44 */
    float swingOffsetX; /* 0x48 */
    float swingOffsetZ; /* 0x4C */
    SpringCoef idleSpring; /* 0x50 */
    float idleVelocity; /* 0x60 */
    float idleOffset; /* 0x64 */
    VEC3 home; /* 0x68 */
    unsigned int sound; /* 0x74 */
    unsigned char landings; /* 0x78 */
} CarState;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    char pad_40[0x5];
    unsigned char mode; /* 0x45 */
    unsigned char phase; /* 0x46 */
    char pad_47[0x11];
    CarState *state; /* 0x58 */
    unsigned int id; /* 0x5C */
    char pad_60[0x10];
    float timer; /* 0x70 */
    char pad_74[0x2];
    unsigned char drawDistance; /* 0x76 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x22C];
    Moby *ground; /* 0x22C */
    char pad_230[0x34];
    unsigned int flags; /* 0x264 */
    char pad_268[0x60];
    VEC3 carried; /* 0x2C8 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const void *pos, float f0, float f1, int flag, float f2, float f3, float f4);
extern void SOUND_SetPitchScale__FUif(unsigned int sound, float scale);
extern void MU_UnderdampedSpringSetup__FP11SpringCoefffff(SpringCoef *spring, float stiffness, float damping, float step);
extern int HUDHELP_IsHelpShowing__Fv(void);
extern int HUDHELP_WasShown__Fi(int id);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern const MATRIX4 *LEVEL_GetBackupMobyMatrix__FPC4Moby(const Moby *moby);
extern void Lvl02Car_UpdateSecret__FP4Moby(Moby *self);
extern void Lvl02Car_Moved__FP4Moby(Moby *self);

typedef struct Bool {
    unsigned char value;
} Bool;

static __inline__ Bool IsNearZero(float value)
{
    Bool result;

    result.value = __builtin_fabsf(value) <= 9.99999975e-06f;
    return result;
}

static __inline__ float EaseInOut(float from, float to, float t)
{
    if (t <= 9.99999975e-05f)
        return from;
    if (t >= 0.999000013f)
        return to;
    return (to - from) * (t * t * -2.0f * t + t * t * 3.0f) + from;
}

static __inline__ unsigned char EaseTo(float *value, float from, float to, float *timer, float step)
{
    *timer += step;
    if (*timer > 1.0f)
        *timer = 1.0f;
    *value = EaseInOut(from, to, *timer);
    if (IsNearZero(*timer - 1.0f).value)
        return 1;
    return 0;
}

static __inline__ float UpdateSpring(const SpringCoef *spring, float home, float *offset, float *velocity)
{
    float oldVelocity = *velocity;
    float fromVelocity = spring->posVel * oldVelocity;
    float oldOffset = *offset;
    float newOffset = spring->posPos * oldOffset + fromVelocity;
    float newVelocity = spring->velPos * oldOffset + spring->velVel * oldVelocity;
    float position = home + newOffset;

    *offset = newOffset;
    *velocity = newVelocity;
    return position;
}

#define SHOW_HELP(text, id) \
    do { \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 1, 0); \
    } while (0)

#define LERP(from, to, t) ((from) + ((to) - (from)) * (t))

void Lvl02Car_Update__FP4Mobyf(Moby *self, float dt)
{
    CarState *state = self->state;
    PLAYER *player = g_pActivePlayer;
    float moved;

    if (self->mode == 0) {
        if (state->sound == 0)
            state->sound = SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0x60918957, &self->matrix.pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
        if (player->ground == self && (player->flags & 2)) {
            state->landOffset = 0.0f;
            MU_UnderdampedSpringSetup__FP11SpringCoefffff(&state->landSpring, 7.0f, 4.0f, dt);
            state->landVelocity = -7.0f;
            state->idleOffset = 0.0f;
            self->mode = 1;
            state->landings++;
            if (self->id == 0x66857458 && state->landings > 16) {
                self->mode = 3;
                self->phase = 2;
                self->timer = 0.0f;
                return;
            }
        }
    } else if (self->mode == 1) {
        if (!(player->flags & 2))
            self->mode = 2;
    } else if (self->mode == 2) {
        self->mode = 0;
    } else if (self->mode == 3) {
        Lvl02Car_UpdateSecret__FP4Moby(self);
        return;
    } else if (self->mode == 4) {
        float home;

        if (!HUDHELP_IsHelpShowing__Fv() && !HUDHELP_WasShown__Fi(-0xAF))
            SHOW_HELP("ht_clank_glide", -0xAF);
        home = LEVEL_GetBackupMobyMatrix__FPC4Moby(self)->pos.y;
        if (EaseTo(&self->matrix.pos.y, home - 10.0f, home, &self->timer, 1.0f / 75.0f)) {
            self->mode = 0;
            self->drawDistance = 30;
        }
        return;
    }
    if (state->sound != 0)
        SOUND_SetPitchScale__FUif(state->sound, LERP(1.0f, 0.8f, __builtin_fabsf(state->landOffset) / 0.66f));
    if (!IsNearZero(state->landVelocity).value) {
        moved = self->matrix.pos.y;
        self->matrix.pos.y = UpdateSpring(&state->landSpring, state->home.y, &state->landOffset, &state->landVelocity);
        moved = self->matrix.pos.y - moved;
        if (player->ground == self && (player->flags & 2))
            player->carried.y += moved;
    } else if (!IsNearZero(state->idleVelocity).value) {
        moved = self->matrix.pos.y;
        self->matrix.pos.y = UpdateSpring(&state->idleSpring, state->home.y, &state->idleOffset, &state->idleVelocity);
        moved = self->matrix.pos.y - moved;
        if (player->ground == self && (player->flags & 2))
            player->carried.y += moved;
    }
    if (!IsNearZero(state->swingVelocityX).value && !IsNearZero(state->swingVelocityZ).value) {
        moved = self->matrix.pos.x;
        self->matrix.pos.x = UpdateSpring(&state->swingSpring, state->home.x, &state->swingOffsetX, &state->swingVelocityX);
        moved = self->matrix.pos.x - moved;
        if (player->ground == self && (player->flags & 2))
            player->carried.x += moved;
        moved = self->matrix.pos.z;
        self->matrix.pos.z = UpdateSpring(&state->swingSpring, state->home.z, &state->swingOffsetZ, &state->swingVelocityZ);
        moved = self->matrix.pos.z - moved;
        if (player->ground == self && (player->flags & 2))
            player->carried.z += moved;
    }
    Lvl02Car_Moved__FP4Moby(self);
}
