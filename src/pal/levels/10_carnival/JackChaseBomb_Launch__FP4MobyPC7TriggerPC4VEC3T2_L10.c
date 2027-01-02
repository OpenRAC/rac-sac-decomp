/* JackChaseBomb_Launch__FP4MobyPC7TriggerPC4VEC3T2 -- 412 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Creates a bomb at a position, facing the given direction, gives it a random
 * spin and plays the launch sound.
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
    char pad_46[0x12];
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct ChaseBombState {
    char pad_00[0x18];
    Moby *owner;                    /* 0x18 */
    const struct Trigger *trigger;  /* 0x1C */
    VEC3 direction;                 /* 0x20 */
    char pad_2C[0x24];
    float spinSpeed;                /* 0x50 */
} ChaseBombState;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

extern SOUND_ASSET_HANDLE D_L10_003B1CA0;
extern const MATRIX4 g_identityMatrix;
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *matrix,
                                                int n);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *up, VEC3 *left, const VEC3 *forward);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int op, MATRIX4 *matrix, float x, float y,
                                                              float z);
extern int rand(void);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
    const SOUND_ASSET_HANDLE *sound, const VEC3 *position, float volume, float pitch, int a, float b,
    float c, float d);

/* Random value between two bounds. */
static __inline__ float RandomRange(float min, float max)
{
    float range = max - min;

    return min + (float)rand() * 4.6566129e-10f * range;
}

static __inline__ void ScaleMatrix(MATRIX4 *matrix, float scale)
{
    MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, matrix, scale, scale, scale);
}

static __inline__ void CopyVector(VEC3 *to, const VEC3 *from)
{
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
}

static __inline__ void ScaleVector(VEC3 *to, const VEC3 *from, float scale)
{
    to->x = from->x * scale;
    to->y = from->y * scale;
    to->z = from->z * scale;
}

void JackChaseBomb_Launch__FP4MobyPC7TriggerPC4VEC3T2(Moby *owner, const struct Trigger *trigger,
                                                      const VEC3 *position, const VEC3 *direction)
{
    Moby *bomb = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x785CB7A1, 0x785CB7A1, &g_identityMatrix, 0);
    ChaseBombState *state;

    if (bomb == 0)
        return;
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3((VEC3 *)&bomb->matrix.row[0], (VEC3 *)&bomb->matrix.row[1],
                                       direction);
    CopyVector((VEC3 *)&bomb->matrix.row[2], direction);
    CopyVector((VEC3 *)&bomb->matrix.row[3], position);
    ScaleMatrix(&bomb->matrix, 1.2f);
    bomb->mode = 0;
    state = bomb->state;
    state->spinSpeed = RandomRange(6.2831855f * (1.0f / 50.0f), 18.849556f * (1.0f / 50.0f));
    ScaleVector(&state->direction, direction, 60.0f * (1.0f / 50.0f));
    state->owner = owner;
    state->trigger = trigger;
    SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&D_L10_003B1CA0, position, 1.0f, 1.0f,
                                                                    1, 1.0f, 1.0f, 1.0f);
}
