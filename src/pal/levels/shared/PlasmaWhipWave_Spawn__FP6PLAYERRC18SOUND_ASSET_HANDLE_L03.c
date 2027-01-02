/* PlasmaWhipWave_Spawn__FP6PLAYERRC18SOUND_ASSET_HANDLE -- 304 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Creates the wave thrown by the plasma whip, facing the way the player does,
 * and starts its line and its sound. The direction is 1.2 times as long as the
 * player's, because there are only 25 frames in a second.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                             /* 0x00 */
    VEC4 forward;                           /* 0x10 */
    VEC4 up;                                /* 0x20 */
    VEC4 pos;                               /* 0x30 */
} MATRIX4;

typedef struct SOUND_ASSET_HANDLE {
    unsigned char c[8];
} SOUND_ASSET_HANDLE;

typedef struct WaveState {
    int unk_00;
    char line[0x60];                        /* 0x04, Line_Group */
    VEC3 points[10];                        /* 0x64 */
    int unk_DC;                             /* 0xDC */
    char pad_E0[0x80];
    int sound;                              /* 0x160 */
} WaveState;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    char pad_40[0x18];
    WaveState *state;                       /* 0x58 */
    char pad_5C[0x14];
    float timer;                            /* 0x70 */
} Moby;

typedef struct PLAYER {
    MATRIX4 matrix;                         /* 0x00 */
} PLAYER;

struct BendyLineParams;

extern int D_L03_00295EC0;
extern const struct BendyLineParams D_L03_002D7C00;

extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id,
    const MATRIX4 *matrix, int form);
extern unsigned int PlasmaWhipShared_GetLineColor__Fv(void);
extern void BendyLine_Start__FP10Line_GroupiPC4VEC3iPC15BendyLineParamsUi(void *line, int system,
    const VEC3 *points, int count, const struct BendyLineParams *params, unsigned int color);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby,
    const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int b, float dist,
    unsigned char c, int d);

static __inline__ void ScaleVec3(VEC3 *out, const VEC3 *in, float scale)
{
    out->x = in->x * scale;
    out->y = in->y * scale;
    out->z = in->z * scale;
}

Moby *PlasmaWhipWave_Spawn__FP6PLAYERRC18SOUND_ASSET_HANDLE(PLAYER *player,
    const SOUND_ASSET_HANDLE *sound)
{
    Moby *moby = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xCC268B6B, 0xCC268B6B, 0, 0);

    if (moby == 0) {
        return 0;
    } else {
        WaveState *state = moby->state;

        ScaleVec3((VEC3 *)&moby->matrix.up, (VEC3 *)&player->matrix.up, 30.0f * (1.0f / 25.0f));
        BendyLine_Start__FP10Line_GroupiPC4VEC3iPC15BendyLineParamsUi(state->line,
            D_L03_00295EC0, state->points, 10, &D_L03_002D7C00,
            PlasmaWhipShared_GetLineColor__Fv());
        moby->timer = 50.0f;
        state->unk_DC = 0;
        state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, sound,
            1.0f, 1.0f, 1, 1.0f, 0, 0);
        return moby;
    }
}
