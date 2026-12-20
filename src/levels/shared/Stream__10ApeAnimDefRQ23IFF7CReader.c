/* Stream__10ApeAnimDefRQ23IFF7CReader -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the three header fields of an animation definition from the IFF
 * reader, in order: two words and a float.
 */

struct IFF7CReader;

struct ApeAnimDef {
    unsigned int word00;            /* 0x00 */
    unsigned int word04;            /* 0x04 */
    float f08;                      /* 0x08 */
};

extern char D_FE_0012E578[];
extern char D_FE_0012E580[];
extern char D_FE_0012E590[];
extern void Read__Q23IFF7CReaderRUiPCc(struct IFF7CReader *reader, unsigned int *value, const char *name);
extern void Read__Q23IFF7CReaderRfPCc(struct IFF7CReader *reader, float *value, const char *name);

void Stream__10ApeAnimDefRQ23IFF7CReader(struct ApeAnimDef *self, struct IFF7CReader *reader)
{
    Read__Q23IFF7CReaderRUiPCc(reader, &self->word00, D_FE_0012E578);
    Read__Q23IFF7CReaderRfPCc(reader, &self->f08, D_FE_0012E580);
    Read__Q23IFF7CReaderRUiPCc(reader, &self->word04, D_FE_0012E590);
}
