int dl_mspace_get_block_size__17ApePs2MemHeapCodePv(void *block)
{
    if (block != 0)
        return *(int *)(block - 4) & 0xFFFFFFFC;
    return 0;
}
