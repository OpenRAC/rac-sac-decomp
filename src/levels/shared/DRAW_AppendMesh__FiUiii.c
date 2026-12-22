/* DRAW_AppendMesh__FiUiii -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Appends the mesh to the render list: forwards to the list's push helper
 * with the third argument cleared.
 *
 * Adapted from src/levels/18_qwark/Init__9OperaSpewPC15OperaSpewConfig.c
 * of this repository: the two bodies are identical byte for byte, and
 * the retail symbol, the retail callee and the retail globals are kept.
 */

extern void DRAW_PushMesh__FiUii(void *, int, int);

void DRAW_AppendMesh__FiUiii(unsigned char *argument1, int argument2)
{
    DRAW_PushMesh__FiUii(argument1, argument2, 0);
}
