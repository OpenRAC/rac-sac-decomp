/* FountainPenInk_Spawn__FPC4VEC3T0 -- 264 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Shoots ink from a position along the level part of a direction, for a pen
 * without a target.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct InkBlobConfig {
    char pad_00[0x1C];
    float gravity;                      /* 0x1C */
    char pad_20[0x20];
} InkBlobConfig;

typedef struct InkBlobEmitter {
    VEC3 pos;                           /* 0x00 */
    VEC3 velocity;                      /* 0x0C */
    VEC3 axis;                          /* 0x18 */
    const InkBlobConfig *config;        /* 0x24 */
} InkBlobEmitter;

extern const InkBlobConfig D_L01_002AC018;

extern void InkBlob_Emit__FPC14InkBlobEmitterif(const InkBlobEmitter *emitter, int count, float step);
extern void FoutainPenInk_ConeBlobs__FPC4VEC3(const VEC3 *pos);
extern float sqrtf(float x);

void FountainPenInk_Spawn__FPC4VEC3T0(const VEC3 *dir, const VEC3 *pos)
{
    InkBlobEmitter emitter;
    float inv = 1.0f / sqrtf(dir->x * dir->x + dir->z * dir->z);
    float x = inv * dir->x;
    float z = inv * dir->z;

    emitter.pos.x = pos->x;
    emitter.pos.y = pos->y;
    emitter.pos.z = pos->z;
    emitter.axis.x = z;
    emitter.axis.y = 0.0f;
    emitter.axis.z = -x;
    emitter.velocity.x = x * (9.0f * (1.0f / 25.0f));
    emitter.velocity.y = 1.5f * (1.0f / 25.0f);
    emitter.velocity.z = z * (9.0f * (1.0f / 25.0f));
    emitter.config = &D_L01_002AC018;
    InkBlob_Emit__FPC14InkBlobEmitterif(&emitter, 10, 2.0f / 9.0f);
    FoutainPenInk_ConeBlobs__FPC4VEC3(pos);
}
