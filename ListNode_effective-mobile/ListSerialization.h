#pragma once

#include <string>

#define INDEX_NONE -1

struct ListNode
{                               // ListNode модифицировать нельзя
    ListNode*   prev = nullptr; // указатель на предыдущий элемент или nullptr
    ListNode*   next = nullptr;
    ListNode*   rand = nullptr; // указатель на произвольный элемент данного списка, либо `nullptr`
    std::string data;           // произвольные пользовательские данные
};

class ListSerialization
{
public:
    ~ListSerialization();

    // Return index of added node
    int Add(std::string AddData);

    // Return INDEX_NONE if node not found or Node == nullptr
    int GetListNodeIndex(ListNode* Node) const;

    void SetRandByIndex(size_t ListNodeIndex, size_t RandNodeIndex);
    int  GetSize() const;

    std::string Serialize() const;

protected:
    void      RemoveAllListNodes();
    void      RemoveHeadListNode();
    void      SetRand(ListNode* Node, ListNode* RandNode);
    ListNode* GetLastListNode() const;
    ListNode* GetNextListNode(ListNode* CurrentListNode) const;
    ListNode* GetPrevListNode(ListNode* CurrentListNode) const;
    ListNode* GetListNodeByIndex(size_t ListNodeIndex) const;

private:
    ListNode* HeadListNode = nullptr;
};