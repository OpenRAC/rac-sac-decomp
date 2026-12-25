/* PostAnimCallback__11QwarkLaunchP4Moby -- 1264 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * In level 23, leaves smoke behind two points of a bone of the launched Qwark, against the way he
 * moves, and emits a second smoke trail at the same places while he rises.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;
typedef struct Moby Moby;

typedef struct GENPAR_SphereVolume {
    VEC3 center;                            /* 0x00 */
    float radius;                           /* 0x0C */
    float maxRadius;                        /* 0x10 */
    float radiusStep;                       /* 0x14 */
} GENPAR_SphereVolume;

typedef struct GENPAR_PointVolume {
    VEC3 center;                            /* 0x00 */
} GENPAR_PointVolume;

typedef struct GENPAR_SmokeTrailConfig GENPAR_SmokeTrailConfig;

typedef struct QWARK {
    char pad_000[0xAC];
    VEC3 velocity;                          /* 0x0AC */
} QWARK;

typedef struct QwarkStates {
    char pad_00[0x10];
    struct QWARK *player;                   /* 0x10 */
} QwarkStates;

typedef struct QwarkLaunch {
    int unk_00;
    QwarkStates *states;                    /* 0x04 */
} QwarkLaunch;

extern int G_levelId;
extern const VEC3 D_L11_002C6C90[2];
extern int D_L11_00285684;
extern int D_L11_00285688;
extern const GENPAR_SmokeTrailConfig D_L11_002855E0;
extern const GENPAR_SmokeTrailConfig D_L11_00285628;

extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(const Moby *moby, MATRIX4 *out, unsigned int bone, int flag,
    int t);
extern unsigned int fptoui(float x);
extern float sqrtf(float x);
extern void GENPAR_SmokeTrailEmit__FiPC23GENPAR_SmokeTrailConfigPC19GENPAR_SphereVolumeiff(int id,
    const GENPAR_SmokeTrailConfig *config, const GENPAR_SphereVolume *volume, int count, float t0, float t1);
extern void GENPAR_SmokeTrailEmit__FiPC23GENPAR_SmokeTrailConfigPC18GENPAR_PointVolumeiff(int id,
    const GENPAR_SmokeTrailConfig *config, const GENPAR_PointVolume *volume, int count, float t0, float t1);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Negate(VEC3 *out, const VEC3 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

static __inline__ float Normalize(VEC3 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

    if (lengthSq < 9.5367431640625e-07f) {
        return 0.0f;
    }
    length = sqrtf(lengthSq);
    scale = 1.0f / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
    return length;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *base, const VEC3 *dir, float t)
{
    out->x = base->x + dir->x * t;
    out->y = base->y + dir->y * t;
    out->z = base->z + dir->z * t;
}

static __inline__ void TransformPoint(VEC3 *out, const MATRIX4 *m, const VEC3 *v)
{
    AddScaled(out, (const VEC3 *)&m->row[3], (const VEC3 *)&m->row[0], v->x);
    AddScaled(out, out, (const VEC3 *)&m->row[1], v->y);
    AddScaled(out, out, (const VEC3 *)&m->row[2], v->z);
}

void PostAnimCallback__11QwarkLaunchP4Moby(QwarkLaunch *self, Moby *moby)
{
    QWARK *player = self->states->player;

    if (G_levelId == 23) {
        MATRIX4 bone;
        VEC3 dir;
        VEC3 left;
        VEC3 right;
        GENPAR_SphereVolume leftVolume;
        GENPAR_SphereVolume rightVolume;
        GENPAR_PointVolume point;
        float length;
        unsigned int count;
        unsigned int i;

        MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(moby, &bone, 9, 1, 0);
        Negate(&dir, &player->velocity);
        length = Normalize(&dir);
        TransformPoint(&left, &bone, &D_L11_002C6C90[0]);
        TransformPoint(&right, &bone, &D_L11_002C6C90[1]);
        count = fptoui(length * 2.0f * (1.0f / 0.3f));
        leftVolume.radius = 0.0f;
        leftVolume.maxRadius = 0.5f;
        rightVolume.radius = 0.0f;
        rightVolume.maxRadius = 0.5f;
        for (i = 0; i < count; i++) {
            AddScaled(&leftVolume.center, &left, &dir, (i + 1) * 0.3f);
            leftVolume.radiusStep = (leftVolume.maxRadius - leftVolume.radius) * (1.0f / 2147483648.0f);
            GENPAR_SmokeTrailEmit__FiPC23GENPAR_SmokeTrailConfigPC19GENPAR_SphereVolumeiff(D_L11_00285684,
                &D_L11_002855E0, &leftVolume, 1, 0.0f, 0.0f);
            AddScaled(&rightVolume.center, &right, &dir, (i + 1) * 0.3f);
            rightVolume.radiusStep = (rightVolume.maxRadius - rightVolume.radius) * (1.0f / 2147483648.0f);
            GENPAR_SmokeTrailEmit__FiPC23GENPAR_SmokeTrailConfigPC19GENPAR_SphereVolumeiff(D_L11_00285684,
                &D_L11_002855E0, &rightVolume, 1, 0.0f, 0.0f);
            if (player->velocity.y > 0.0f) {
                CopyVec3(&point.center, &leftVolume.center);
                GENPAR_SmokeTrailEmit__FiPC23GENPAR_SmokeTrailConfigPC18GENPAR_PointVolumeiff(D_L11_00285688,
                    &D_L11_00285628, &point, 1, 0.0f, 0.0f);
                CopyVec3(&point.center, &rightVolume.center);
                GENPAR_SmokeTrailEmit__FiPC23GENPAR_SmokeTrailConfigPC18GENPAR_PointVolumeiff(D_L11_00285688,
                    &D_L11_00285628, &point, 1, 0.0f, 0.0f);
            }
        }
    }
}
