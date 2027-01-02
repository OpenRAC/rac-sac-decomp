/* HenchbotDynamite_Update__FP4Mobyf -- 808 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Lets the dynamite fall until it lands, burns the fuse down, then explodes: every
 * object in range is hit and pushed away from the blast.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct DynamiteState {
    char pad_00[0x3C];
    VEC3 fuseScale;         /* 0x3C */
    char pad_48[4];
    VEC3 velocity;          /* 0x4C */
    float gravity;          /* 0x58 */
    float floorHeight;      /* 0x5C */
    float invFuseTime;      /* 0x60 */
    unsigned char mode;     /* 0x64 */
    int sound;              /* 0x68 */
} DynamiteState;

struct Moby;

typedef int (*HitFn)(struct Moby *moby, float damage, int a, int b, const VEC3 *source, const VEC4 *direction, struct Moby *attacker);

typedef struct MobyType {
    char pad_00[0x20];
    HitFn hit;              /* 0x20 */
} MobyType;

typedef struct Moby {
    VEC4 right;             /* 0x00 */
    VEC4 up;                /* 0x10 */
    VEC4 forward;           /* 0x20 */
    VEC4 pos;               /* 0x30 */
    MobyType *type;         /* 0x40 */
    char pad_44[0x14];
    DynamiteState *state;   /* 0x58 */
    char pad_5C[0x14];
    float fuseTime;         /* 0x70 */
} Moby;

extern const SOUND_ASSET_HANDLE D_L11_003C6210[2];

extern float sqrtf(float x);
extern void *MOBYCOLL_FindMobyWithDownRay__FPC4VEC3fiii25MobyFormCollisionCategory(const VEC3 *start, float length, int formFlags, int typeFlags, int ignoreFlags, int category);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int a, float range, unsigned char b, int c);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC3 *position);
extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(Moby **out, int max, const VEC3 *center, float radius, int formFlags, int typeFlags, int ignoreFlags, int category);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const VEC3 *position, float volume, float pitch, int a, float b, float c, float d);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void NormalizeOr(VEC3 *v, const VEC3 *fallback)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;

    if (lengthSq < 9.5367431640625e-07f) {
        CopyVector(v, fallback);
    } else {
        float scale = 1.0f / sqrtf(lengthSq);

        v->x = scale * v->x;
        v->y = scale * v->y;
        v->z = scale * v->z;
    }
}

static __inline__ void AddTo(VEC3 *v, const VEC3 *delta)
{
    v->x += delta->x;
    v->y += delta->y;
    v->z += delta->z;
}

void HenchbotDynamite_Update__FP4Mobyf(Moby *moby, float dt)
{
    DynamiteState *state = moby->state;

    if (state->mode != 1) {
        state->velocity.y -= state->gravity;
        AddTo((VEC3 *)&moby->pos, &state->velocity);
        if (state->mode == 0 && moby->pos.y <= state->floorHeight) {
            if (MOBYCOLL_FindMobyWithDownRay__FPC4VEC3fiii25MobyFormCollisionCategory((VEC3 *)&moby->pos, 0.2f, 0x29, 1, 0x10, 0)) {
                moby->pos.y = state->floorHeight;
                state->mode = 1;
                MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L11_003C6210[1], 1.0f, 1.0f, 1, 1.0f, 0, 0);
            } else {
                state->mode = 2;
            }
        }
    }
    moby->fuseTime -= 1.0f / 25.0f;
    if (moby->fuseTime <= 0.0f) {
        Moby *found[16];
        VEC4 direction;
        int count;
        int i;

        FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0, (VEC3 *)&moby->pos);
        count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(found, 16, (VEC3 *)&moby->pos, 2.0f, 0x129, 0x101, 0x3E, 1);
        for (i = 0; i < count; i++) {
            Moby *target = found[i];

            if (target != moby && target->type->hit != 0) {
                Subtract((VEC3 *)&direction, (VEC3 *)&target->pos, (VEC3 *)&moby->pos);
                direction.w = 0.0f;
                NormalizeOr((VEC3 *)&direction, (VEC3 *)&target->forward);
                target->type->hit(target, 5.0f, 0, 3, (VEC3 *)&moby->pos, &direction, moby);
            }
        }
        SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0xAA2CD93E, 0xE7D50F73, (VEC3 *)&moby->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
        MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
    }
}
