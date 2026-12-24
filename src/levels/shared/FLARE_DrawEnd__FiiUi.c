/* FLARE_DrawEnd__FiiUi -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Appends the vertices written for the cards of some flares as one mesh, six for each card.
 */

extern void DRAW_AppendMesh__FiUiii(int vertices, unsigned int material, int primitive, int flags);

void FLARE_DrawEnd__FiiUi(int clusters, int cards, unsigned int material)
{
    DRAW_AppendMesh__FiUiii(clusters * cards * 6, material, 6, 0);
}
