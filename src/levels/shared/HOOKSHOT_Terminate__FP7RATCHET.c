struct Ratchet;

struct HookData {
    unsigned char reserved_00[0xB0];
    unsigned int field_b0;
    unsigned char reserved_b4[4];
    struct Ratchet *owner;
};

struct Animation {
    unsigned char reserved[0x48];
    struct HookData *data;
};

struct Ratchet {
    unsigned char reserved[0x3B4];
    struct Animation *hook;
};

void HOOKSHOT_Terminate__FP7RATCHET(struct Ratchet *ratchet)
{
    ratchet->hook->data->field_b0 = 0;
    ratchet->hook->data->owner = ratchet;
}
