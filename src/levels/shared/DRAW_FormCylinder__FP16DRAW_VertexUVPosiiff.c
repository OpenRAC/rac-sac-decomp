/* DRAW_FormCylinder__FP16DRAW_VertexUVPosiiff -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the triangle strip of a cylinder of one radius, as a capped tapered
 * cylinder with equal ends. The last parameter is not used.
 */

typedef struct DRAW_VertexUVPos {
    unsigned short u;                       /* 0x00 */
    unsigned short v;                       /* 0x02 */
    short x;                                /* 0x04 */
    short y;                                /* 0x06 */
    short z;                                /* 0x08 */
} DRAW_VertexUVPos;

extern void DRAW_FormTaperedCylinder__FP16DRAW_VertexUVPosiiffb(DRAW_VertexUVPos *vertices, int count, int columns, float bottomRadius, float topRadius, unsigned char capped);

void DRAW_FormCylinder__FP16DRAW_VertexUVPosiiff(DRAW_VertexUVPos *vertices, int count, int columns, float radius, float unused)
{
    DRAW_FormTaperedCylinder__FP16DRAW_VertexUVPosiiffb(vertices, count, columns, radius, radius, 1);
}
