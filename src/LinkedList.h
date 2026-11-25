//
// Created by elbus on 2026-11-09.
//
#pragma once
namespace containers {

    template <typename T>
    class ILinkedList {
    protected:
        ~ILinkedList() = default;
    public:
        virtual void push_back(T value) = 0;
        virtual void push_front(T value) = 0;
        virtual void insert(size_t pos, T value) = 0;
        virtual T erase(size_t pos) = 0;
        virtual size_t size(bool use_prop) const = 0;

        virtual T at(size_t pos) const = 0;
    };

    /**
     * A class representing an element of a linked list.
     * It has value, and two pointers to its parent and child elements.
     */
    template <typename T>
    struct Item {
        T value;
        Item* parent;
        Item* child;

        Item() : parent(nullptr), child(nullptr) { };
        explicit Item(T value) : value(value), parent(nullptr), child(nullptr) { }
    };

    /**
     * A class designed for sequential traversal of a linked list.
     * It has next() method to get next element in the list.
     */
    template  <typename T>
    class Cursor {
    public:
        Cursor() : start_item_(nullptr) {}
        Cursor(Item<T> * start_item) : start_item_(start_item) {}

        bool next() {
            // Check the case where start_item_ is nullptr.
            if (start_item_ == nullptr) return false;

            if (cur_item_ == nullptr) {
                cur_item_ = start_item_;
                return  true;
            } else {
                if (cur_item_->child != nullptr) {
                    cur_item_ = cur_item_->child;
                    return true;
                } else {
                    return  false;
                }
            }
        }

        T value() const {
            return cur_item_->value;
        }

    private:
        Item<T>* cur_item_ = nullptr;
        Item<T>* start_item_ = nullptr;
    };

    template <typename T>
    class LinkedList : public ILinkedList<T> {

    public:
        LinkedList() = default;
        virtual ~LinkedList();

        void push_back(T value) override;
        void push_front(T value) override;
        void insert(size_t pos, T value) override;
        T erase(size_t pos) override;

        size_t size(bool use_prop) const override;

        T at(size_t pos) const override;

        Cursor<T> get_cursor() {
            return Cursor<T>(first_item_);
        }

    private:
        size_t size_ = 0;

        Item<T>* first_item_ = nullptr;
        Item<T>* last_item_ = nullptr;

        Item<T>* get_item_by_pos(size_t pos);
    };

    template<typename T>
    LinkedList<T>::~LinkedList() {
        if (first_item_ == nullptr) return;

        Item<T>* curItem = first_item_;
        do {
            Item<T>* nextItem = curItem->child;
            delete curItem;
            curItem = nextItem;
        } while (curItem != nullptr);

        first_item_ = nullptr;
        last_item_ = nullptr;
    }


    //////////////////////////////////////////////
    ///
    /// Implementation of the LinkedList Members
    ///
    //////////////////////////////////////////////
    template<typename T>
    void LinkedList<T>::push_back(T value) {
        // Create Item*.
        Item<T>* newItem = new Item<T>(value);

        // set first_item_ as newItem if first_item_ is null.
        if (first_item_ == nullptr) {
            first_item_ = newItem;
        }

        // set last_item_.
        if (last_item_ == nullptr) {
            // Case 1 : The list is empty.
            last_item_ = newItem;
        } else {
            // Case 2. List already has items.
            last_item_-> child = newItem;
            newItem->parent = last_item_;
            last_item_ = newItem;
        }
        size_++;
    }

    template<typename T>
    void LinkedList<T>::push_front(T value) {
        if (first_item_ == nullptr) {
            first_item_ = new Item<T>(value);
        } else {
            Item<T>* newItem = new Item<T>(value);
            first_item_->parent = newItem;
            newItem->child = first_item_;
            first_item_ = newItem;
        }
        size_++;
    }

    template<typename T>
    void LinkedList<T>::insert(size_t pos, T value) {
        // 1. Case when element is inserted into the empty list to the position 0.
        // It is like add the first element.
        if (size_ == 0 && pos == 0) {
            push_back(value);
            return;
        }

        // 2. Case when client want to add element onto the end of the list.
        // It is operation is like push_back.
        if (pos == size_) {
            push_back(value);
            return;
        }

        // 3. Case insert into the start of the list.
        if (pos == 0) {
            auto newItem = new Item<T>(value);
            push_front(value);
            return;
        }

        // 4. Case when pos is out of the range. Throw exception.
        if (pos >= size_) {
            throw std::out_of_range("LinkedList<T>::insert");
        }

        // 5. Common case: insert element onto the middle list.
        Item<int> * found_item = get_item_by_pos(pos);

        // 5.1 Case where the element is not found by pos.
        if (found_item == nullptr) {
            throw std::out_of_range("LinkedList<T>::insert");
        }

        auto* newItem = new Item<T>(value);
        // Set the parent and the  child of the new element.
        newItem->parent = found_item->parent;
        newItem->child = found_item;
        // Set the new element as the child of parent of the found element.
        found_item->parent->child = newItem;
        // Set the new element as the parent of the found element.
        found_item->parent = newItem;

        size_++;
    }

    template<typename T>
    T LinkedList<T>::erase(const size_t pos) {
        if (pos >= size_) {
            throw std::out_of_range("LinkedList<T>::erase");
        }
        if (first_item_ == nullptr) {
            throw std::out_of_range("LinkedList<T>::erase");
        }

        Item<int> * found_item = get_item_by_pos(pos);

        if (found_item == nullptr) {
            throw std::out_of_range("LinkedList<T>::insert");
        }

        if (found_item->parent != nullptr) {
            found_item->parent->child = found_item->child;
        } else {
            // Current item is the first element.
            // And its child must become the first element
            first_item_ = found_item->child;
        }

        // 2. Set Parent for the child.
        if (found_item->child != nullptr) {
            found_item->child->parent = found_item->parent;
        } else {
            last_item_ = found_item->parent;
        }
        T value = found_item->value;
        size_--;

        return value;

        /*do {
            if (cur_index == pos) {
                // Erase current element from the list.
                // 1. Set child for the parent.
                if (cur_item->parent != nullptr) {
                    cur_item->parent->child = cur_item->child;
                } else {
                    // Current item is the first element. And its child must become the first element
                    first_item_ = cur_item->child;
                }

                // 2. Set Parent for the child.
                if (cur_item->child != nullptr) {
                    cur_item->child->parent = cur_item->parent;
                } else {
                    last_item_ = cur_item->parent;
                }

                T value = cur_item->value;
                size_--;
                return value;
            }

            cur_item = cur_item->child;
            cur_index++;
        } while (cur_item != nullptr);

        throw std::out_of_range("LinkedList<T>::erase");*/
    }

    /*
     * use property is added just to demonstrate different ways to get the size.
     */
    template<typename T>
    size_t LinkedList<T>::size(const bool use_prop) const {
        if (use_prop) return size_;
        if (first_item_ == nullptr) return 0;

        size_t count = 0;
        Item<T> * cur_item_ = first_item_;
        do {
            count++;
            cur_item_ = cur_item_->child;
        } while (cur_item_ != nullptr);
        return count;
    }

    template<typename T>
    T LinkedList<T>::at(const size_t pos) const {
        if (pos >= size_) {
            throw std::out_of_range("LinkedList<T>::at");
        }

        Item<T>* curItem = first_item_;
        for (size_t i = 0; i <= pos; i++) {
            if (curItem != nullptr && i == pos) { return curItem->value; }

            curItem = curItem->child;
        }

        throw std::out_of_range("LinkedList<T>::at");
    }

    template<typename T>
    Item<T>* LinkedList<T>::get_item_by_pos(const size_t pos) {
        if (pos >= size_) {
            throw std::out_of_range("LinkedList<T>::get_item_by_pos");
        }

        size_t cur_index = 0;
        Item<T>* cur_item = first_item_;
        do {
            if (cur_index == pos) {
                return cur_item;
            }

            cur_item = cur_item->child;
            cur_index++;
        } while (cur_item != nullptr);

        throw std::out_of_range("LinkedList<T>::get_item_by_pos");
    }
}
