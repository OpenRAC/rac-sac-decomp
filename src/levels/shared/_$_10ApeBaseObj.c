/* _$_10ApeBaseObj -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destructor for the base game object: restores the base vtable, notifies the
 * object manager through its registered callback when the object carries any
 * of the flag bits 22..25, destroys the embedded reference pointer, and frees
 * the object when the delete flag bit 0 is set.
 */

struct ApeBaseObj {
    unsigned char pad_00[0x04];  /* 0x00 */
    unsigned int flags;          /* 0x04 */
    unsigned char ref08[0x04];   /* 0x08 ApeTRefPtr<ApeTag> */
    void *vtbl;                  /* 0x0C */
};

extern void *_vt$10ApeBaseObj[];
extern void (*_13ApeBaseObjMgr$s_inst)(void *self);
extern void _$_t10ApeTRefPtr1Z6ApeTag(void *self, int in_charge);
extern void _Free__6ApeMemPv10ApeMemPool(void *object, int pool);

void _$_10ApeBaseObj(void *self, int flags)
{
    struct ApeBaseObj *obj;

    obj = (struct ApeBaseObj *)self;
    obj->vtbl = _vt$10ApeBaseObj;
    if (obj->flags & 0x03C00000) {
        if (_13ApeBaseObjMgr$s_inst) {
            _13ApeBaseObjMgr$s_inst(self);
        }
    }
    _$_t10ApeTRefPtr1Z6ApeTag(obj->ref08, 2);
    if (flags & 1) {
        _Free__6ApeMemPv10ApeMemPool(self, 0);
    }
}
