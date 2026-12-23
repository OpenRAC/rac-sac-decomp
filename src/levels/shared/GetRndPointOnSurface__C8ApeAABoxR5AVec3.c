/* GetRndPointOnSurface__C8ApeAABoxR5AVec3 -- 496 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks one of the six faces of an axis-aligned box and a random point on it:
 * the axis of the face is fixed to one side, the other two are random.
 */

typedef struct AVec3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} AVec3;

typedef struct ApeAABox {
    float min[3];                   /* 0x00 */
    char pad_0C[4];
    float max[3];                   /* 0x10 */
} ApeAABox;

struct ApeRandom;

extern unsigned char g_apeRandom[];
extern const float D_FE_0010A480[6][3];

extern unsigned int _GetNextInt__9ApeRandom(struct ApeRandom *random);
extern float GetFloat32U__9ApeRandom(struct ApeRandom *random);

static __inline__ const float *FaceAt(int face, int axis)
{
    return &D_FE_0010A480[face][axis];
}

void GetRndPointOnSurface__C8ApeAABoxR5AVec3(const ApeAABox *self, AVec3 *out)
{
    float sizeX = self->max[0] - self->min[0];
    float sizeY = self->max[1] - self->min[1];
    float sizeZ = self->max[2] - self->min[2];
    int face = (int)(_GetNextInt__9ApeRandom((struct ApeRandom *)g_apeRandom) & 0xFF) * 6 / 256;
    float x;
    float y;
    float z;

    if (*FaceAt(face, 0) != 0.0f)
        x = self->min[0] + sizeX * 0.5f + sizeX * *FaceAt(face, 0);
    else
        x = self->min[0] + sizeX * GetFloat32U__9ApeRandom((struct ApeRandom *)g_apeRandom);
    out->x = x;
    if (*FaceAt(face, 1) != 0.0f)
        y = self->min[1] + sizeY * 0.5f + sizeY * *FaceAt(face, 1);
    else
        y = self->min[1] + sizeY * GetFloat32U__9ApeRandom((struct ApeRandom *)g_apeRandom);
    out->y = y;
    if (*FaceAt(face, 2) != 0.0f)
        z = self->min[2] + sizeZ * 0.5f + sizeZ * *FaceAt(face, 2);
    else
        z = self->min[2] + sizeZ * GetFloat32U__9ApeRandom((struct ApeRandom *)g_apeRandom);
    out->z = z;
    out->w = 1.0f;
}
