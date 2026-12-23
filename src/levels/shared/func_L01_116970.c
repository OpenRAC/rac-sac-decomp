/* func_L01_116970 -- 424 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the vertices of eight nested cylinders, each an eighth narrower than
 * the one before, and a shorter strip taken from every second vertex.
 */

typedef struct {
    short x, y, z;
} StripVertex;

typedef struct {
    StripVertex *data;
} VertexList;

typedef struct {
    int value;
} VertexCount;

extern VertexList D_L01_0026CB9C;
extern VertexCount D_L01_0026CBA0;
extern VertexList D_L01_0026CBA4;
extern VertexCount D_L01_0026CBA8;

extern int DRAW_GetCylinderVertexCount__Fi(int count);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void func_L01_1167D8(StripVertex *out, float topOuter, float topInner, float bottomOuter, float bottomInner);

#define ALLOC_ARRAY(type, count) \
    ((count) * sizeof(type) != 0 ? (type *)_Alloc__6ApeMemUi10ApeMemPooli((count) * sizeof(type), 0, 16) : 0)

void func_L01_116970(void)
{
    int count;

    count = DRAW_GetCylinderVertexCount__Fi(25);
    D_L01_0026CBA0.value = count * 8;
    D_L01_0026CB9C.data = ALLOC_ARRAY(StripVertex, D_L01_0026CBA0.value);

    {
        StripVertex *vertex = D_L01_0026CB9C.data;
        float top = 1.0f;
        float bottom = 1.0f;
        int i;

        for (i = 0; i < 8; i++) {
            float nextTop = top + -0.125f;
            float nextBottom = bottom + -0.125f;

            func_L01_1167D8(vertex, top, nextTop, bottom, nextBottom);
            vertex += count;
            top = nextTop;
            bottom = nextBottom;
        }
    }

    D_L01_0026CBA8.value = 27;
    D_L01_0026CBA4.data = ALLOC_ARRAY(StripVertex, D_L01_0026CBA8.value);
    D_L01_0026CBA4.data[0].x = 0;
    D_L01_0026CBA4.data[0].y = 0;
    D_L01_0026CBA4.data[0].z = D_L01_0026CB9C.data[0].z;
    {
        int i;

        for (i = 1; i < D_L01_0026CBA8.value; i++) {
            D_L01_0026CBA4.data[i] = D_L01_0026CB9C.data[(i - 1) * 2];
        }
    }
}
