/* Append the command that closes the primitive list. */

struct AglPrimCmndBuf;

extern void AddCommand__14AglPrimCmndBufQ214AglPrimCmndBuf4CMNDUcUiUi(
    struct AglPrimCmndBuf *buffer, int command, unsigned char tag,
    unsigned int word0, unsigned int word1);

void EndList__14AglPrimCmndBuf(struct AglPrimCmndBuf *buffer)
{
    AddCommand__14AglPrimCmndBufQ214AglPrimCmndBuf4CMNDUcUiUi(buffer, 9, 0, 0, 0);
}
