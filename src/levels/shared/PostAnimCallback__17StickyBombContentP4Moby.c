/* PostAnimCallback__17StickyBombContentP4Moby -- 460 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the sticky bomb on its bone of the target in modes 0, 1 and 3. In mode
 * 5 it moves towards that bone as its timer runs down, and on arrival the mode
 * of the target is set to 3 and a sound is played. Draws a card at the bomb.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX4 {
    float m[4][4];
} MATRIX4;

typedef struct SoundHandle {
    int unk_00;
    int unk_04;
} SoundHandle;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x45 - 0x3C];
    unsigned char mode;         /* 0x45 */
    char pad_46[0x68 - 0x46];
    unsigned int color;         /* 0x68 */
    char pad_6C[0x70 - 0x6C];
    float timer;                /* 0x70 */
} Moby;

typedef struct StickyBombContent {
    char pad_00[0x0C];
    Moby *bomb;                 /* 0x0C */
} StickyBombContent;

extern const VEC3 D_L17_0022E650;
extern unsigned int D_L17_0032DD7C;
extern SoundHandle g_rssSoundHandle[];
extern int StickyBomb_GetBoneID__FP4MobyT0(Moby *target, Moby *bomb);
extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(
    const Moby *moby, MATRIX4 *out, unsigned int bone, int a, int b);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(
    VEC3 *out, const MATRIX4 *matrix, const VEC3 *in);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(
    Moby *moby, const SoundHandle *sound, float volume, float pitch, int a, float b,
    unsigned char c, int d);
struct DrawObj;
extern struct DrawObj *DRAW_Draw2DCard__FPC4VEC3UiffUiif(const VEC3 *pos, unsigned int material,
    float width, float height, unsigned int color, int a, float b);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void MoveTowards(Moby *moby, const VEC3 *to, float t)
{
    VEC3 *pos = &moby->pos;

    pos->x = (to->x - moby->pos.x) * t + moby->pos.x;
    pos->y = (to->y - moby->pos.y) * t + moby->pos.y;
    pos->z = (to->z - moby->pos.z) * t + moby->pos.z;
}

static __inline__ const SoundHandle *GetSound(const SoundHandle *sounds, int index)
{
    return &sounds[index];
}

void PostAnimCallback__17StickyBombContentP4Moby(StickyBombContent *self, Moby *target)
{
    int mode = self->bomb->mode;

    if (mode == 3 || mode == 0 || mode == 1 || mode == 5) {
        VEC3 offset = D_L17_0022E650;
        VEC3 pos;
        MATRIX4 matrix;
        float t;

        MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(
            target, &matrix, StickyBomb_GetBoneID__FP4MobyT0(target, self->bomb), 1, 1);
        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&pos, &matrix, &offset);
        if (self->bomb->mode == 5) {
            t = (2.0f - self->bomb->timer) * 2.0f;
            MoveTowards(self->bomb, &pos, t);
            if (t >= 1.0f) {
                target->mode = 3;
                MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(
                    target, GetSound(g_rssSoundHandle, 6), 1.0f, 1.0f, 1, 1.0f, 0, 0);
            }
        } else {
            Copy(&self->bomb->pos, &pos);
        }
    }
    DRAW_Draw2DCard__FPC4VEC3UiffUiif(&self->bomb->pos, D_L17_0032DD7C, 0.5f, 0.5f,
                                      (self->bomb->color & 0xFFFFFF) | 0x66000000, 0, 0.3f);
}
