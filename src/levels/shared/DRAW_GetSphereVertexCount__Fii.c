/* Return the vertex count used by the sphere tessellator. */

int DRAW_GetSphereVertexCount__Fii(int rows, int columns)
{
    return ((columns + 1) * 2 + 1) * (rows - 1) - 1;
}
