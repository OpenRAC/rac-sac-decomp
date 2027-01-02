/* SnowmobileMine_Create__FP4MobyPC4VEC3 -- 500 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Drops a mine at the given position: sets it on the ground below, aligns it
 * with the slope, and starts its sound on the snowboard level.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

struct MATRIX4;

typedef struct CollSurfaceInfo {
    VEC3 normal;                            /* 0x00 */
    char pad_0C[0x14];
} CollSurfaceInfo;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;                   /* 0x00 */
    unsigned int word_04;                   /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct SnowmobileMineState {
    struct Moby *owner;                     /* 0x00 */
    int sound;                              /* 0x04 */
} SnowmobileMineState;

typedef struct Moby {
    VEC3 left;                              /* 0x00 */
    float pad_0C;
    VEC3 up;                                /* 0x10 */
    float pad_1C;
    VEC3 forward;                           /* 0x20 */
    float pad_2C;
    VEC3 pos;                               /* 0x30 */
    char pad_3C[0x1C];
    SnowmobileMineState *state;             /* 0x58 */
    char pad_5C[0x10];
    unsigned int color;                     /* 0x6C */
    float timer;                            /* 0x70 */
} Moby;

extern float D_L08_0024E844;
typedef struct LevelId {
    int value;                              /* 0x00 */
} LevelId;

extern LevelId G_levelId;
extern int G_invalidSoundHandle;

extern int VehicleSection_GetCollisionPos__FP4VEC3PC4VEC3PiPP4Moby(VEC3 *out, const VEC3 *pos, int *group, Moby **section);
extern int MOBYCOLL_CollideDownRayWithWorldGroupMask__FPfP15CollSurfaceInfoPC4VEC3fiiUi(float *distance, CollSurfaceInfo *info, const VEC3 *start, float length, int mask, int flags, unsigned int groups);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const struct MATRIX4 *matrix, int mode);
extern void VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3(VEC3 *left, VEC3 *forward, const VEC3 *up);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int op, void *matrix, float x, float y, float z);
extern void VehicleSection_RegisterDynamicMoby__FP4Moby(Moby *moby);
extern const SOUND_ASSET_HANDLE *Snowmobile_GetSound__F15SnowmobileSound(int sound);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *handle, float volume, float pitch, int b, float distance, unsigned char c, int d);

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Scale(void *matrix, float scale)
{
    MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, matrix, scale, scale, scale);
}

void SnowmobileMine_Create__FP4MobyPC4VEC3(Moby *owner, const VEC3 *pos)
{
    CollSurfaceInfo info;
    VEC3 start;
    VEC3 normal;
    VEC3 collisionPos;
    int group;
    unsigned char hit;
    float distance;
    Moby *mine;

    start.x = pos->x;
    start.y = pos->y + 1.0f;
    start.z = pos->z;
    VehicleSection_GetCollisionPos__FP4VEC3PC4VEC3PiPP4Moby(&collisionPos, pos, &group, 0);
    hit = MOBYCOLL_CollideDownRayWithWorldGroupMask__FPfP15CollSurfaceInfoPC4VEC3fiiUi(&distance, &info, &start, start.y - D_L08_0024E844, 0x38, 0, 1 << group);
    if (!hit) {
        distance = 1.0f;
        normal.x = 0.0f;
        normal.y = 1.0f;
        normal.z = 0.0f;
    } else {
        CopyVector(&normal, &info.normal);
    }
    mine = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x987CA355, 0x987CA355, 0, 0);
    if (mine != 0) {
        SnowmobileMineState *state;

        CopyVector(&mine->pos, pos);
        mine->pos.y += 1.0f - distance;
        VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3(&mine->left, &mine->forward, &normal);
        CopyVector(&mine->up, &normal);
        Scale(mine, 2.0f);
        VehicleSection_RegisterDynamicMoby__FP4Moby(mine);
        state = mine->state;
        mine->timer = 250.0f;
        state->owner = owner;
        mine->color = 0xFF0000FF;
        if (G_levelId.value == 8) {
            state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(mine, Snowmobile_GetSound__F15SnowmobileSound(4), 1.0f, 1.0f, 1, 1.0f, 0, 0);
        } else {
            state->sound = G_invalidSoundHandle;
        }
    }
}
