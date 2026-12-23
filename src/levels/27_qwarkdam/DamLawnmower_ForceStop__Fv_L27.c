/* DamLawnmower_ForceStop__Fv -- 852 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys the active lawnmower: spawns its shrapnel, explosion and smoke,
 * returns control to the player, stops the mower's sounds and hides it.
 */
typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct {
    VEC4 row[3];                /* 0x00 */
    VEC4 pos;                   /* 0x30 */
} MATRIX4;

typedef struct {
    char pad_00[0x40];
    unsigned int sounds[3];     /* 0x40 */
} LawnmowerData;

typedef struct {
    MATRIX4 matrix;             /* 0x00 */
    char pad_40[5];
    unsigned char active;       /* 0x45 */
    char pad_46[0x12];
    LawnmowerData *data;        /* 0x58 */
    char pad_5C[8];
    unsigned int flags;         /* 0x64 */
    char pad_68[0xC];
    unsigned short modeBits;    /* 0x74 */
} Moby;

typedef struct {
    char pad_000[0x260];
    Moby *moby;                 /* 0x260 */
} PLAYER;

typedef struct {
    float width;
    float length;
} SmokeExtents;

typedef struct {
    int id[2];
} SoundHandle;

extern PLAYER *g_pActivePlayer;
extern const VEC3 g_zeroVec3;
extern int G_invalidSoundHandle;
extern Moby *D_L27_0020B744;
extern int D_L27_0020B754;
extern char D_L27_0020B880[];
extern const SmokeExtents D_L27_00242868;
extern SoundHandle D_L27_00340FB0;

extern int rand(void);
extern int DamLawnmower_IsActive__Fv(void);
extern void ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui(const MATRIX4 *m, unsigned int id);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id, const void *pos);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern void GCP_EndCodeControlled__FP6PLAYER(PLAYER *player);
extern void GENPAR_UVColorRotVelGravEmit__FiPC30GENPAR_UVColorRotVelGravConfigPC18GENPAR_PointVolumePC4VEC3iff(int system, const void *config, const VEC3 *volume, const VEC3 *velocity, int count, float a, float b);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop_flag);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SoundHandle *h, const VEC3 *pos, float volume, float pitch, int a, float b, float c, float d);

static __inline__ float RandRange(float min, float max)
{
    float range = max - min;

    return min + range * (rand() * 4.65661287e-10f);
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *base, const VEC4 *dir, float scale)
{
    out->x = base->x + dir->x * scale;
    out->y = base->y + dir->y * scale;
    out->z = base->z + dir->z * scale;
}

static __inline__ void TransformPoint(VEC3 *out, const MATRIX4 *m, const VEC3 *p)
{
    AddScaled(out, (const VEC3 *)&m->pos, &m->row[0], p->x);
    AddScaled(out, out, &m->row[1], p->y);
    AddScaled(out, out, &m->row[2], p->z);
}

static __inline__ void StopSound(unsigned int *handle)
{
    if (SOUND_IsHandleValid__FUi(*handle)) {
        SOUND_StopPositionalSound__FUib(*handle, 0);
        *handle = G_invalidSoundHandle;
    }
}

void DamLawnmower_ForceStop__Fv(void)
{
    Moby *mower;
    LawnmowerData *data;
    PLAYER *player;
    unsigned int i;

    if (DamLawnmower_IsActive__Fv()) {
        mower = D_L27_0020B744;
        if (mower != 0) {
            VEC3 pos;
            VEC3 velocity;
            VEC3 offset;

            player = g_pActivePlayer;
            data = mower->data;
            ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui(&mower->matrix, 0xEA34FDD5);
            FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0x24, &mower->matrix.pos);
            CONTROLLER_SetActiveContext__FUi(2);
            GCP_EndCodeControlled__FP6PLAYER(g_pActivePlayer);
            velocity.x = g_zeroVec3.x;
            velocity.y = g_zeroVec3.y;
            velocity.z = g_zeroVec3.z;
            for (i = 0; i < 10; i++) {
                offset.x = RandRange(-D_L27_00242868.width, D_L27_00242868.width);
                offset.y = RandRange(1.0f, 3.0f);
                offset.z = RandRange(-D_L27_00242868.length, D_L27_00242868.length);
                TransformPoint(&pos, &player->moby->matrix, &offset);
                GENPAR_UVColorRotVelGravEmit__FiPC30GENPAR_UVColorRotVelGravConfigPC18GENPAR_PointVolumePC4VEC3iff(
                    D_L27_0020B754, D_L27_0020B880, &pos, &velocity, 1, 0.0f, 0.0f);
            }
            StopSound(&data->sounds[0]);
            StopSound(&data->sounds[1]);
            StopSound(&data->sounds[2]);
            SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
                &D_L27_00340FB0, 0, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
            mower->active = 0;
            mower->flags |= 0x30;
            g_pActivePlayer->moby->modeBits &= ~2;
        }
    }
}
