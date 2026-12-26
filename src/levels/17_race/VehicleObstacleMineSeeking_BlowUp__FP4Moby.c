/* VehicleObstacleMineSeeking_BlowUp__FP4Moby -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blows the mine up: plays its two explosion sounds, flags the object and
 * starts the explosion at the mine's position.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct SOUND_ASSET_HANDLE {
    int data[2];
} SOUND_ASSET_HANDLE;

typedef struct MineVars {
    VEC3 pos; /* 0x00 */
} MineVars;

typedef struct Moby {
    char pad_00[0x58];
    MineVars *vars; /* 0x58 */
    char pad_5C[8];
    unsigned int flags; /* 0x64 */
} Moby;

extern SOUND_ASSET_HANDLE g_l06rSoundHandle[];
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SOUND_ASSET_HANDLE *h, const VEC3 *pos, float volume, float pitch, int a, float b, float c, float d);
extern void VehicleObstacleMineShared_ExplosionStart__FP4MobyPC4VEC3(Moby *moby, const VEC3 *pos);

static __inline__ SOUND_ASSET_HANDLE *Sound(int i)
{
    return &g_l06rSoundHandle[i];
}

void VehicleObstacleMineSeeking_BlowUp__FP4Moby(Moby *self)
{
    MineVars *vars = self->vars;

    SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(Sound(22), &vars->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(Sound(17), &vars->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    self->flags |= 8;
    VehicleObstacleMineShared_ExplosionStart__FP4MobyPC4VEC3(self, &vars->pos);
}
