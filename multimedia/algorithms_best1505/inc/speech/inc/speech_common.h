#ifndef SPEECH_COMMON_H
#define SPEECH_COMMON_H

#define MAX_COMP_NUM (10)
#define MAX_WIND_NUM (5)

enum WIND_STATE_E
{
    NO_WIND = 0,
    SMALL_WIND,
    LARGE_WIND,
    SATURATION_WIND,
};

/**
 * For every malloc or calloc call,
 * ALLOC_HEAD_SIZE needs to be added to keep track of dynamically allocated memory.
 */
#define ALLOC_HEAD_SIZE (12)

typedef struct {
    int sample_rate;
    int frame_size;
    int sample_bytes;
    int channel_num;
    int speech_mode;
} AudioStreamInfo;

typedef void(*FILTER_RESET_HANDLER)(void *st);

#endif
