struct GifPacket {
    unsigned int *cursor;
};

unsigned int *sceGifPkReserve(struct GifPacket *packet, unsigned int words)
{
    unsigned int *first = packet->cursor;

    packet->cursor = first + words;
    return first;
}
