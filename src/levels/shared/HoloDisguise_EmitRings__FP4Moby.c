/* HoloDisguise_EmitRings__FP4Moby -- 248 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits the five rings of the holo disguise, each a little further along the
 * forward axis of the gadget.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct FLASH_EmitterConfig {
    char pad_00[0x48];
} FLASH_EmitterConfig;

typedef struct Moby {
    char pad_00[0x10];
    VEC3 forward;                   /* 0x10 */
    char pad_1C[0x14];
    VEC3 pos;                       /* 0x30 */
} Moby;

extern const VEC3 g_zeroVec3;
extern FLASH_EmitterConfig D_L01_0026BB88[5];
extern int D_L01_0026BCF0;

extern void FLASH_OrientedEmit__FiPC4VEC3N21PC19FLASH_EmitterConfig(
    int system, const VEC3 *pos, const VEC3 *normal, const VEC3 *velocity, const FLASH_EmitterConfig *config);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

void HoloDisguise_EmitRings__FP4Moby(Moby *self)
{
    VEC3 pos;
    unsigned int i;

    Copy(&pos, &self->pos);
    for (i = 0; i < 5; i++) {
        AddScaled(&pos, &pos, &self->forward, 0.15f);
        FLASH_OrientedEmit__FiPC4VEC3N21PC19FLASH_EmitterConfig(D_L01_0026BCF0, &pos, &self->forward, &g_zeroVec3, &D_L01_0026BB88[i]);
    }
}
