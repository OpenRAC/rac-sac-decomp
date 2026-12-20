/* _$_12TiXmlElement -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destructor for the TiXml element: sets its virtual table, runs the
 * TiXmlNode base destructor on the base sub-object, and releases the
 * object to the pool when the delete flag is set.
 *
 * Adapted from rac-sac-decomp src/levels/shared/_$_21ApeAnimBlendInOutNode.c.
 */

extern char _vt$12TiXmlElement[];
extern void _$_9TiXmlNode(void *self, int flags);
extern void BucketFree__6ApeMemPvUi(void *object, unsigned int size);

void _$_12TiXmlElement(char *self, int flags)
{
    *(const char **)(self + 0x4) = _vt$12TiXmlElement;
    _$_9TiXmlNode(self + 0x4, 0);
    if (flags & 1)
        BucketFree__6ApeMemPvUi(self, 0x24);
}
