/* FoutainPenInk_ConeBlobs__FPC4VEC3 -- 196 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits five to nine small ink blobs in a cone around the aiming direction.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

struct MATRIX4;
struct InkBlobConfig;

typedef struct MATRIX43 {
    VEC3 row[4];
} MATRIX43;

typedef struct InkBlobConeEmitter {
    MATRIX43 matrix;                    /* 0x00 */
    float minSpeed;                     /* 0x30 */
    float maxSpeed;                     /* 0x34 */
    float minAngle;                     /* 0x38 */
    float maxAngle;                     /* 0x3C */
    const struct InkBlobConfig *config; /* 0x40 */
} InkBlobConeEmitter;

extern const struct InkBlobConfig D_L01_002AC058;

extern const struct MATRIX4 *PLAYER_GetAimMatrix__Fv(void);
extern void VEC_CopyMat__FP8MATRIX43PC7MATRIX4(MATRIX43 *out, const struct MATRIX4 *in);
extern void InkBlob_Emit__FPC18InkBlobConeEmitterif(const InkBlobConeEmitter *emitter, int count, float step);
extern int rand(void);

#define DEG_TO_RAD(a) ((a) * 3.14159265f / 180.0f)

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

void FoutainPenInk_ConeBlobs__FPC4VEC3(const VEC3 *pos)
{
    InkBlobConeEmitter emitter;
    int count = 5;

    VEC_CopyMat__FP8MATRIX43PC7MATRIX4(&emitter.matrix, PLAYER_GetAimMatrix__Fv());
    Copy(&emitter.matrix.row[3], pos);
    emitter.minAngle = DEG_TO_RAD(10.0f);
    emitter.maxAngle = DEG_TO_RAD(30.0f);
    emitter.minSpeed = 1.0f / 25.0f;
    emitter.maxSpeed = 5.0f * (1.0f / 25.0f);
    emitter.config = &D_L01_002AC058;
    count += rand() % count;
    InkBlob_Emit__FPC18InkBlobConeEmitterif(&emitter, count, 0.0f);
}
