/* Assign the object's retained tag reference. */

struct ApeTag;
struct ApeBaseObj {
    unsigned char prefix[8];
    struct ApeTag *tag;
};

extern struct ApeTag **__as__t10ApeTRefPtr1Z6ApeTagP6ApeTag(
    struct ApeTag **reference, struct ApeTag *tag);

struct ApeTag **SetTagData__10ApeBaseObjP6ApeTag(struct ApeBaseObj *object, struct ApeTag *tag)
{
    return __as__t10ApeTRefPtr1Z6ApeTagP6ApeTag(&object->tag, tag);
}
