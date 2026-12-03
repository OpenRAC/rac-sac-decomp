/* Pass the header's bank identifier to the scalar overload. */

struct WadFileHeader {
    unsigned int identifier;
};

extern int LLSOUND_LoadBank__FUi(unsigned int identifier);

int LLSOUND_LoadBank__FP15WAD_FILE_HEADER(const struct WadFileHeader *header)
{
    return LLSOUND_LoadBank__FUi(header->identifier);
}
