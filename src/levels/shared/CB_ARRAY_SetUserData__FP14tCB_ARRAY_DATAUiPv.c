/* Store user data for an existing callback slot. */

typedef void (*Callback)(void *);

typedef struct {
    Callback callbacks[16];
    void *user_data[16];
} CallbackArray;

int CB_ARRAY_SetUserData__FP14tCB_ARRAY_DATAUiPv(CallbackArray *array, unsigned int index, void *data)
{
    if (index < 16) {
        array->user_data[index] = data;
        return 1;
    }
    return 0;
}
