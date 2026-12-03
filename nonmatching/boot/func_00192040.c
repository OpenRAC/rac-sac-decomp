/* SCUS_976.23 0x00192040, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x00192054 (36 bytes linked). Recheck accesses and
 * their order before retrying.
 */

struct BufferState {
    void *context;
    unsigned int count;
    unsigned char *cursor;
    unsigned char *begin;
    unsigned char storage[0];
};

extern struct BufferState D_0028F880;

struct BufferState *func_00192040(void *context)
{
    struct BufferState *state = &D_0028F880;

    D_0028F880.context = context;
    state->cursor = state->storage;
    state->count = 0;
    state->begin = state->storage;
    return state;
}
