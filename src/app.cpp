//
// Created by elbus on 2026-11-03.
//

#include <iostream>

#include "Sequence.h"
#include "LinkedList.h"


void sequence_test();
void linked_list_test();

template <typename T>
static void print_sequence(const containers::Sequence<T>& seq);
template <typename T>
static void print_sequence_using_at( const containers::Sequence<T>& seq);
template <typename T>
static void present_out_of_range(containers::Sequence<T>& seq, size_t out_of_range_pos);
template <typename T>
static void print_sequence_size(const containers::Sequence<T>& seq);


template <typename T>
static void print_list_with_cursor(containers::LinkedList<T>& list);
template <typename T>
static void print_list_with_at(containers::LinkedList<T>& list);
template <typename T>
static void print_list_with_oper(containers::LinkedList<T>& list);

static void println();



int main() {

    std::cout << "Containers app\n"
                 << "============================" << std::endl;

    // Test of Sequence<int>.
    println();
    sequence_test();

    // Test of LinkedList<int>
    println();
    linked_list_test();

    println();
    std::cout << "---\nContainers tests finished." << std::endl;

    println();
    return 0;
}

template <typename T>
static void print_sequence(const containers::Sequence<T>& seq) {
    // Print seq content using [] operator.
    for (size_t i = 0; i < seq.size(); i++) {
        std::cout << seq[i];
        if (i < seq.size() - 1) {
            std::cout << ", ";
        }
    }
    println();
}

template <typename T>
static void print_sequence_using_at( const containers::Sequence<T>& seq) {
    // Print seq content using at() member function.
    for (size_t i = 0; i < seq.size(); i++) {
        std::cout << seq.at(i);
        if (i < seq.size() - 1) {
            std::cout << ", ";
        }
    }
    println();
}


template <typename T>
void print_sequence_size(const containers::Sequence<T>& seq) {
    std::cout << "seq.size() = " << seq.size() << std::endl;
}

template <typename T>
void present_out_of_range(containers::Sequence<T>& seq, size_t out_of_range_pos) {
    std::cout << "seq[" << out_of_range_pos << "] = " << seq[out_of_range_pos] << std::endl;
    try {
        std::cout << "seq.at(" << out_of_range_pos << ") = " << seq.at(out_of_range_pos) << std::endl;
    } catch (std::out_of_range& e) {
        std::cout << e.what() << " Index = " << out_of_range_pos << std::endl;
    }
}

void sequence_test() {
    std::cout << "Sequence test\n"
             << "--------------------------"<< std::endl;

    // 1. Create sequence object.
    containers::Sequence<int> seq = containers::Sequence<int>();

    // 2. Add elements from 0 to 9
    for (int i = 0; i < 10; i++) {
        seq.push_back(i);
    }

    // 3. Print sequence content.
    print_sequence(seq);
    print_sequence_using_at(seq);
    // 4. Print sequence size.
    print_sequence_size(seq);

    // 5. Erase elements 3rd, 5th and 7th elements.
    println();
    std::cout << "Erasing elements" << std::endl;
    seq.erase(6);
    seq.erase(4);
    seq.erase(2);

    // 6. Print sequence content.
    print_sequence_using_at(seq);
    print_sequence_size(seq);

    // 7. Add 10 in the beginning of the sequence.
    println();
    std::cout << "Insert new elements" << std::endl;
    seq.insert(0, 10);
    // 8. Print sequence content.
    print_sequence_using_at(seq);

    // 9. Add 20 into the middle of the sequence.
    const size_t middle_pos = seq.size() / 2;
    seq.insert(middle_pos, 20);
    // 10. Print sequence content.
    print_sequence_using_at(seq);

    // 11. Add 30 into the end of the sequence.
    println();
    std::cout << "Add 30 to the end of seq" << std::endl;
    seq.push_back(30);
    // 12. Print sequence content.
    print_sequence_using_at(seq);

    // An example of the case where index is out of range of the sequence.
    println();
    std::cout << "Access to an element by index out of range" << std::endl;
    present_out_of_range(seq, 25);
}

void linked_list_test() {
    std::cout << "Linked List test\n"
             << "--------------------------"<< std::endl;

    // 1. Create LinkedList object.
    containers::LinkedList<int> list = containers::LinkedList<int>();
    // 2. Add elements from 0 to 9 into the linked list.
    for (int i = 0; i < 10; i++) {
        list.push_back(i);
    }

    // 3. Print the content of the list.
    // 3.1 Using Cursor.
    std::cout << "Print list content with Cursor class:" << std::endl;
    print_list_with_cursor<int>(list);
    // 3.2 Using at member function at().
    print_list_with_at<int>(list);
    // 3.3 Using [] operator.
    print_list_with_oper<int>(list);

    // 4. Print the size of the list.
    std::cout << "Size (using size_ property): " << list.size(true) << std::endl;
    std::cout << "Size (not using size_ property): " << list.size(false) << std::endl;

    println();
    // 5. Erase elements: 3rd, 5th and 7th .
    std::cout << "Erasing elements:" << std::endl;
    // 5.1. The 7th.
    list.erase(6);
    list.erase(4);
    list.erase(2);
    // 6. Print the content of the list.
    print_list_with_cursor<int>(list);

    println();
    // 7. Insert 10 in to the head of list.
    std::cout << "Insert new elements:" << std::endl;
    list.insert(0, 10);
    // 8. Print the content of the list.
    print_list_with_cursor<int>(list);

    // 9. Insert 20 into the middle of the list
    const size_t middle_pos = list.size(true) / 2;
    list.insert(middle_pos, 20);
    // 10. Print the content of the list.
    print_list_with_cursor(list);

    // 11. Add 30 onto the end of list.
    list.insert(list.size(true), 30);
    print_list_with_cursor(list);
}


template <typename T>
static void print_list_with_cursor(containers::LinkedList<T>& list) {
    containers::Cursor<T> cursor = list.get_cursor();
    bool is_item_printed = false;
    const auto separator = ", ";
    while (cursor.next()) {
        if (is_item_printed) {
            std::cout << separator;
        }
        std::cout << cursor.value();
        is_item_printed = true;
    }
    std::cout << std::endl;
}

template <typename T>
static void print_list_with_at(containers::LinkedList<T>& list) {
    std::cout << "Print list content with at() method:" << std::endl;

    for (size_t i = 0; i < list.size(true); i++) {
        std::cout << list.at(i);
        if (i < list.size(true) - 1) {
            std::cout << ", ";
        }
    }
    println();
}

template <typename T>
static void print_list_with_oper(containers::LinkedList<T>& list) {
    std::cout << "Print list content with [] operator method:" << std::endl;

    for (size_t i = 0; i < list.size(true); i++) {
        std::cout << list[i];
        if (i < list.size(true) - 1) {
            std::cout << ", ";
        }
    }
    println();
}



// Useful Functions
void println() {
    std::cout << std::endl;
}

