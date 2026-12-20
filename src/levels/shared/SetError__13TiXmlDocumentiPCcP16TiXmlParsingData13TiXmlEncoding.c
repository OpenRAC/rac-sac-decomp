/* SetError__13TiXmlDocumentiPCcP16TiXmlParsingData13TiXmlEncoding -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Records the error id and raises the error flag, unless an earlier error
 * is already recorded.
 */

struct TiXmlParsingData;

struct TiXmlDocument {
    char pad_00[0x24];
    unsigned int error : 1;         /* 0x24 bit 0 */
    unsigned int flag1 : 1;         /* 0x24 bit 1 */
    unsigned int errorId : 8;       /* 0x24 bits 2..9 */
};

void SetError__13TiXmlDocumentiPCcP16TiXmlParsingData13TiXmlEncoding(
    struct TiXmlDocument *self, int err, const char *pError,
    struct TiXmlParsingData *data, int encoding)
{
    if (self->error)
        return;

    self->error = 1;
    self->errorId = err;
}
