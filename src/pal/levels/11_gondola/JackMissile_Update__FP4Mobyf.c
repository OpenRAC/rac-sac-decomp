/* JackMissile_Update__FP4Mobyf -- 1016 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves a missile of the Jack Of All Trades fight through its flight: it climbs
 * out of view, waits, drops on a point of the arena, sends out pulse rings
 * while its fuse burns and finally explodes in a shock wave.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct SoundHandle {
    unsigned int bank;
    unsigned int id;
} SoundHandle;

typedef struct JackMissileState {
    float pulseTimer; /* 0x00 */
    float waitTime;   /* 0x04 */
    struct Moby *target; /* 0x08 */
} JackMissileState;

typedef struct Moby {
    VEC3 left;              /* 0x00 */
    float pad_0C;
    VEC3 forward;           /* 0x10 */
    float pad_1C;
    VEC3 up;                /* 0x20 */
    float pad_2C;
    VEC3 pos;               /* 0x30 */
    float pad_3C;
    char pad_40[5];
    unsigned char mode;     /* 0x45 */
    char pad_46[0x12];
    JackMissileState *state; /* 0x58 */
    char pad_5C[8];
    int flags;              /* 0x64 */
    char pad_68[8];
    float timer;            /* 0x70 */
} Moby;

extern Moby *D_L11_00284EA0;
extern float D_L11_00284E9C;
extern char D_L11_003CC010[];
extern char D_L11_002C5B60[];
extern const SoundHandle D_L11_003C92E0;
extern const SoundHandle D_L11_003C92E8;
extern const SoundHandle D_L11_003C92F0;

extern void JackOfAllTrades_RandomPointInArenaAwayFromPosAndEdge__FP4MobyP4VEC3PC4VEC3f(Moby *jack, VEC3 *out, const VEC3 *pos, float edge);
extern void JackOfAllTrades_RandomAroundPlayer__FP4MobyP4VEC3ff(Moby *jack, VEC3 *out, float radius, float edge);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *up, VEC3 *left, const VEC3 *forward);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int op, void *m, float x, float y, float z);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SoundHandle *h, float vol, float pitch, int b, float dist, unsigned char c, int d);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float t);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SoundHandle *h, const VEC3 *pos, float volume, float pitch, int a, float b, float c, float d);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void ShockWave_Create__FP15ShockwaveTroupePC4VEC3fPC15ShockwaveParamsP4MobyPFP4MobyPC4VEC3f_v(void *troupe, const VEC3 *pos, float radius, const void *params, Moby *owner, void (*onHit)(Moby *, const VEC3 *, float));
extern void PulseRing_Create__FPC4VEC3fff(const VEC3 *pos, float start, float end, float speed);

static __inline__ void AddScaled(VEC3 *v, const VEC3 *dir, float scale)
{
    v->x += dir->x * scale;
    v->y += dir->y * scale;
    v->z += dir->z * scale;
}

static __inline__ void SetVec(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void SetAtHeight(VEC3 *out, const VEC3 *in, float height)
{
    out->x = in->x;
    out->z = in->z;
    out->y = height;
}

static __inline__ float Lerp(float from, float to, float t)
{
    return from + (to - from) * t;
}

void JackMissile_Update__FP4Mobyf(Moby *self, float dt)
{
    JackMissileState *state = self->state;
    VEC3 pos;

    switch (self->mode) {
    case 0:
        AddScaled(&self->pos, &self->up, 50.0f * (1.0f / 50.0f));
        if (self->pos.y >= 20.0f) {
            self->mode = 1;
            self->timer = state->waitTime + 25.0f;
            self->flags |= 0x20;
        }
        break;
    case 1:
        self->timer -= 1.0f;
        if (self->timer <= 0.0f) {
            self->mode = 2;
            self->flags &= ~0x20;
            if (state->target != 0) {
                JackOfAllTrades_RandomPointInArenaAwayFromPosAndEdge__FP4MobyP4VEC3PC4VEC3f(D_L11_00284EA0, &self->pos, &state->target->pos, 13.0f);
            } else {
                JackOfAllTrades_RandomAroundPlayer__FP4MobyP4VEC3ff(D_L11_00284EA0, &self->pos, 5.0f, 13.0f);
            }
            self->pos.y += 20.0f;
            SetVec(&self->up, 0.0f, -1.0f, 0.0f);
            VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(&self->left, &self->forward, &self->up);
            MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, self, 1.0f, 1.0f, 1.0f);
        }
        break;
    case 2:
        self->pos.y -= 50.0f * (1.0f / 50.0f);
        if (self->pos.y <= 1.15f) {
            self->pos.y = 1.15f;
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L11_003C92E0, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            self->flags &= ~0x800;
            self->mode = 3;
            self->timer = 100.0f;
            state->pulseTimer = 25.0f;
            MOBY_SnapMobyAnim__FP4MobyUif(self, 1, 0.0f);
        }
        break;
    case 3:
        self->timer -= 1.0f;
        if (self->timer <= 0.0f) {
            SetAtHeight(&pos, &self->pos, 0.3f);
            ShockWave_Create__FP15ShockwaveTroupePC4VEC3fPC15ShockwaveParamsP4MobyPFP4MobyPC4VEC3f_v(D_L11_003CC010, &pos, D_L11_00284E9C, D_L11_002C5B60, 0, 0);
            SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&D_L11_003C92F0, &self->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        } else if (self->timer >= 5.0f) {
            state->pulseTimer -= 1.0f;
            if (state->pulseTimer <= 0.0f) {
                float interval;

                MOBY_SnapMobyAnim__FP4MobyUif(self, 1, 0.0f);
                interval = Lerp(5.0f, 25.0f, self->timer / 100.0f);
                pos.x = self->pos.x;
                pos.z = self->pos.z;
                pos.y = 0.5f;
                PulseRing_Create__FPC4VEC3fff(&pos, 2.0f, 13.0f, interval);
                MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L11_003C92E8, 1.0f, 1.0f, 1, 1.0f, 0, 0);
                state->pulseTimer = interval;
            }
        }
        break;
    }
}
