/* DRAW_GetVertexBufferEnd__Fv -- 24 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 */

typedef struct DrawState {
    unsigned char pad[0x22AFC];
    int vertexBufferEnd;
} DrawState;

extern DrawState *_14DrawObjManager$s_singletonInstance;

int DRAW_GetVertexBufferEnd__Fv(void)
{
    return _14DrawObjManager$s_singletonInstance->vertexBufferEnd;
}
