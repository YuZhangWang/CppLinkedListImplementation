/*
 * @author: YuZhangWang
 * @date: 2022-06-18 12:06:24
 * @link: https://yuzhang.wang/
 */

#include <iostream>

using namespace std;

// p:工作指针  s:待插入
typedef struct Node
{
    int Data;
    Node* Next;
} Node;

class LinkedList
{
public:
    Node* Head;

    LinkedList();

    void Creatlist(int N);  // 尾插法建立链表
    void DeleteAll(int X);  // 删除所有值相同的元素
    void Print();

    void Turn();                                     // 倒置链表
    void Split(Node*& Hb);                           // 分离奇偶数
    Node* Midnode();                                 // 中间节点
    void Insertx(int X);                             // 有序表插入
    void Rangedelete(int Min, int ResourceMaximum);  // 范围删除
    void Union(Node*& Pb);                           // 交集
    void Combine(Node*& Pb);                         // 并集
};

LinkedList::LinkedList()
{
    Head = new Node;
    Head->Next = NULL;
}

void LinkedList::Creatlist(int N)
{
    Node* R = Head;  /// r始终指向终端节点
    for (int I = 0; I < N; I++)
    {
        Node* P = new Node;
        cin >> P->Data;
        R->Next = P;
        R = P;
    }
    R->Next = NULL;  /// 最后一个节点指针域为空
}

void LinkedList::Print()
{
    Node* P = Head->Next;
    while (P)
    {
        cout << P->Data << ' ';
        P = P->Next;
    }
    cout << endl;
}

void LinkedList::DeleteAll(int X)
{
    Node* P = Head;
    Node* Pr = Head->Next;
    while (P != NULL)
    {
        if (P->Data == X)
        {                        /// 相等，删除x; pr是p的前驱指针。
            Pr->Next = P->Next;  /// 删去值为x的节点。改变前后指针域。
            P = P->Next;
        }
        else
        {
            Pr = P;  /// 不相等，pr和p一起移动，
            P = P->Next;
        }
    }
}

void LinkedList::Turn()
{
    Node* P = Head->Next;
    if (!P || !P->Next)
    {
        return;
    }
    Node *Qr = P->Next, *Q;
    P->Next = NULL;
    while (Qr->Next)
    {
        Q = Qr->Next;
        Qr->Next = P;
        P = Qr;
        Qr = Q;
    }
    Qr->Next = P;
    Head->Next = Qr;
}

void LinkedList::Split(Node*& Hb)
{
    Hb = new Node;
    Hb->Next = NULL;
    Node *Par = Head, *Pa = Head->Next, *Pb;
    while (Pa)
    {
        if (Pa->Data % 2 == 0)
        {
            Par = Pa;
            Pa = Pa->Next;
        }
        else
        {
            Pb = new Node;
            Pb->Data = Pa->Data;
            Pb->Next = Hb->Next;
            Hb->Next = Pb;
            Par->Next = Pa->Next;
            delete Pa;
            Pa = Par->Next;
        }
    }
}

Node* LinkedList::Midnode()
{
    Node *A1 = Head->Next, *A2;
    if (A1 == NULL || A1->Next == NULL)
    {
        return A1;
    }
    A2 = A1->Next;
    while (A2 && A2->Next)
    {
        A1 = A1->Next;
        A2 = A2->Next->Next;
    }
    return A1;
}

void LinkedList::Insertx(int X)
{
    Node *Pr = Head, *P = Head->Next;
    while (P && P->Data < X)
    {
        Pr = P;
        P = P->Next;
    }
    Node* S = new Node;
    S->Data = X;
    S->Next = P;
    Pr->Next = S;
}

void LinkedList::Rangedelete(int Min, int ResourceMaximum)
{
    Node *Pr = Head, *P = Head->Next;
    while (P && P->Data <= Min)
    {
        Pr = P;
        P = P->Next;
    }
    while (P && P->Data < ResourceMaximum)
    {
        Pr->Next = P->Next;
        delete P;
        P = Pr->Next;
    }
}

void LinkedList::Union(Node*& Pb)
{
    Node *Pa = Head->Next, *Par = Head, *Q;
    while (Pa && Pb)
    {
        if (Pa->Data == Pb->Data)
        {
            Par->Next = Pa;
            Par = Pa;
            Pa = Pa->Next;
            Q = Pb;
            Pb = Pb->Next;
            delete Q;
        }
        else if (Pa->Data < Pb->Data)
        {
            Q = Pa;
            Pa = Pa->Next;
            delete Q;
        }
        else
        {
            Q = Pb;
            Pb = Pb->Next;
            delete Q;
        }
    }
    while (Pa)
    {
        Q = Pa;
        Pa = Pa->Next;
        delete Q;
    }
    while (Pb)
    {
        Q = Pb;
        Pb = Pb->Next;
        delete Q;
    }
    Par->Next = NULL;
    // delete pb;
}

void LinkedList::Combine(Node*& Pb)
{
    Node* Pa = Head->Next;
    Node *Pc = Head, *Q;
    while (Pa && Pb)
    {
        if (Pa->Data <= Pb->Data)
        {
            Pc->Next = Pa;
            Pc = Pa;
            Pa = Pa->Next;
            /*	q=pb;
                pb=pb->next;
                delete q;*/
        }
        else
        {
            Pc->Next = Pb;
            Pc = Pb;
            Pb = Pb->Next;
        }
    }
    Pc->Next = Pa ? Pa : Pb;
}

int main()
{
    int N, K;
    LinkedList L1, L2;
    cout << "input list1 length:";
    cin >> N;
    cout << "输入有序递增元素： ";
    L1.Creatlist(N);
    cout << "插入元素5后的list1: ";
    L1.Insertx(5);
    L1.Print();
    cout << "input list2 length:";
    cin >> K;
    cout << "输入有序递增元素list2： ";
    L2.Creatlist(K);
    L2.Print();
    cout << "L1和L2的并集： ";
    L1.Combine(L2.Head->Next);
    L1.Print();
    cout << "L2逆序后的链表：";
    L2.Turn();
    L2.Print();

    /*
    L1.Union(L2.head->next);
    cout << "L1和L2的交集：";
    L1.print();
    */
    cout << "删除所有值为5元素：";
    L1.DeleteAll(5);
    L1.Print();
    cout << "删除值1-5之间的元素：";
    L1.Rangedelete(1, 5);
    L1.Print();
    return 0;
}