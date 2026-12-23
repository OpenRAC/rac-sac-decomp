/* CactusPirateBigShot_Fire__FPC7MATRIX4P4MobyUi -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a shot at the given matrix, records its owner and target and plays
 * the firing sound.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct MATRIX4 MATRIX4;
typedef struct MobyType MobyType;
typedef struct Moby Moby;

typedef struct ShotState {
    char pad_00[8];
    Moby *owner;         /* 0x08 */
    char pad_0C[8];
    unsigned int target; /* 0x14 */
} ShotState;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;         /* 0x30 */
    char pad_3C[0x1C];
    ShotState *state; /* 0x58 */
};

typedef struct SoundHandle {
    unsigned int id;
    unsigned int bank;
} SoundHandle;

extern MobyType *D_L27_0020B66C;
extern SoundHandle D_L27_00340F78;

extern Moby *MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(const MobyType *type, unsigned int uid, const MATRIX4 *mtx, unsigned int flags, void *data);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SoundHandle *h, const VEC3 *pos, float volume, float pitch, int a, float b, float c, float d);

void CactusPirateBigShot_Fire__FPC7MATRIX4P4MobyUi(const MATRIX4 *mtx, Moby *owner, unsigned int target)
{
    Moby *shot = MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(D_L27_0020B66C, 0x83A60425, mtx, 0xFF, 0);

    if (shot != 0) {
        ShotState *state = shot->state;

        state->owner = owner;
        state->target = target;
        SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&D_L27_00340F78, &shot->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    }
}
