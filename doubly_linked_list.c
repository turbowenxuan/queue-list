#include <stdio.h> 
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

/**
***********************************************************
* @brief 定义一个温湿度传感器链表，包括id 温湿度
* @param
* @return 
***********************************************************
*/
typedef struct TempHumiListNode_t
{
    uint8_t id;
    uint8_t humi;
    float temp;
    struct TempHumiListNode_t *next;
    struct TempHumiListNode_t *prev;
} TempHumiListNode;

/**
***********************************************************
* @brief 对双向循环链表进行初始化
* @param
* @return 返回头节点指针
***********************************************************
*/
TempHumiListNode *InitSensorList(void)
{
    /* 分配内存空间 */
    TempHumiListNode *header = (TempHumiListNode *)malloc(sizeof(TempHumiListNode));          
    /* 如果申请失败则返回NULL */
    if (header == NULL)
    {
        return NULL;
    }
    header->id = 0;
    header->next = header;
    header->prev = header;
    return header;
}

/**
***********************************************************
* @brief 添加节点
* @param oldNode:老节点
* @param newNode:待添加的新节点
* @return 
***********************************************************
*/
void AddNode(TempHumiListNode *oldNode, TempHumiListNode *newNode)
{
    newNode->next = oldNode->next;
    newNode->prev = oldNode;
    oldNode->next->prev = newNode;
    oldNode->next = newNode;
    
}

/**
***********************************************************
* @brief 在头节点后添加节点
* @param header:头节点
* @param nnode:待添加的新节点
* @return 
***********************************************************
*/
void AddNodeToHead(TempHumiListNode *header, TempHumiListNode *node)
{
    AddNode(header, node);
}

/**
***********************************************************
* @brief 将节点添加至尾部
* @param header:头节点
* @param nnode:待添加的新节点
* @return 
***********************************************************
*/
void AddNodeToTail(TempHumiListNode *header, TempHumiListNode *node)
{
    /* header->prev：指向尾节点 */
    AddNode(header->prev, node);
}

/**
***********************************************************
* @brief 发现一个节点
* @param 
* @return 返回这个节点
***********************************************************
*/
TempHumiListNode *FindTempHumiSensor(void)
{
    /* 分配内存空间 */
    TempHumiListNode *node = (TempHumiListNode *)malloc(sizeof(TempHumiListNode));
    if (node == NULL)
    {
        return NULL;
    }
    /* 静态局部变量，只初始化一次 */
    static uint8_t id = 100;
    node->id = id;
    id--;
    node->temp = 20.5f;
    node->humi = 40;
    return node;
}

/**
***********************************************************
* @brief 打印节点数据id temp humi
* @param header：头节点
* @return 
***********************************************************
*/
void PrintSensorData(TempHumiListNode *header)
{
    /* 定义一个节点，指向头节点的下一个节点 */
    TempHumiListNode *current = header->next;

    printf("\n**********print begin****************\n");
    /* 如果current == header说明只有一个头节点  */
    if (current == header)
    {
        printf("List has no node\n");
        return;
    }

    while (current != header)
    {
        printf("\n sensoir id = %d, temp = %.1f, humi = %d.\n",
                current->id, current->temp, current->humi);
        current = current->next;
    }
    printf("\n**********print end****************\n");
}

/**
***********************************************************
* @brief 删除节点
* @param node：要删除的这个节点
* @return 
***********************************************************
*/
void DelNode(TempHumiListNode *node)
{
    node->prev->next = node->next;
    node->next->prev = node->prev;
}

/**
***********************************************************
* @brief 删除这个节点
* @param header：头节点
* @param id:这个节点对应的id号
* @return 
***********************************************************
*/
void DelSensorNode(TempHumiListNode *header, uint8_t id)
{
    TempHumiListNode *current;
    current = header->next;

    while (current != header)
    {
        /* 每个节点都对应一个id号，如果找到这个id号，则退出循环 */
        if (current->id == id)
        {
            break;
        }
        /* 没找到则指向下一个节点 */
        current = current->next;
    }

    /* 如果找了一圈回到了头节点，则没有找到这个节点 */
    if (current == header)
    {
        printf("can't find this sensor %d.\n", id);
    }
    DelNode(current);
    /* 删除完要释放空间 */
    free(current);
    /* 避免野指针 */
    current = NULL;
}

/************ 开始测试 ************/
static TempHumiListNode *g_header;

int main(void)
{
    /* 初始化 */
    g_header = InitSensorList();
    /* 如果为空则申请失败 */
    if (g_header ==NULL)
    {
        return -1;
    }

    /* 定义一个节点 */
    TempHumiListNode *node;
    for (uint8_t i = 0; i < 3; i++)
    {
        node = FindTempHumiSensor();
        /* 如果申请失败则继续申请 */
        if (node == NULL)
        {
            continue;
        }
        /* 添加至头部 */
        AddNodeToHead(g_header, node);
    }
    PrintSensorData(g_header);

    node = FindTempHumiSensor();
	AddNodeToTail(g_header, node);
	PrintSensorData(g_header);	
	
	node = FindTempHumiSensor();
	AddNodeToHead(g_header, node);
	PrintSensorData(g_header);	
	
	DelSensorNode(g_header, 97);
	DelSensorNode(g_header, 96);
	PrintSensorData(g_header);	
}
/*************结束测试 ************/