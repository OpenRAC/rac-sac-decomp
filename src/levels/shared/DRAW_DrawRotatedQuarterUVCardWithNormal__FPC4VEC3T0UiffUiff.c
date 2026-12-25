/* DRAW_DrawRotatedQuarterUVCardWithNormal__FPC4VEC3T0UiffUiff -- 496 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws a card made of four quarters that mirror one quarter of the texture. The card faces along
 * a normal and is turned by the given sine and cosine; the drawn mesh is returned.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct UV {
    float u, v;
} UV;

typedef struct MATRIX43 {
    VEC3 row[4];
} MATRIX43;

typedef struct DRAW_VertexUVPos DRAW_VertexUVPos;
extern unsigned int DRAW_SetMaterialVertFormat__FUi15DRAW_VertFormat(unsigned int material, int format);
extern unsigned int DRAW_SetMaterialPrimType__FUi13DRAW_PrimType(unsigned int material, int prim);
extern DRAW_VertexUVPos *_DRAW_AllocateMesh__FiUiPC16DRAW_ExtMaterial(int count, unsigned int material, const void *ext);
extern void DRAW_FormGridQuarterUV__FP16DRAW_VertexUVPosiii(DRAW_VertexUVPos *vertices, int count, int columns, int rows);
extern void *memset(void *dst, int value, unsigned int size);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *up, VEC3 *left, const VEC3 *normal);

extern void *DRAW_DrawVertices__FPC16DRAW_VertexUVPosUiPC8MATRIX43PC2UVT3UiUiQ216DRAW_ExtMaterial8CullMode(
    const DRAW_VertexUVPos *vertices, unsigned int count, const MATRIX43 *matrix, const UV *offset, const UV *scale,
    unsigned int color, unsigned int material, int cull);

extern const UV D_FE_00117BF8;

static __inline__ void SetVec(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

void *DRAW_DrawRotatedQuarterUVCardWithNormal__FPC4VEC3T0UiffUiff(const VEC3 *pos, const VEC3 *normal, unsigned int material,
    float width, float height, unsigned int color, float sine, float cosine)
{
    DRAW_VertexUVPos *vertices;
    void *drawn;

    material = DRAW_SetMaterialVertFormat__FUi15DRAW_VertFormat(material, 2);
    material = DRAW_SetMaterialPrimType__FUi13DRAW_PrimType(material, 0);
    vertices = _DRAW_AllocateMesh__FiUiPC16DRAW_ExtMaterial(12, material, 0);
    if (vertices) {
        UV offset;
        UV scale;
        VEC3 up __attribute__((aligned(16)));
        VEC3 left __attribute__((aligned(16)));
        MATRIX43 matrix __attribute__((aligned(16)));
        float cosineHeight;
        float sineHeight;
        float cosineWidth;
        float sineWidth;
        float leftUpX, leftUpY, leftUpZ;
        float upUpX, upUpY, upUpZ;
        float upAcrossX, upAcrossY, upAcrossZ;
        float leftAcrossX, leftAcrossY, leftAcrossZ;

        DRAW_FormGridQuarterUV__FP16DRAW_VertexUVPosiii(vertices, 12, 2, 2);
        memset(&offset, 0, sizeof(offset));
        scale = D_FE_00117BF8;
        VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(&up, &left, normal);
        cosineHeight = cosine * height;
        sineHeight = -sine * height;
        cosineWidth = cosine * width;
        sineWidth = sine * width;
        leftUpX = cosineHeight * left.x;
        leftUpY = cosineHeight * left.y;
        leftUpZ = cosineHeight * left.z;
        upUpX = up.x * sineHeight;
        upUpY = up.y * sineHeight;
        upUpZ = up.z * sineHeight;
        upAcrossX = cosineWidth * up.x;
        upAcrossY = cosineWidth * up.y;
        upAcrossZ = cosineWidth * up.z;
        leftAcrossX = left.x * sineWidth;
        leftAcrossY = left.y * sineWidth;
        leftAcrossZ = left.z * sineWidth;
        SetVec(&matrix.row[2], normal->x, normal->y, normal->z);
        SetVec(&matrix.row[3], pos->x, pos->y, pos->z);
        SetVec(&matrix.row[1], leftUpX + upUpX, leftUpY + upUpY, leftUpZ + upUpZ);
        SetVec(&matrix.row[0], upAcrossX + leftAcrossX, upAcrossY + leftAcrossY, upAcrossZ + leftAcrossZ);
        drawn = DRAW_DrawVertices__FPC16DRAW_VertexUVPosUiPC8MATRIX43PC2UVT3UiUiQ216DRAW_ExtMaterial8CullMode(
            vertices, 12, &matrix, &offset, &scale, color, material, 2);
    } else {
        drawn = 0;
    }
    return drawn;
}
