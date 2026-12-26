/* AmoeboidSmall_FireExplode__FP4Moby -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the goo emitter slightly in front of the moby and emits a burst.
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

typedef struct Moby {
    char pad_00[0x10];
    VEC4 forward; /* 0x10 */
    char pad_20[0x10];
    VEC3 pos;     /* 0x30 */
} Moby;

typedef struct FlingyGoo_SphereSectionEmitter {
    VEC3 pos; /* 0x00 */
    char pad_0C[0x14];
} FlingyGoo_SphereSectionEmitter;

extern FlingyGoo_SphereSectionEmitter D_L16_00275C98;
extern int D_L16_00275CB8;
extern int D_L16_00275CBC;

extern void FlingyGoo_EmitParticles__FiiPC30FlingyGoo_SphereSectionEmitteriff(int type, int material, const FlingyGoo_SphereSectionEmitter *emitter, int count, float a, float b);

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

void AmoeboidSmall_FireExplode__FP4Moby(Moby *self)
{
    AddScaled(&D_L16_00275C98.pos, &self->pos, (const VEC3 *)&self->forward, 0.2f);
    FlingyGoo_EmitParticles__FiiPC30FlingyGoo_SphereSectionEmitteriff(D_L16_00275CB8, D_L16_00275CBC, &D_L16_00275C98, 8, 0.0f, 0.0f);
}
