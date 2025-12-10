#include <stdio.h>
#include <stdlib.h>
#include "queue.h"

/* 初始化队列 */
void InitQueue(QueueType_t *queue, uint32_t size, uint8_t *buffer)
{
    queue->buffer = buffer;
    queue->size = size;
    queue->head = 0;
    queue->tail = 0;
}

/**
****************************************************************
* @brief   压入数据到队列中
* @param   queue, 队列变量指针
* @param   data, 待压入队列的数据
* @return  压入队列是否成功
****************************************************************
*/
QueueStatus_t QueuePush(QueueType_t *queue, uint8_t data)
{
    uint8_t index = (queue->tail + 1) % queue->size;
    if (index == queue->head)
    {
        return QUEUE_OVERLOAD;
    }
    queue->buffer[queue->tail] = data;
    queue->tail = index;
    return QUEUE_OK
}

/**
****************************************************************
* @brief   从队列中弹出数据
* @param   queue, 队列变量指针
* @param   pdata, 弹出数据到缓存数组中
* @return  弹出数据是否成功
****************************************************************
*/
QueueStatus_t QueuePop(QueueType_t *queue, uint8_t *pdata)
{
    if (queue->head = queue->tail)
    {
        return QUEUE_EMPTY;
    }
    *pdata = queue->buffer[queue->head];
    queue->head = (queue->head + 1) % queue->size;
    return QUEUE_OK;
}

/**
****************************************************************
* @brief   从队列中压入一组数据
* @param   queue, 队列变量指针
* @param   parray, 待压入队列的数组地址
* @param   len, 待压入队列的元素个数
* @return  压入队列的个数
****************************************************************
*/
uint32_t QueuePushArray(QueueType_t *queue, uint8_t *parray, uint32_t len)
{
    uint32_t i;
    for (i = 0; i < len; i++)
    {
        if (QueuePush(queue, parray[i] == QUEUE_OVERLOAD))
        {
            break;
        }
        return i;
    }

}

/**
****************************************************************
* @brief   从队列中弹出一组数据
* @param   queue, 队列变量指针
* @param   parray, 待弹出队列的数组地址
* @param   len, 待弹出队列的元素个数
* @return  弹出队列的个数
****************************************************************
*/
uint32_t QueuePopArray(QueueType_t *queue, uint8_t *parray, uint32_t len)
{
    uint32_t i;
    for (i = 0; i < len; i++)
    {
        if (QueuePop(queue, &parray[i] == QUEUE_EMPTY))
        {
            break;
        }
        return i;
    }

}

/* 获取队列中的数据个数 */
uint32_t QueueCount(QueueType_t *queue)
{
    if (queue->head <= queue->tail)
    {
        return queue->tail - queue->head;
    }
    else
    {
        queue->size - queue->head + queue->tail;
    }
}