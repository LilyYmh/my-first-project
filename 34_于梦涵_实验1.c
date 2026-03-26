//
// Created by Peony on 25-10-9.
//
#include <stdatomic.h>
#include<stdio.h>
#include<stdlib.h>
#include<string.h>


typedef struct HNode
{
    char	roomN[7];	//客房名称
    float   Price;		//标准价格
    float   PriceL;	    //入住价格(默认值=标准价格*80%)
    int	    Beds;		//床位数Beds
    char	State[50];	//入住状态(值域："空闲"、"入住"、"预订"，默认值为"空闲")
    struct HNode  *next;	//指针域
}Hotel, *HLink;


HLink Build(){
        HLink rear,p,L;//声明链表的尾结点和头节点
        FILE *infile;//文件指针
        infile=fopen("studata.txt","r");//读取文本文件数据时需要先打开文本文件，读取结束后再关闭

        if (!infile) {
            printf("数据输入文件没找到!\n");
            exit(1);
        }

        L=(HLink)malloc(sizeof(Hotel));//L=new Hotel C++,创建头节点

        rear=L;//空表的头节点和尾结点相同
    //依次从文本文件中读取结点数据(客房名称 标准价格 床位数），链表的尾插法。
        while(!feof(infile))	//判断是否读取到文件结尾
        {
            p=(HLink)malloc(sizeof(Hotel)); //C语言，创建新结点
            fscanf(infile,"%s%f%d\n",p->roomN,&p->Price,&p->Beds);//从文件中逐行读取房型p->roomN、标准价格p->Price和床位数p->Beds
            p->PriceL=p->Price*0.8;
            strcpy(p->State,"空闲");
            rear->next=p;
            rear=p;//将rear指向新插入的节点
        }
        rear->next=NULL;
        fclose(infile);//读取文本文件结束后关闭文件
        return L;
}


void Output(HLink L)
{
    HLink p=L->next;
    if (!p)
    {
        printf("数据为空！");
        exit(1);
    }
    while (p!=NULL)
    {
        printf("房型：%s\n", p->roomN);
        printf("标准价格：%.2f\n", p->Price);
        printf("入住价格：%.2f\n", p->PriceL);
        printf("床位数：%d\n", p->Beds);
        printf("状态：%s\n", p->State);
        printf("-------------------\n");

        p=p->next;
    }

}

int Find(HLink H,char *roomN)
{
    if (!H)   printf("住房信息尚未统计，请先汇总住房信息");
    printf("请输入你要查询的客房类型\n");
    scanf("%s",roomN);
    HLink p=H->next;
    int i=1;
    while (p!=NULL)
    {
        if (strcmp(p->roomN,roomN)==0)
        {
            return i;
        }
        p=p->next;
        i++;
    }
    return 0;//遍历结束未找到，返回0
}

void updateH(HLink H, int beds, char *state)//将床位数为beds的客房入住状态改为state。提示：用strcpy()字符串拷贝函数；
{
    if (!H)     printf("住房信息尚未统计，请先汇总住房信息");
    printf("请输入你要更改的客房状态：\n");
    scanf("%s",state);
    printf("请输入你所在客房的床位数：\n");
    scanf("%d",&beds);
    HLink p=H->next;
    while(p!=NULL)
    {
        if (p->Beds==beds)
        {
           strcpy(p->State,state);
        }
        p=p->next;
    }
    printf("修改完成，结果如下\n");
    Output(H);
}

void Add(HLink H)//将该链表中未入住的客房入住价格均加价20%
{
    HLink p=H;
    char state[5]="入住";
    while (p!=NULL)
    {
        if (strcmp(p->State,state)!=0)//strcmp==0是两个字符串相等
        {
            p->PriceL=p->PriceL*1.2;
        }
        p=p->next;
    }
    printf("加价完成，结果如下。欢迎下次光临哦~\n");
    Output(H);
}

HLink FirstH(HLink H) {
    if (H == NULL) {
        printf("链表为空！\n");
        return NULL;
    }

    HLink maxPrev = NULL;    // 最高价格节点的前驱
    HLink maxNode = H;      // 最高价格节点
    HLink prev = NULL;       // 当前节点的前驱
    HLink current = H;      // 当前节点

    // 遍历寻找价格最高的节点
    while (current != NULL) {
        if (current->PriceL > maxNode->PriceL) {
            maxNode=current;
            maxPrev=prev;
        }
        prev=current;
        current=current->next;
    }

    // 从链表中删除最高价格节点
    if (maxPrev == NULL) {
        // 最高价格节点是头节点
        H=maxNode->next;
    } else {
        // 最高价格节点在中间或末尾
        maxPrev->next=maxNode->next;
    }

    maxNode->next = NULL;  // 断开与原链表的连接
    return maxNode;
}

void MoveKto1(HLink H, int k) {
    if (H == NULL || k <= 0) {
        printf("参数错误！\n");
        return;
    }

    HLink fast = H;  // 快指针
    HLink slow = H;  // 慢指针
    HLink prevSlow = NULL;  // 慢指针的前驱

    // 快指针先走k步
    for (int i = 0; i < k; i++) {
        if (fast == NULL) {
            printf("k值超过链表长度！\n");
            return;
        }
        fast = fast->next;
    }

    // 快慢指针同时前进，直到快指针到达末尾
    while (fast != NULL) {
        prevSlow = slow;
        slow = slow->next;
        fast = fast->next;
    }

    // 此时slow指向倒数第k个节点
    if (prevSlow == NULL) {
        // 倒数第k个节点就是头节点，无需移动
        return;
    }

    // 从原位置删除该节点
    prevSlow->next = slow->next;

    // 将该节点移动到首位
    slow->next = H;
    H = slow;

    printf("已将倒数第%d个节点移动到首位\n", k);
}

void ReverseN2(HLink H) {
    if (H == NULL || H->next == NULL) {
        return;  // 空链表或只有一个节点
    }

    // 使用快慢指针找到中间节点
    HLink slow = H;    // 慢指针
    HLink fast = H;    // 快指针
    HLink prevSlow = NULL;  // 慢指针的前驱

    while (fast != NULL && fast->next != NULL) {
        prevSlow = slow;
        slow = slow->next;
        fast = fast->next->next;
    }

    // slow现在指向中间节点（或中间偏后的节点）
    HLink middle = slow;

    // 反转中间节点之后的部分
    HLink prev = NULL;
    HLink current = middle->next;
    HLink next = NULL;

    while (current != NULL) {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }

    // 连接反转后的部分
    middle->next = prev;

    printf("已反转中间节点之后的部分\n");
}

void SortPriceL(HLink H) {
    if (H == NULL || H->next == NULL) {
        return;  // 空链表或只有一个节点
    }

    int swapped;
    HLink ptr1;
    HLink lptr = NULL;

    // 使用冒泡排序
    do {
        swapped = 0;
        ptr1 = H;

        while (ptr1->next != lptr) {
            // 比较入住价格
            if (ptr1->PriceL > ptr1->next->PriceL ||
                // 如果价格相同，比较客房名称
                (ptr1->PriceL == ptr1->next->PriceL &&
                 strcmp(ptr1->roomN, ptr1->next->roomN) > 0)) {

                // 交换节点数据（简单方法）
                // 实际项目中建议交换节点指针
                Hotel temp = *ptr1;
                *ptr1 = *(ptr1->next);
                *(ptr1->next) = temp;

                // 恢复next指针
                HLink tempNext = ptr1->next->next;
                ptr1->next->next = temp.next;
                ptr1->next = tempNext;

                swapped = 1;
                 }
            ptr1 = ptr1->next;
        }
        lptr = ptr1;
    } while (swapped);

    printf("已按(入住价格, 客房名称)升序排序\n");
}

void upBed(HLink H, int beds) {
    // 创建新节点
    HLink newNode = (HLink)malloc(sizeof(Hotel));
    if (newNode == NULL) {
        printf("内存分配失败！\n");
        return;
    }

    printf("请输入新客房的名称: ");
    scanf("%s", newNode->roomN);
    printf("请输入标准价格: ");
    scanf("%f", &newNode->Price);
    printf("请输入入住价格: ");
    scanf("%f", &newNode->PriceL);
    newNode->Beds = beds;
    printf("请输入入住状态: ");
    scanf("%s", newNode->State);
    newNode->next = NULL;

    // 创建三个子链表
    HLink greaterHead = NULL, greaterTail = NULL;  // 床位数 > beds
    HLink equalHead = NULL, equalTail = NULL;      // 床位数 == beds（只有新节点）
    HLink lessHead = NULL, lessTail = NULL;        // 床位数 <= beds

    // 新节点放入equal链表
    equalHead = newNode;
    equalTail = newNode;

    // 遍历原链表，分割节点
    HLink current = H;
    while (current != NULL) {
        HLink next = current->next;
        current->next = NULL;

        if (current->Beds > beds) {
            // 添加到greater链表
            if (greaterHead == NULL) {
                greaterHead = current;
                greaterTail = current;
            } else {
                greaterTail->next = current;
                greaterTail = current;
            }
        } else {
            // 添加到less链表
            if (lessHead == NULL) {
                lessHead = current;
                lessTail = current;
            } else {
                lessTail->next = current;
                lessTail = current;
            }
        }
        current = next;
    }

    // 连接三个子链表
    HLink newHead = NULL;
    HLink newTail = NULL;

    // 连接greater -> equal -> less
    if (greaterHead != NULL) {
        newHead = greaterHead;
        newTail = greaterTail;
    }

    if (equalHead != NULL) {
        if (newHead == NULL) {
            newHead = equalHead;
        } else {
            newTail->next = equalHead;
        }
        newTail = equalTail;
    }

    if (lessHead != NULL) {
        if (newHead == NULL) {
            newHead = lessHead;
        } else {
            newTail->next = lessHead;
        }
    }

    H = newHead;
    printf("已插入新节点并重新组织链表\n");
}
int main()
{
    HLink L = Build();  // 接收返回的链表头指针

    printf("=== 初始客房信息 ===\n");
    Output(L);

    // (3) 查找函数测试
    printf("\n=== (3) 查找客房 ===\n");
    char roomN[7];
    int pos = Find(L, roomN);
    if (pos >= 1) {
        printf("房间'%s'在链表中的位置是：%d\n", roomN, pos);
    } else {
        printf("该客房不存在\n");
    }

    // (4) 更新客房状态
    printf("\n=== (4) 更新客房状态 ===\n");
    int beds;
    char state[5];
    updateH(L, beds, state);

    // (5) 未入住客房加价20%
    printf("\n=== (5) 未入住客房加价20%% ===\n");
    Add(L);

    // (6) 删除并返回价格最高的客房
    printf("\n=== (6) 入住价格最高的客房 ===\n");
    HLink maxRoom = FirstH(L);
    if (maxRoom != NULL) {
        printf("入住价格最高的客房信息：\n");
        printf("客房名称：%s\n", maxRoom->roomN);
        printf("标准价格：%.2f\n", maxRoom->Price);
        printf("入住价格：%.2f\n", maxRoom->PriceL);
        printf("床位数：%d\n", maxRoom->Beds);
        printf("状态：%s\n", maxRoom->State);
        free(maxRoom); // 释放内存
    }
    printf("删除最高价格客房后的链表：\n");
    Output(L);

    // (7) 移动倒数第k个节点到首位
    printf("\n=== (7) 移动倒数第k个节点到首位 ===\n");
    int k;
    printf("请输入k值：");
    scanf("%d", &k);
    MoveKto1(L, k);
    Output(L);

    // (8) 反转中间节点之后的部分
    printf("\n=== (8) 反转中间节点之后的部分 ===\n");
    ReverseN2(L);
    Output(L);

    // (9) 按价格和名称排序
    printf("\n=== (9) 按价格和名称排序 ===\n");
    SortPriceL(L);
    Output(L);

    // (10) 插入新节点并重新组织链表
    printf("\n=== (10) 插入新节点并重新组织链表 ===\n");
    int newBeds;
    printf("请输入新客房的床位数：");
    scanf("%d", &newBeds);
    upBed(L, newBeds);
    Output(L);

    // 释放链表内存
    HLink p = L;
    while (p != NULL) {
        HLink temp = p;
        p = p->next;
        free(temp);
    }

    return 0;
}