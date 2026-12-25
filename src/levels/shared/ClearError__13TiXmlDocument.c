/* ClearError__13TiXmlDocument -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Forgets the last error of the document.
 */

typedef struct TiXmlDocument {
    char pad_00[0x24];
    unsigned int error : 1;         /* 0x24 */
    unsigned int logging : 1;
    unsigned int errorId : 8;
    unsigned int pad_bits : 22;
    int errorRow;                   /* 0x28 */
    int errorCol;                   /* 0x2C */
} TiXmlDocument;

void ClearError__13TiXmlDocument(TiXmlDocument *self)
{
    self->error = 0;
    self->errorId = 0;
    self->errorCol = 0;
    self->errorRow = 0;
}
