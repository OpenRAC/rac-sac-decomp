/* Punch_Damage__FP6PLAYERPC4VEC4PP4MobyPiff18MobyDamageStrengthPC16AudioEventParams -- 1068 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Hits every moby that the sphere of a punch touches and that is not yet in the
 * list of struck mobys, and adds it to the list, which holds eight. A punch that
 * reaches nothing but breakable objects shows a punch card. The result of the
 * test is set to zero twice on the way through a collision mesh, and the w
 * component of the blow's direction is stored and never read here.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct CollisionInfo {
    unsigned char count;                    /* 0x00 */
    void *prims;                            /* 0x04 */
} CollisionInfo;

typedef struct CollisionMesh CollisionMesh;

typedef struct MobyForm {
    char pad_00[0x10];
    CollisionInfo *collision;               /* 0x10 */
    CollisionMesh *mesh;                    /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

struct Moby;

typedef int (*HitFn)(struct Moby *moby, float damage, int type, int strength, const VEC4 *pos, const VEC4 *direction, struct Moby *source);

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                        /* 0x04 */
    char pad_08[0x18];
    HitFn hit;                              /* 0x20 */
    char pad_24[0x27];
    unsigned char category;                 /* 0x4B */
} MobyType;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[4];
    MobyType *type;                         /* 0x40 */
    unsigned char form;                     /* 0x44 */
    char pad_45[0x1F];
    unsigned int flags;                     /* 0x64 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                             /* 0x260 */
} PLAYER;

typedef struct AudioEventParams {
    float unk_00;
    float unk_04;
    float unk_08;
    float unk_0C;
    unsigned int unk_10;
    unsigned char unk_14;
} AudioEventParams;

typedef struct PackedSurfaceInfo { int unk_00[4]; } PackedSurfaceInfo;

typedef struct GridResult {
    int unk_00;
    Moby *moby;                             /* 0x04 */
} GridResult;

typedef struct WorldGrid { char pad_00[0x68]; } WorldGrid;
typedef struct SOUND_ASSET_HANDLE { int unk_00; } SOUND_ASSET_HANDLE;

extern GridResult **g_dynaGridResults;
extern WorldGrid G_dynaGrid[2];
extern const SOUND_ASSET_HANDLE D_L01_003B0EE8[];
extern int WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(GridResult **results, WorldGrid *grid, const float *min, const float *max, int flags, int unused);
extern int MOBYCOLL_TestSphereWithPrims__FPC4VEC3fPC12MobyCollPrimiPC7MATRIX4(const VEC4 *pos, float radius, const void *prims, int count, const Moby *matrix);
extern int COL_IntersectSphereWithMesh__FPfP4VEC3T1P17PackedSurfaceInfoPC4VEC3fPC13CollisionMeshPC7MATRIX4i(float *distance, VEC4 *point, VEC4 *normal, PackedSurfaceInfo *surface, const VEC4 *pos, float radius, const CollisionMesh *mesh, const Moby *matrix, int flags);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SOUND_ASSET_HANDLE *sound, const VEC4 *pos, float volume, float pitch, int loop, float a, float b, float c);
extern void PunchCard_Show__FPC4VEC3(const VEC4 *pos);
extern void AudioEvent_Create__FffffPC4VEC3Uib(float a, float b, float c, float d, const VEC4 *pos, unsigned int e, unsigned char f);
extern float sqrtf(float x);

static __inline__ GridResult **Gather(const float *min, const float *max, int flags, int unused)
{
    GridResult **cursor = g_dynaGridResults;
    WorldGrid *grid = G_dynaGrid;

    do {
        cursor += WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(cursor, grid, min, max, flags, unused);
        grid++;
    } while (grid < G_dynaGrid + 2);
    return cursor;
}

/* Finds the mobys in the box around a sphere. */
static __inline__ GridResult **GatherAround(const VEC4 *pos, float radius, int flags, int unused)
{
    float min[4];
    float max[4];

    min[0] = pos->x - radius;
    min[1] = pos->y - radius;
    min[2] = pos->z - radius;
    max[0] = pos->x + radius;
    max[1] = pos->y + radius;
    max[2] = pos->z + radius;
    return Gather(min, max, flags, unused);
}

static __inline__ void NormalizeXZ(VEC4 *v)
{
    float scale = v->x * v->x + v->z * v->z;

    if (!(scale < 1.0f / 1048576.0f)) {
        scale = 1.0f / sqrtf(scale);

        v->x = scale * v->x;
        v->z = scale * v->z;
    }
}

void Punch_Damage__FP6PLAYERPC4VEC4PP4MobyPiff18MobyDamageStrengthPC16AudioEventParams(PLAYER *player, const VEC4 *pos, Moby **struck, int *numStruck, float damage, float radius, int strength, const AudioEventParams *audio)
{
    GridResult **result;
    GridResult **end;
    int numResults;
    int first;
    int count;
    int onlyBreakables;
    int i;

    end = GatherAround(pos, radius, 0x69, 1);
    onlyBreakables = 1;
    numResults = end - g_dynaGridResults;
    result = g_dynaGridResults;
    first = *numStruck;
    count = first;
    for (end = result + numResults; result != end; result++) {
        Moby *moby = (*result)->moby;
        const MobyType *type = moby->type;
        const CollisionMesh *mesh;
        const CollisionInfo *collision;
        int touches;
        int k;

        if (type->category == 1 && (moby->flags & 9) != 1) {
            continue;
        }
        if (type->forms == 0 || type->hit == 0) {
            continue;
        }
        if (type->category != 1 && type->category != 5 && type->category != 4 && type->category != 2) {
            continue;
        }
        if (moby == player->moby) {
            continue;
        }
        for (k = 0; k < first; k++) {
            if (struck[k] == moby) {
                goto next;
            }
        }
        if (moby->type->category != 1) {
            onlyBreakables = 0;
        }
        collision = moby->type->forms[moby->form].collision;
        mesh = moby->type->forms[moby->form].mesh;
        touches = 0;
        if (collision != 0) {
            if ((unsigned char)MOBYCOLL_TestSphereWithPrims__FPC4VEC3fPC12MobyCollPrimiPC7MATRIX4(pos, radius, collision->prims, collision->count, moby)) {
                touches = 1;
            }
        } else if (mesh != 0) {
            VEC4 point;
            VEC4 normal;
            PackedSurfaceInfo surface;
            float distance;
            int hit = COL_IntersectSphereWithMesh__FPfP4VEC3T1P17PackedSurfaceInfoPC4VEC3fPC13CollisionMeshPC7MATRIX4i(&distance, &point, &normal, &surface, pos, radius, mesh, moby, 0);

            touches = 0;
            if (hit) {
                touches = 1;
            }
        }
        if (touches) {
            struck[count] = moby;
            count++;
            if (count >= 8) {
                break;
            }
        }
    next:
        ;
    }
    *numStruck = count;
    if (first < count && onlyBreakables) {
        SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(D_L01_003B0EE8, pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
        PunchCard_Show__FPC4VEC3(pos);
    }
    for (i = first; i < count; i++) {
        Moby *moby = struck[i];
        VEC4 direction;

        direction.y = 0.0f;
        direction.w = 1.0f;
        direction.x = moby->pos.x - player->moby->pos.x;
        direction.z = moby->pos.z - player->moby->pos.z;
        NormalizeXZ(&direction);
        moby->type->hit(moby, damage, 2, strength, pos, &direction, player->moby);
    }
    if (count != 0 && audio != 0) {
        AudioEvent_Create__FffffPC4VEC3Uib(audio->unk_00, audio->unk_04, audio->unk_08, audio->unk_0C, pos, audio->unk_10, audio->unk_14);
    }
}
