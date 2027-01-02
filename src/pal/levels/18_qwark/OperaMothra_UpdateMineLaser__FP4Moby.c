/* OperaMothra_UpdateMineLaser__FP4Moby -- 1300 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the mine laser of the opera moth: the beam shoots out to its target,
 * hurting what it meets, and leaves a mine there; then its tail catches up.
 * After seven shots the attack ends.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;

typedef struct SoundHandle { int data[2]; } SoundHandle;
typedef struct Line_Group { char pad_00[0x60]; } Line_Group;

typedef struct MobyType {
    char pad_00[0x20];
    void *damage;                   /* 0x20 */
} MobyType;

typedef struct MothraState {
    float health;                   /* 0x000 */
    char pad_004[0x7C];
    Line_Group lines[2];            /* 0x080 */
    VEC3 laserStart;                /* 0x140 */
    VEC3 laserEnd;                  /* 0x14C */
    VEC3 shootPos;                  /* 0x158 */
    char pad_164[0x1C];
    int laserSound;                 /* 0x180 */
    unsigned char laserActive;      /* 0x184 */
    unsigned char shotCount;        /* 0x185 */
} MothraState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    char pad_44;
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0x11];
    MothraState *state;             /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

extern int G_levelId;
extern float g_ob_help_timer;
extern const VEC3 G_UpVector;
extern const VEC3 D_L18_0024CEE8;
extern const SoundHandle D_L18_0034AFD8;
extern const SoundHandle D_L18_0034AFE0;

extern float sqrtf(float x);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int name, unsigned int level, int replay);
extern void HUDBOSSBAR_Refresh__FUiffUc(unsigned int name, float max, float value, unsigned char time);
extern Moby *MOBYCOLL_FindMobyWithRay__FPC4VEC3T0fiii25MobyFormCollisionCategory(const VEC3 *start, const VEC3 *dir, float length, int a, int b, int c, int category);
extern int MOBY_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC3T4T0(Moby *moby, float damage, int type, int strength, const VEC3 *pos, const VEC3 *dir, Moby *source);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_SetPosition__FUiPC4VEC3(unsigned int handle, const VEC3 *pos);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SoundHandle *h, const VEC3 *pos, float volume, float pitch, int a, float b, float c, float d);
extern void Line_Stop__FP10Line_Group(Line_Group *lines);
extern void DRAW_AddStageRenderCallback__F10DRAW_LayerPF10DRAW_LayerPv_vPv(int layer, void (*callback)(int layer, void *arg), void *arg);
extern void OperaMine_Create__FPC4VEC3(const VEC3 *pos);
extern void OperaMothra_FacePlayer__FP4Moby(Moby *self);
extern void OperaMothra_UpdateCamera__FP4Moby(Moby *self);
extern void OperaMothra_GetShootPos__FP4MobyUi(Moby *self, unsigned int index);
extern void OperaMothra_FlapWings__FP4Moby(Moby *self);
extern void OperaMothra_DrawStrings__F10DRAW_LayerPv(int layer, void *arg);

#define POS(moby) ((const VEC3 *)&(moby)->matrix.row[3])
#define PLAY_SOUND(sound, moby) \
    SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&(sound), POS(moby), 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f)

static __inline__ void Copy(VEC3 *out, const VEC3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

/* Turns an offset in the space of a matrix into a world position. */
static __inline__ void LocalToWorld(VEC3 *out, const MATRIX4 *m, const VEC3 *a)
{
    AddScaled(out, (const VEC3 *)&m->row[3], (const VEC3 *)&m->row[0], a->x);
    AddScaled(out, out, (const VEC3 *)&m->row[1], a->y);
    AddScaled(out, out, (const VEC3 *)&m->row[2], a->z);
}

/* Returns the length the vector had, 0 when the fallback was taken. */
static __inline__ float NormalizeOr(VEC3 *out, const VEC3 *v, const VEC3 *fallback)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float len;
    float inv;

    if (len2 < 9.5367432e-07f) {
        Copy(out, fallback);
        return 0.0f;
    }
    len = sqrtf(len2);
    inv = 1.0f / len;
    out->x = inv * v->x;
    out->y = inv * v->y;
    out->z = inv * v->z;
    return len;
}

/* Finds the moby a beam between two points meets. */
static __inline__ Moby *FindHit(const VEC3 *start, const VEC3 *end)
{
    VEC3 beam;
    VEC3 dir;
    float length;

    Subtract(&beam, end, start);
    length = NormalizeOr(&dir, &beam, &G_UpVector);
    return MOBYCOLL_FindMobyWithRay__FPC4VEC3T0fiii25MobyFormCollisionCategory(start, &dir, length, 0x29, 1, 0x20, 1);
}

static __inline__ void RefreshBossBar(const MothraState *state)
{
    HUDBOSSBAR_Refresh__FUiffUc(0x1775, ENEMYSTATS_GetHealth__FUiUib(0x2C8CCAC4, G_levelId, GLOBALVARS_IsInReplayMode__Fv()), state->health, 75);
    g_ob_help_timer = 0.0f;
}

void OperaMothra_UpdateMineLaser__FP4Moby(Moby *self)
{
    MothraState *state = self->state;
    VEC3 pos;
    VEC3 delta;

    RefreshBossBar(state);
    OperaMothra_FacePlayer__FP4Moby(self);
    OperaMothra_UpdateCamera__FP4Moby(self);
    if (self->phase == 0) {
        Moby *hit;

        self->timer += 1.0f / (0.3f * 25.0f);
        if (self->timer > 1.0f)
            self->timer = 1.0f;
        pos.x = state->shootPos.x;
        pos.z = state->shootPos.z;
        pos.y = 0.0f;
        Subtract(&delta, &pos, &state->laserStart);
        AddScaled(&state->laserEnd, &state->laserStart, &delta, self->timer);
        hit = FindHit(&state->laserStart, &state->laserEnd);
        if (hit != 0 && hit->type->damage != 0)
            MOBY_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC3T4T0(hit, 100.0f, 0, 3, &state->laserStart, &delta, self);
        if (SOUND_IsHandleValid__FUi(state->laserSound))
            SOUND_SetPosition__FUiPC4VEC3(state->laserSound, &state->laserEnd);
        if (self->timer >= 1.0f) {
            OperaMine_Create__FPC4VEC3(&state->laserEnd);
            self->timer = 0.0f;
            self->phase = 1;
        }
    } else if (self->phase == 1) {
        self->timer += 1.0f / (0.3f * 25.0f);
        if (self->timer > 1.0f)
            self->timer = 1.0f;
        LocalToWorld(&pos, &self->matrix, &D_L18_0024CEE8);
        Subtract(&delta, &state->laserEnd, &pos);
        AddScaled(&state->laserStart, &pos, &delta, self->timer);
        if (self->timer >= 1.0f) {
            state->shotCount++;
            if (state->shotCount >= 7) {
                PLAY_SOUND(D_L18_0034AFD8, self);
                state->laserActive = 0;
                self->timer = 0.0f;
                Line_Stop__FP10Line_Group(&state->lines[0]);
                Line_Stop__FP10Line_Group(&state->lines[1]);
                self->mode = 4;
            } else {
                state->laserSound = PLAY_SOUND(D_L18_0034AFE0, self);
                Copy(&state->laserStart, &pos);
                OperaMothra_GetShootPos__FP4MobyUi(self, state->shotCount);
                self->phase = 0;
                self->timer = 0.0f;
            }
        }
    }
    OperaMothra_FlapWings__FP4Moby(self);
    DRAW_AddStageRenderCallback__F10DRAW_LayerPF10DRAW_LayerPv_vPv(0x1D, OperaMothra_DrawStrings__F10DRAW_LayerPv, self);
}
