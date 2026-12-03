/* Clear the renderer flag associated with level unload. */

struct DrawObjManager {
    unsigned char prefix[0x374c8];
    unsigned char unloadFlag;
};

void OnLevelUnLoad__14DrawObjManager(struct DrawObjManager *self)
{
    self->unloadFlag = 0;
}
