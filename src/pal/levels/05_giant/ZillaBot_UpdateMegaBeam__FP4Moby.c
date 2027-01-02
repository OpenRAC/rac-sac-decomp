/* ZillaBot_UpdateMegaBeam__FP4Moby -- 2904 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the phases of the mega beam: grow, track the player, fade out or be
 * reflected by a radar dish. While the beam is live it is cast into the world
 * and damages what it meets. Returns 1 once the attack is over.
 */

#define FRAME_TIME (1.0f / 25.0f)
#define EASE_STEP (1.0f / (0.33f * 25.0f))

typedef struct SoundHandle SoundHandle;

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX3 {
    VEC3 row[3];
} MATRIX3;

typedef struct MobyColl {
    unsigned char primCount; /* 0x00 */
    char pad_01[3];
    void *prims;             /* 0x04 */
} MobyColl;

typedef struct MobyForm {
    char pad_00[0x10];
    MobyColl *coll; /* 0x10 */
    char pad_14[0x20];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;   /* 0x04 */
    char pad_08[0x18];
    void *unk_20;      /* 0x20 */
    char pad_24[0xC];
    unsigned int id;   /* 0x30 */
} MobyType;

typedef struct Moby {
    VEC4 right;         /* 0x00 */
    VEC4 forward;       /* 0x10 */
    VEC4 up;            /* 0x20 */
    VEC4 pos;           /* 0x30 */
    MobyType *type;     /* 0x40 */
    unsigned char form; /* 0x44 */
    char pad_45[0x13];
    void *state;        /* 0x58 */
    char pad_5C[0x14];
    float timer;        /* 0x70 */
} Moby;

typedef struct ZillaBotState {
    char pad_000[0x134];
    VEC3 beamEnd;            /* 0x134 */
    char pad_140[0x10];
    float beamYaw;           /* 0x150 */
    float depthSpeed;        /* 0x154 */
    char pad_158[4];
    float depth;             /* 0x15C */
    char pad_160[0x18];
    Moby *radar;             /* 0x178 */
    char pad_17C[0x18];
    int beamSound;           /* 0x194 */
    char pad_198[4];
    unsigned char arena;     /* 0x19C */
    char pad_19D[6];
    unsigned char beamPhase; /* 0x1A3 */
    char pad_1A4;
    unsigned char unk_1A5;   /* 0x1A5 */
} ZillaBotState;

typedef struct PLAYER {
    char pad_000[0x30];
    VEC4 pos;           /* 0x030 */
    char pad_040[0x220];
    Moby *moby;         /* 0x260 */
} PLAYER;

typedef struct CollSurfaceInfo {
    VEC4 normal;   /* 0x00 */
    Moby *moby;    /* 0x10 */
    int kind;      /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

extern struct {
    PLAYER *player;
} g_pActivePlayer;
extern int G_levelId;
extern const SoundHandle D_L05_00336C88;
extern const SoundHandle D_L05_00336C90;
extern float D_L05_00238E38[];

extern float sqrtf(float x);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SoundHandle *h, float vol, float pitch, int b, float dist, unsigned char c, int d);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SoundHandle *h, const VEC3 *pos, float volume, float pitch, int a, float b, float c, float d);
extern void VEC_ConstructRotYMat3__FP7MATRIX3f(MATRIX3 *matrix, float angle);
extern void VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(void *output, const void *input, const MATRIX3 *rotation);
extern int GU_IsPointToLeft__H2Z4VEC4Z4VEC2_PCX01PCX11_b(const VEC4 *direction, const VEC2 *point);
extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(float *outDistance, CollSurfaceInfo *outInfo, const VEC3 *origin, const VEC3 *dir, float length, int flags, int arg7, int arg8, unsigned int arg9);
extern int MOBYCOLL_TestRayWithPrims__FPC4VEC3T0fPC12MobyCollPrimiPC7MATRIX4(const VEC3 *origin, const VEC3 *dir, float length, const void *prims, int count, const void *matrix);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetAttackDamage__FUiUiUib(unsigned int a, unsigned int b, unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackType__FUiUiUib(unsigned int a, unsigned int b, unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackStrength__FUiUiUib(unsigned int a, unsigned int b, unsigned int level, int replay);
extern void MOBY_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC3T4T0(Moby *m, float damage, int type, int strength, const VEC3 *from, const VEC3 *dir, Moby *source);
extern int PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(float damage, int type, int strength, const VEC4 *from, const VEC4 *dir, Moby *source, int b);
extern float ZillaBot_GetIdealMegaBeamDepth__FP4MobyPf(Moby *self, float *distance);
extern void ZillaBot_GetMegaBeamStartPoint__FP4MobyP4VEC3(Moby *self, VEC3 *out);
extern void ZillaBot_GetCurMegaBeamEndPoint__FP4MobyP4VEC3(Moby *self, VEC3 *out);
extern void ZillaBot_DrawMegaBeamLine__FP4VEC3T0b(VEC3 *from, VEC3 *to, int onGround);
extern void ZillaBot_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(Moby *self, float damage, int type, int strength, const VEC4 *from, const VEC4 *dir, Moby *source);
extern void ZillaBotRadar_Charge__FP4Mobyf(Moby *radar, float amount);
extern void ZillaBotRadar_GetRadarPos__FP4MobyP4VEC3(Moby *radar, VEC3 *out);
extern int ZillaBotRadar_IsAimedAtBoss__FP4Moby(Moby *radar);
extern void func_L05_0D1C00(Moby *self, int mode);

/* The attack's row in the enemy statistics. */
#define ATTACK_STAT(get) \
    get(0xDE9FDF43, 0xFC05AADC, G_levelId, GLOBALVARS_IsInReplayMode__Fv())

static __inline__ float SmoothStep(float t, const float *from, const float *to)
{
    float t2;

    if (t <= 0.0001f)
        return *from;
    if (t >= 0.999f)
        return *to;
    t2 = t * t;
    return (t2 * -2.0f * t + t2 * 3.0f) * (*to - *from) + *from;
}

static __inline__ int NearlyEqual(float a, float b)
{
    return __builtin_fabsf(a - b) <= 0.00001f;
}

/* Advances a 0..1 timer and eases a value with it; true when it is over. */
static __inline__ unsigned char StepEase(float *value, float *timer, float step, float from, float to)
{
    unsigned char done;

    *timer += step;
    if (*timer > 1.0f)
        *timer = 1.0f;
    *value = SmoothStep(*timer, &from, &to);
    done = NearlyEqual(*timer, 1.0f);
    if (done)
        return 1;
    return 0;
}

static __inline__ const float *Clamp(const float *value, const float *low, const float *high)
{
    return *value < *low ? low : (*high < *value ? high : value);
}

static __inline__ void AddTo(float *value, float amount)
{
    *value += amount;
}

static __inline__ void Copy3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Sub3(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled3(VEC3 *out, const VEC3 *a, const VEC3 *dir, float s)
{
    out->x = a->x + dir->x * s;
    out->y = a->y + dir->y * s;
    out->z = a->z + dir->z * s;
}

static __inline__ float Normalize3(VEC3 *v)
{
    float len2;
    float len;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.5367431640625e-07f)
        return 0.0f;
    len = sqrtf(len2);
    inv = 1.0f / len;
    v->x *= inv;
    v->y *= inv;
    v->z *= inv;
    return len;
}

static __inline__ int RayHitsMoby(const VEC3 *origin, const VEC3 *dir, float length, Moby *moby)
{
    MobyColl *coll = moby->type->forms[moby->form].coll;

    return MOBYCOLL_TestRayWithPrims__FPC4VEC3T0fPC12MobyCollPrimiPC7MATRIX4(origin, dir, length, coll->prims, coll->primCount, moby);
}

int ZillaBot_UpdateMegaBeam__FP4Moby(Moby *self)
{
    ZillaBotState *state = self->state;
    float length = 1.0f;

    if (state->beamPhase == 2) {
        state->beamSound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L05_00336C90, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        state->beamYaw = 0.0f;
        state->depthSpeed = 0.0f;
        self->timer = 0.0f;
        state->beamPhase = 3;
        state->radar = 0;
        return 0;
    } else if (state->beamPhase == 3) {
        if (StepEase(&length, &self->timer, EASE_STEP, 0.0f, 1.0f)) {
            self->timer = 0.0f;
            state->beamPhase = 4;
        }
    } else if (state->beamPhase == 4) {
        {
            VEC2 toPlayer;
            MATRIX3 rot;
            float distance;
            float idealDepth;
            float scale;
            float step;
            float turn;
            float maxYaw;
            float minYaw;

            idealDepth = ZillaBot_GetIdealMegaBeamDepth__FP4MobyPf(self, &distance);
            toPlayer.x = g_pActivePlayer.player->pos.x - self->pos.x;
            toPlayer.y = g_pActivePlayer.player->pos.z - self->pos.z;
            scale = 1.0f / distance;
            toPlayer.x *= scale;
            toPlayer.y *= scale;
            maxYaw = scale * 0.95f;
            step = scale * 0.05f;
            turn = GU_IsPointToLeft__H2Z4VEC4Z4VEC2_PCX01PCX11_b(&self->up, &toPlayer) ? step : -step;
            AddTo(&state->beamYaw, turn);
            minYaw = -maxYaw;
            state->beamYaw = *Clamp(&state->beamYaw, &minYaw, &maxYaw);
            VEC_ConstructRotYMat3__FP7MATRIX3f(&rot, state->beamYaw);
            VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(self, self, &rot);

            state->depthSpeed += 10000.0f * FRAME_TIME * FRAME_TIME;
            if (state->depthSpeed > 10000.0f * FRAME_TIME)
                state->depthSpeed = 10000.0f * FRAME_TIME;
            if (state->depth < idealDepth) {
                state->depth += state->depthSpeed;
                if (state->depth > idealDepth) {
                    state->depth = idealDepth;
                    state->depthSpeed = 0.0f;
                }
            } else {
                state->depth -= state->depthSpeed;
                if (state->depth < idealDepth) {
                    state->depth = idealDepth;
                    state->depthSpeed = 0.0f;
                }
            }

            self->timer += FRAME_TIME;
            if (self->timer >= 15.0f) {
                state->beamPhase = 5;
                self->timer = 0.0f;
            }
        }
    } else if (state->beamPhase == 5) {
        {
            VEC3 start;
            VEC3 end;
            VEC3 dir;
            Moby *radar;
            float fade;

            ZillaBot_GetMegaBeamStartPoint__FP4MobyP4VEC3(self, &start);
            Copy3(&end, &state->beamEnd);
            Sub3(&dir, &start, &end);
            radar = state->radar;
            fade = 1.0f;
            if (StepEase(&fade, &self->timer, EASE_STEP, 1.0f, 0.0f)) {
                self->timer = 0.0f;
                if (radar != 0) {
                    state->beamPhase = 6;
                    ZillaBotRadar_Charge__FP4Mobyf(radar, self->timer);
                    return 1;
                }
                if (state->unk_1A5 == 0)
                    func_L05_0D1C00(self, 1);
                else
                    func_L05_0D1C00(self, 8);
                return 1;
            }
            if (radar != 0)
                ZillaBotRadar_Charge__FP4Mobyf(radar, self->timer);
            AddScaled3(&start, &end, &dir, fade);
            ZillaBot_DrawMegaBeamLine__FP4VEC3T0b(&start, &end, 0);
            return 0;
        }
    } else if (state->beamPhase == 6) {
        {
            VEC3 start;
            VEC3 end;
            VEC3 dir;
            float grow;

            ZillaBotRadar_GetRadarPos__FP4MobyP4VEC3(state->radar, &start);
            ZillaBot_GetMegaBeamStartPoint__FP4MobyP4VEC3(self, &end);
            grow = 1.0f;
            if (StepEase(&grow, &self->timer, EASE_STEP, 0.0f, 1.0f)) {
                ZillaBot_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(self, 40.0f, 3, 3, &state->radar->pos, &state->radar->up, state->radar);
                return 1;
            }
            Sub3(&dir, &end, &start);
            AddScaled3(&end, &start, &dir, grow);
            ZillaBot_DrawMegaBeamLine__FP4VEC3T0b(&start, &end, 0);
            return 0;
        }
    }

    {
        VEC3 start;
        VEC3 end;
        VEC3 dir;
        CollSurfaceInfo info;
        float hitDistance;
        float range;

        ZillaBot_GetMegaBeamStartPoint__FP4MobyP4VEC3(self, &start);
        ZillaBot_GetCurMegaBeamEndPoint__FP4MobyP4VEC3(self, &end);
        Sub3(&dir, &end, &start);
        range = Normalize3(&dir);
        if (MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(&hitDistance, &info, &start, &dir, range, 0x68, 0, 0, 0)) {
            if (info.kind == 2) {
                Moby *hit = info.moby;

                if (hit->type->id == 0x345DA364) {
                    if (state->beamPhase == 4 && ZillaBotRadar_IsAimedAtBoss__FP4Moby(hit)) {
                        SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&D_L05_00336C88, &end, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
                        state->beamPhase = 5;
                        self->timer = 0.0f;
                        state->radar = hit;
                    }
                } else if (hit->type->unk_20 != 0 && hit->type->id != 0x6A1829C9) {
                    float damage = ATTACK_STAT(ENEMYSTATS_GetAttackDamage__FUiUiUib);
                    int type = ATTACK_STAT(ENEMYSTATS_GetAttackType__FUiUiUib);
                    int strength = ATTACK_STAT(ENEMYSTATS_GetAttackStrength__FUiUiUib);

                    MOBY_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC3T4T0(hit, damage, type, strength, &start, &dir, self);
                }
            }
            length *= hitDistance;
        } else {
            length *= range;
        }

        if ((unsigned char)RayHitsMoby(&start, &dir, length, g_pActivePlayer.player->moby)) {
            float damage = ATTACK_STAT(ENEMYSTATS_GetAttackDamage__FUiUiUib);
            int type = ATTACK_STAT(ENEMYSTATS_GetAttackType__FUiUiUib);
            int strength = ATTACK_STAT(ENEMYSTATS_GetAttackStrength__FUiUiUib);

            PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(damage, type, strength, &self->pos, &self->up, self, 0);
            if (state->unk_1A5 == 0)
                func_L05_0D1C00(self, 1);
            else
                func_L05_0D1C00(self, 8);
            return 1;
        }

        AddScaled3(&end, &start, &dir, length);
        ZillaBot_DrawMegaBeamLine__FP4VEC3T0b(&start, &end, __builtin_fabsf(end.y - D_L05_00238E38[state->arena]) <= 0.25f);
        Copy3(&state->beamEnd, &end);
    }
    return 0;
}
