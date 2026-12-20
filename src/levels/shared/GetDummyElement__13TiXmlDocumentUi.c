/* GetDummyElement__13TiXmlDocumentUi -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Hands out the next of four scratch elements for the given slot, cycling
 * back to the first after the fourth.
 */

struct TiXmlElement {
    char pad_00[0x24];
};

struct TiXmlDocument {
    char pad_00[0xB4];
    unsigned char dummyNext[16];                /* 0xB4 */
    struct TiXmlElement dummyElements[1][4];    /* 0xC4 */
};

struct TiXmlElement *GetDummyElement__13TiXmlDocumentUi(struct TiXmlDocument *self,
                                                        unsigned int slot)
{
    struct TiXmlElement *element = &self->dummyElements[slot][self->dummyNext[slot]];

    if (++self->dummyNext[slot] >= 4)
        self->dummyNext[slot] = 0;
    return element;
}
