#include <iostream>
#include <catch2/catch_session.hpp>
#include <catch2/catch_test_macros.hpp>

struct ListNode
{
public:
    ListNode(int value, ListNode* prev = nullptr, ListNode* next = nullptr)
        : value(value), prev(prev), next(next)
    {
        if (prev != nullptr) prev->next = this;
        if (next != nullptr) next->prev = this;
    }

public:
    int value;
    ListNode* prev;
    ListNode* next;
};


class List
{
public:
    List()
        : m_head(new ListNode(static_cast<int>(0))), m_size(0),
        m_tail(new ListNode(0, m_head))
    {
    }

    virtual ~List()
    {
        Clear();
        delete m_head;
        delete m_tail;
    }

    bool Empty() { return m_size == 0; }

    unsigned long Size() { return m_size; }

    void PushFront(int value)
    {
        new ListNode(value, m_head, m_head->next);
        ++m_size;
    }

    void PushBack(int value)
    {
        new ListNode(value, m_tail->prev, m_tail);
        ++m_size;
    }

    int PopFront()
    {
        if (Empty()) throw std::runtime_error("list is empty");
        auto node = extractPrev(m_head->next->next);
        int ret = node->value;
        delete node;
        return ret;
    }

    int PopBack()
    {
        if (Empty()) throw std::runtime_error("list is empty");
        auto node = extractPrev(m_tail);
        int ret = node->value;
        delete node;
        return ret;
    }

    void Clear()
    {
        auto current = m_head->next;
        while (current != m_tail)
        {
            current = current->next;
            delete extractPrev(current);
        }
    }

private:
    ListNode* extractPrev(ListNode* node)
    {
        auto target = node->prev;
        target->prev->next = target->next;
        target->next->prev = target->prev;
        --m_size;
        return target;
    }

private:
    ListNode* m_head;
    ListNode* m_tail;
    unsigned long m_size;
};

// Задание 1
TEST_CASE("test Empty, Size, Clear", "[ESC]")
{
    List myList;
    
    SECTION("Empty, Size")
    {
        CHECK(myList.Empty() == true);
        CHECK(myList.Size() == 0);

        myList.PushBack(42);
        CHECK(myList.Empty() == false);
        CHECK(myList.Size() == 1);

        myList.PushFront(69);
        CHECK(myList.Size() == 2);
    }

    SECTION("Clear")
    {
        myList.PushBack(67);
        myList.PushBack(52);

        myList.Clear();
        CHECK(myList.Empty() == true);
        CHECK(myList.Size() == 0);
    }
}

// Задание 2
TEST_CASE("test PushBack, PushFront, PopBack, PopFront", "[PPPP]")
{
    List myList;

    myList.PushBack(5);
    myList.PushBack(6);
    CHECK(myList.Size() == 2);
    CHECK(myList.PopBack() == 6);
    CHECK(myList.Size() == 1);

    myList.PushFront(4);
    CHECK(myList.Size() == 2);
    CHECK(myList.PopFront() == 4);
    CHECK(myList.Size() == 1);
    myList.PopFront();

    REQUIRE_THROWS_AS(myList.PopBack(), std::runtime_error);
    REQUIRE_THROWS_AS(myList.PopFront(), std::runtime_error);
}