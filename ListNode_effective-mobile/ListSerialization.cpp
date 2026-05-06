#include "ListSerialization.h"
#include <format>

ListSerialization::~ListSerialization()
{
    RemoveAllListNodes();
}

int ListSerialization::Add(std::string AddData)
{
    auto NewListNode  = new ListNode;
    NewListNode->data = AddData;
    if (!HeadListNode)
    {
        HeadListNode = NewListNode;
        return 0;
    }

    auto LastListNode = GetLastListNode();
    if (!LastListNode)
    {
        HeadListNode = NewListNode;
        return 0;
    }

    LastListNode->next = NewListNode;
    NewListNode->prev  = LastListNode;

    return GetSize() - 1;
}

void ListSerialization::SetRandByIndex(size_t ListNodeIndex, size_t RandNodeIndex)
{
    SetRand(GetListNodeByIndex(ListNodeIndex), GetListNodeByIndex(RandNodeIndex));
}

int ListSerialization::GetSize() const
{
    if (!HeadListNode)
        return 0;

    auto CurrentListNode = HeadListNode;
    int Size = 1;

    while (CurrentListNode = GetNextListNode(CurrentListNode))
        ++Size;

    return Size;
}

std::string ListSerialization::Serialize() const
{
    if (!HeadListNode)
        return {};

    std::string Result;

    ListNode* CurrentListNode = HeadListNode;
    while (true)
    {
        auto CurrentListNodeRandIndex = GetListNodeIndex(CurrentListNode->rand);

        Result += std::format("{};{}\n", CurrentListNode->data, CurrentListNodeRandIndex);

        auto NextListNode = GetNextListNode(CurrentListNode);
        if (!NextListNode)
            break;

        CurrentListNode = NextListNode;
    }
    return Result;
}

void ListSerialization::RemoveAllListNodes()
{
    while (auto CurrentListNode = HeadListNode)
        RemoveHeadListNode();
}

void ListSerialization::RemoveHeadListNode()
{
    if (!HeadListNode)
        return;

    auto NextListNode = GetNextListNode(HeadListNode);
    delete HeadListNode;
    HeadListNode = NextListNode;
}

void ListSerialization::SetRand(ListNode* Node, ListNode* RandNode)
{
    if (!Node)
        return;

    if (!RandNode)
    {
        Node->rand = nullptr;
        return;
    }

    Node->rand = RandNode;
}

ListNode* ListSerialization::GetLastListNode() const
{
    if (!HeadListNode)
        return nullptr;

    auto CurrentListNode = HeadListNode;
    while (auto NextListNode = GetNextListNode(CurrentListNode))
        CurrentListNode = NextListNode;

    return CurrentListNode;
}

ListNode* ListSerialization::GetNextListNode(ListNode* CurrentListNode) const
{
    if (!CurrentListNode)
        return nullptr;

    return CurrentListNode->next;
}

ListNode* ListSerialization::GetPrevListNode(ListNode* CurrentListNode) const
{
    if (!CurrentListNode)
        return nullptr;

    return CurrentListNode->prev;
}

ListNode* ListSerialization::GetListNodeByIndex(size_t ListNodeIndex) const
{
    if (!HeadListNode)
        return nullptr;

    ListNode* ResultListNode = HeadListNode;
    size_t CurrentIndex = 0;
    while (true)
    {
        if (CurrentIndex == ListNodeIndex)
            break;

        auto NextListNode = GetNextListNode(ResultListNode);
        if (!NextListNode)
            return nullptr;

        ResultListNode = NextListNode;
        ++CurrentIndex;
    }

    return ResultListNode;
}

int ListSerialization::GetListNodeIndex(ListNode* Node) const
{
    if (!HeadListNode)
        return INDEX_NONE;

    ListNode* CurrentListNode = HeadListNode;
    int CurrentIndex = 0;
    while (CurrentListNode)
    {
        if (CurrentListNode == Node)
            return CurrentIndex;

        CurrentListNode = GetNextListNode(CurrentListNode);
        ++CurrentIndex;
    }

    return INDEX_NONE;
}
