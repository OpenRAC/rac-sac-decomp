/* AmoeboidDummy_Update__FP4Mobyf -- 256 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the dummy amoeboid along its path and bursts it at the end.
 */

typedef struct VEC3 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
    float w;                                /* 0x0C */
} VEC4;

typedef struct SoundHandle {
    unsigned int bank;                      /* 0x00 */
    unsigned int id;                        /* 0x04 */
} SoundHandle;

typedef struct Moby {
    VEC4 right;                             /* 0x00 */
    VEC4 forward;                           /* 0x10 */
    VEC4 up;                                /* 0x20 */
    VEC4 pos;                               /* 0x30 */
    char pad_40[5];
    unsigned char mode;                     /* 0x45 */
    char pad_46[0xE];
    struct DummyParams *params;             /* 0x54 */
    struct DummyState *state;               /* 0x58 */
} Moby;

typedef struct DummyParams {
    void *curve;                            /* 0x00 */
} DummyParams;

typedef struct DummyState {
    char pad_00[0x34];
    char follow[0x10];                      /* 0x34 */
} DummyState;

extern char D_L16_002B71C8[];
extern char D_L16_002B71D8[];
extern SoundHandle D_L16_003B7518;
extern int PathFollow_Update__FP10PathFollowP7MATRIX4PC5CurvePC16PathFollowParamsf(void *follow, void *mtx, const void *curve, const void *params, float speed);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id, void *pos);
extern void GooSplash_Spawn__FP7MATRIX4PC15GooSplashConfig(void *mtx, void *config);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SoundHandle *h, float vol, float pitch, int b, float dist, unsigned char c, int d);
extern void MOBY_DestroyMoby__FP4MobybN21(struct Moby *moby, int flag1, int flag2, int flag3);

static __inline__ void AddScaled(VEC3 *out, const VEC4 *base, const VEC4 *dir, float scale)
{
    out->x = base->x + dir->x * scale;
    out->y = base->y + dir->y * scale;
    out->z = base->z + dir->z * scale;
}

void AmoeboidDummy_Update__FP4Mobyf(Moby *self, float dt)
{
    DummyParams *params = self->params;
    DummyState *state = self->state;

    if (self->mode == 2) {
        if (PathFollow_Update__FP10PathFollowP7MATRIX4PC5CurvePC16PathFollowParamsf(state->follow, self, params->curve, D_L16_002B71C8, 0.0f)) {
            VEC3 pos;

            AddScaled(&pos, &self->pos, &self->forward, 0.4f);
            FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(22, &pos);
            GooSplash_Spawn__FP7MATRIX4PC15GooSplashConfig(self, D_L16_002B71D8);
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L16_003B7518, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }
    }
}
