extern void SNDSTREAM_SetGlobalVolume__Ff11STREAM_TYPE(float volume, int stream_type);

void SNDSTREAM_SetVOVolume__Ff(float volume)
{
    SNDSTREAM_SetGlobalVolume__Ff11STREAM_TYPE(volume, 2);
}
