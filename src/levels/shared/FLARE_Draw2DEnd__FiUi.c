/* FLARE_Draw2DEnd__FiUi -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Appends the vertices written for the 2D cards of a flare as one mesh.
 */

extern void DRAW_AppendMesh__FiUiii(int vertices, unsigned int material, int primitive, int flags);

void FLARE_Draw2DEnd__FiUi(int vertices, unsigned int material)
{
    DRAW_AppendMesh__FiUiii(vertices, material, 6, 0);
}
