/* ZillaBotMissile_Launch__FP7MATRIX4Ui -- 228 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates one missile of a salvo, plays its launch sound and enters it in
 * the salvo; the first missile starts the salvo anew.
 */

typedef struct MobyType MobyType;
typedef struct MATRIX4 MATRIX4;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MissileState {
    char pad_00[0x0C];
    unsigned int sound;     /* 0x0C */
} MissileState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;               /* 0x30 */
    char pad_3C[0x1C];
    MissileState *state;    /* 0x58 */
} Moby;

typedef struct MissileSalvo {
    float unk_00;           /* 0x00 */
    int unk_04;             /* 0x04 */
    Moby *missiles[6];      /* 0x08 */
    unsigned char unk_20;   /* 0x20 */
    unsigned char unk_21;   /* 0x21 */
} MissileSalvo;

extern const MobyType *D_L05_0020380C;
extern MissileSalvo D_L05_003378D0;
extern Moby *MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(const MobyType *type, unsigned int uid, const MATRIX4 *mtx, unsigned int flags, void *data);
extern unsigned int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const VEC3 *pos, float volume, float pitch, int flag, float a, float b, float c);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);

Moby *ZillaBotMissile_Launch__FP7MATRIX4Ui(MATRIX4 *mtx, unsigned int index)
{
    Moby *missile = MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(D_L05_0020380C, 0x108B3918, mtx, 0xFF, 0);

    if (missile != 0) {
        MissileState *state = missile->state;

        if (index == 0) {
            D_L05_003378D0.unk_00 = 1.0f;
            D_L05_003378D0.unk_04 = 0;
            D_L05_003378D0.unk_20 = 1;
            D_L05_003378D0.unk_21 = 0;
        }
        state->sound = SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0xDE9FDF43, 0x1EC595FF, &missile->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
        SOUND_IsHandleValid__FUi(state->sound);
        D_L05_003378D0.missiles[index] = missile;
    }
    return missile;
}
