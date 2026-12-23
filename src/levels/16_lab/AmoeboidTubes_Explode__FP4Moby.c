/* AmoeboidTubes_Explode__FP4Moby -- 1164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shatters the tubes with a column of goo splashes, buds the amoeboids held
 * inside around them, alerts the parent and destroys the tubes.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right; /* 0x00 */
    VEC4 up; /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos; /* 0x30 */
} MATRIX4;

typedef struct TubesForm {
    char pad_00[0x20];
    unsigned int shrapnelId; /* 0x20 */
    char pad_24[0x10];
} TubesForm;

typedef struct MobyType {
    char pad_00[0x4];
    TubesForm *forms; /* 0x04 */
} MobyType;

typedef struct ChildSlot {
    struct Moby *moby; /* 0x00 */
    char pad_04[0x1C];
} ChildSlot;

typedef struct SpawnerState {
    ChildSlot children[12]; /* 0x00 */
} SpawnerState;

typedef struct Navigate {
    char pad_00[0x34];
} Navigate;

typedef struct TubesParams {
    Navigate navigate; /* 0x00 */
    struct Moby *spawner; /* 0x34 */
    struct Moby *alert; /* 0x38 */
    unsigned int budCount; /* 0x3C */
    unsigned char unk_40; /* 0x40 */
    unsigned char unk_41; /* 0x41 */
} TubesParams;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    MobyType *type; /* 0x40 */
    unsigned char form; /* 0x44 */
    char pad_45[0xF];
    void *params; /* 0x54 */
    void *state; /* 0x58 */
} Moby;

struct SOUND_ASSET_HANDLE;
struct GooSplashConfig;

extern const struct SOUND_ASSET_HANDLE D_L16_003B7540;
extern const struct GooSplashConfig D_L16_002B7500;
extern const struct GooSplashConfig D_L16_002B74E8;
extern const VEC3 D_L16_002B74D8;

extern int rand(void);
extern float sqrtf(float x);
extern void ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui(const MATRIX4 *m, unsigned int id);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const struct SOUND_ASSET_HANDLE *sound, float volume, float pitch, int b, float distance, unsigned char c, int d);
extern void GooSplash_Spawn__FP7MATRIX4PC15GooSplashConfig(MATRIX4 *m, const struct GooSplashConfig *config);
extern Moby *AmoeboidSmall_Bud__FP4MobyPC4VEC3T1P8NavigateT0N20bT7UiT7(Moby *moby, const VEC3 *start, const VEC3 *end, Navigate *navigate, Moby *spawner, Moby *alert, Moby *other, int unk_41, int unk_40, unsigned int maxChildren, int b);
extern void AmoeboidSmall_AddController__FP4Moby(Moby *moby);
extern const VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern void Alert_SetAlerted__FP4MobyPC4VEC3(Moby *moby, const VEC3 *point);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    out->forward.x = in->forward.x;
    out->forward.y = in->forward.y;
    out->forward.z = in->forward.z;
    out->forward.w = in->forward.w;
    out->right.x = in->right.x;
    out->right.y = in->right.y;
    out->right.z = in->right.z;
    out->right.w = in->right.w;
    out->up.x = in->up.x;
    out->up.y = in->up.y;
    out->up.z = in->up.z;
    out->up.w = in->up.w;
    out->pos.x = in->pos.x;
    out->pos.y = in->pos.y;
    out->pos.z = in->pos.z;
    out->pos.w = in->pos.w;
}

static __inline__ float RandomRange(float min, float max)
{
    return (float)rand() * (1.0f / 2147483648.0f) * (max - min) + min;
}

static __inline__ void SetHorizontal(VEC3 *v, float x, float z)
{
    v->x = x;
    v->y = 0.0f;
    v->z = z;
}

static __inline__ void Copy3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void SetLength(VEC3 *v, float length)
{
    float len2;
    float scale;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.5367431640625e-07f) {
        return;
    }
    scale = length / sqrtf(len2);
    v->x = v->x * scale;
    v->y = v->y * scale;
    v->z = v->z * scale;
}

static __inline__ unsigned int CountChildren(const SpawnerState *state)
{
    unsigned int count = 0;
    unsigned int i;

    for (i = 0; i < 12; i++) {
        if (state->children[i].moby != 0) {
            count++;
        }
    }
    return count;
}

void AmoeboidTubes_Explode__FP4Moby(Moby *self)
{
    TubesParams *params = self->params;

    ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui(&self->matrix, self->type->forms[self->form].shrapnelId);
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L16_003B7540, 1.0f, 1.0f, 1, 1.0f, 0, 0);

    {
        int splashes = self->type->forms[self->form].shrapnelId == 0xBD40D23F ? 2 : 6;

        {
            int i;

            for (i = 1; i < splashes + 1; i++) {
                MATRIX4 matrix;

                CopyMatrix(&matrix, &self->matrix);
                matrix.pos.y += (float)i;
                if (params->unk_40) {
                    GooSplash_Spawn__FP7MATRIX4PC15GooSplashConfig(&matrix, &D_L16_002B7500);
                } else {
                    GooSplash_Spawn__FP7MATRIX4PC15GooSplashConfig(&matrix, &D_L16_002B74E8);
                }
            }
        }
    }

    {
        unsigned int bud;

        for (bud = 0; bud < params->budCount; bud++) {
            if (CountChildren(params->spawner->state) < 12 - bud) {
                VEC3 start;
                VEC3 end;
                VEC3 offset;
                Moby *amoeboid;

                SetHorizontal(&offset, RandomRange(-0.5f, 0.5f), RandomRange(-0.5f, 0.5f));
                Copy3(&start, &offset);
                SetLength(&start, Length(&offset) + 1.5f);
                Add(&start, (const VEC3 *)&self->matrix.pos, &start);
                Add(&start, &start, &D_L16_002B74D8);
                Add(&end, &start, &offset);
                amoeboid = AmoeboidSmall_Bud__FP4MobyPC4VEC3T1P8NavigateT0N20bT7UiT7(
                    0, &start, &end, &params->navigate, params->spawner, params->alert, 0,
                    params->unk_41 != 0, params->unk_40 != 0, 12, 1);
                if (amoeboid != 0) {
                    AmoeboidSmall_AddController__FP4Moby(amoeboid);
                }
            }
        }
    }

    Alert_SetAlerted__FP4MobyPC4VEC3(params->alert, ENEMYTARGET_GetTargetPos__FUi(0));
    MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
}
