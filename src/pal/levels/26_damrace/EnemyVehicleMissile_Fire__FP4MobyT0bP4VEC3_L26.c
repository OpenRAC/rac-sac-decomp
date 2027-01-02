/* EnemyVehicleMissile_Fire__FP4MobyT0bP4VEC3 -- 168 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Launches a missile of an enemy vehicle at a target, with an optional offset to aim at,
 * and starts its flight sound.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct SoundHandle { unsigned int data[2]; } SoundHandle;

typedef struct MissileVars {
    struct Moby *target;        /* 0x00 */
    char pad_04[0x10];
    unsigned char unk_14;       /* 0x14 */
    VEC3 offset;                /* 0x18 */
    int sound;                  /* 0x24 */
} MissileVars;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char state;        /* 0x45 */
    char pad_46[0x12];
    MissileVars *vars;          /* 0x58 */
    char pad_5C[0x14];
    float timer;                /* 0x70 */
} Moby;

extern SoundHandle g_l09rSoundHandle[];
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SoundHandle *sound, float volume, float pitch, int b, float distance, unsigned char c, int d);

static __inline__ SoundHandle *Sound(int i)
{
    return &g_l09rSoundHandle[i];
}

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Clear(VEC3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

void EnemyVehicleMissile_Fire__FP4MobyT0bP4VEC3(Moby *moby, Moby *target, int unk_14, const VEC3 *offset)
{
    MissileVars *vars = moby->vars;

    vars->target = target;
    vars->unk_14 = unk_14;
    if (offset != 0)
        Copy(&vars->offset, offset);
    else
        Clear(&vars->offset);
    moby->state = 1;
    moby->timer = 100.0f;
    vars->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, Sound(22), 1.0f, 1.0f, 1, 1.0f, 0, 0);
}
