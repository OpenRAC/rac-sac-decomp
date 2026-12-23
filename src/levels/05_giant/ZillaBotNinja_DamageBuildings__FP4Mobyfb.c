/* ZillaBotNinja_DamageBuildings__FP4Mobyfb -- 368 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Damages every moby around the ninja that can be hit. When it may attack buildings, the
 * first one it reaches takes the hit with a sound and the ninja explodes.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

struct MobyType;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    struct MobyType *type;          /* 0x40 */
} Moby;

typedef int (*HitFn)(Moby *moby, float damage, int type, int strength, const VEC3 *pos, const VEC3 *direction,
                     Moby *attacker);

typedef struct MobyType {
    char pad_00[0x20];
    HitFn hit;                      /* 0x20 */
} MobyType;

extern MobyType *D_L05_00203870;
extern const VEC3 G_DownVector;
extern const SOUND_ASSET_HANDLE D_L05_00336CB0;

extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(
    Moby **out, int max, const VEC3 *pos, float radius, int formFlags, int typeFlags, int ignoreFlags, int category);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
    const SOUND_ASSET_HANDLE *sound, const VEC3 *pos, float volume, float pitch, int a, float b, float c, float d);
extern void ZillaBotNinja_Explode__FP4Moby(Moby *self);

int ZillaBotNinja_DamageBuildings__FP4Mobyfb(Moby *self, float radius, int hitBuildings)
{
    Moby *found[16];
    unsigned int count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(
        found, 16, &self->pos, radius, 0x869, 1, 0xFFFF, 1);
    unsigned int i;

    for (i = 0; i < count; i++) {
        Moby *moby = found[i];

        if (moby != self && moby->type->hit != 0) {
            if (moby->type == D_L05_00203870) {
                if (hitBuildings) {
                    SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
                        &D_L05_00336CB0, &self->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
                    moby->type->hit(moby, 1.0f, 0, 1, &self->pos, &G_DownVector, self);
                    ZillaBotNinja_Explode__FP4Moby(self);
                    return 1;
                }
            } else {
                moby->type->hit(moby, 1.0f, 0, 1, &self->pos, &G_DownVector, self);
            }
        }
    }
    return 0;
}
