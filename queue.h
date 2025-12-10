#ifndef _QUEUE_H
#define _QUEUE_H

#include <stdint.h>
#include <stdlib.h>

typedef struct 
{
    uint32_t head;
    uint32_t tail;
    uint32_t size;
    uint8_t *buffer;
} QueueType_t;

typedef enum
{
    QUEUE_OK,
    QUEUE_ERROR,
    QUEUE_OVERLOAD,
    QUEUE_EMPTY
} QueueStatus_t;


#endif
