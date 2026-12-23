/* HUD3DHEALTHBAR_Refresh__FUiPC4VEC3fff -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates one floating health bar: its position in the world and the three
 * values that drive its drawing.
 */

typedef struct VEC3 {
    float x; /* 0x00 */
    float y; /* 0x04 */
    float z; /* 0x08 */
} VEC3;

typedef struct HealthBar3D {
    VEC3 position;    /* 0x00 */
    char pad_0C[0xC];
    float unk_18;     /* 0x18 */
    float unk_1C;     /* 0x1C */
    char pad_20[4];
    float unk_24;     /* 0x24 */
} HealthBar3D; /* 0x28 */

extern HealthBar3D D_L01_003AA710[];

static __inline__ void CopyVec3(VEC3 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void HUD3DHEALTHBAR_Refresh__FUiPC4VEC3fff(unsigned int index, const VEC3 *position, float a, float b, float c)
{
    D_L01_003AA710[index].unk_18 = a;
    D_L01_003AA710[index].unk_1C = b;
    CopyVec3(&D_L01_003AA710[index].position, position);
    D_L01_003AA710[index].unk_24 = c;
}
