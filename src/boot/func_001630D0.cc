/* func_001630D0 -- 380 bytes.
 *
 * Reads decoded bytes from a sound codec. When the codec has a buffer of its own,
 * whole blocks are decoded into the buffer and copied from there; otherwise the
 * codec decodes straight to the destination. New data also updates the tags of the
 * codec. The number of bytes read is stored when the caller asks for it. Returns
 * 0 or the error of the codec.
 */

struct CodecState {
    char pad_00[0x44];
};

class Plugin {
public:
    char pad_00[0x1C];
};

class Codec : public Plugin, public CodecState {
public:
    int func_001630D0(char *to, unsigned int size, unsigned int *done);
    int func_00163C58();
    int (*mRead)(CodecState *state, char *buffer, unsigned int size, unsigned int *done);  /* 0x60 */
    char pad_64[0x74];
    char *mBuffer;              /* 0xD8 */
    char pad_DC[0x8];
    unsigned int mBufferSize;   /* 0xE4 */
    unsigned int mPosition;     /* 0xE8 */
    unsigned int mFilled;       /* 0xEC */
};

/* Copies a block of memory. */
extern "C" void *func_00184704(void *to, const void *from, unsigned int size);

int Codec::func_001630D0(char *to, unsigned int size, unsigned int *done)
{
    int result = 0;
    int decoded = 0;
    unsigned int total = 0;
    unsigned int amount;

    if (mBuffer && mBufferSize) {
        while (size) {
            unsigned int read = 0;

            amount = size;
            if (mPosition == 0) {
                result = mRead(this, mBuffer, mBufferSize, &read);
                if (result != 0) break;
                decoded = 1;
                mFilled = read;
                amount = read;
                if (amount > size) amount = size;
            }
            if (mPosition + amount > mFilled) {
                amount = mFilled - mPosition;
            }
            func_00184704(to + total, mBuffer + mPosition, amount);
            mPosition += amount;
            if (mPosition >= mFilled) mPosition = 0;
            if (!amount) break;
            size -= amount;
            total += amount;
        }
    } else {
        amount = size;
        result = mRead(this, to, amount, &total);
        if (result == 0) decoded = 1;
    }
    if (decoded) func_00163C58();
    if (done) *done = total;
    return result;
}
