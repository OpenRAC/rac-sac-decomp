/* Read the selected byte through the caller's mask. */

struct GlobalState {
    unsigned char prefix[0x4E0];
    unsigned char flags[0];
};

extern struct GlobalState *D_FE_0F04D8;

unsigned char GLOBAL_GetFlag__FUiUc(unsigned int index, unsigned char mask)
{
    return D_FE_0F04D8->flags[index] & mask;
}
