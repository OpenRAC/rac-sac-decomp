/* Dump__C5AVec4 -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Logs the four components of a vector, each widened from float to double,
 * with an unindented log line.
 */

typedef struct AVec4 {
    float x;                     /* 0x00 */
    float y;                     /* 0x04 */
    float z;                     /* 0x08 */
    float w;                     /* 0x0C */
} AVec4;

extern char D_FE_0012FE90[];
extern void Printf_NoIndent__6ApeLogPCce(const char *fmt, ...);

void Dump__C5AVec4(const AVec4 *self)
{
    Printf_NoIndent__6ApeLogPCce(D_FE_0012FE90, self->x, self->y, self->z, self->w);
}
