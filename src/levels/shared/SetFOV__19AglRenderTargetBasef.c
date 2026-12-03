union ProjectionState {
    unsigned long long packed;
    struct {
        unsigned int flags;
        float radians;
    } fields;
};

struct AglRenderTargetBase {
    unsigned char prefix[0x30];
    union ProjectionState projection;
};

void SetFOV__19AglRenderTargetBasef(struct AglRenderTargetBase *target, float degrees)
{
    target->projection.fields.radians = degrees * 0.017453294f;
    target->projection.packed |= 0x10000;
}
