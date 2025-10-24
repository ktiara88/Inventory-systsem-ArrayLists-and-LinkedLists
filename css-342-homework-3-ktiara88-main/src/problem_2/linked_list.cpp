#include "linked_list.h"

template<class T>
void LinkedList<T>::push_front(const T &value) {
    ListNode<T> *new_node = new ListNode<T>(value); // create a new node to push to the front
    new_node->next = head->next; // set the new node's next
    head->next = new_node; // set head's next to the new node
    num_of_element++; // increment the num of elements
}

template<class T>
void LinkedList<T>::push_back(const T &value) {
    ListNode <T> *p = head; // create a temporary node to traverse the list to the end
    for (int i = 0; i < num_of_element; i++) {
        p = p->next;
    }
    p->next = new ListNode<T>(value); // once the temporary node is at the end of the list, have its
                                    // next be a new node containing the given value
    num_of_element++; // increment the num of elements
}

template<class T>
void LinkedList<T>::pop_back() {
    // only run if there is at least one element in the list
    if (num_of_element > 0) {
        ListNode <T> *p = head; // create a temp node to traverse the list to the second to last node
        for (int i = 0; i < num_of_element - 1; i++) {
            p = p->next;
        }
        delete p->next; // once p is the second to last node, delete its next
        p->next = NULL; // ensure that p's next is null
        num_of_element--; // decrement the num of elements
    }
}

template<class T>
void LinkedList<T>::pop_front() {
    if (num_of_element > 1) { // run this loop if there is at least 2 elements
        ListNode <T> *temp = head->next->next; // set a temporary node to the second element
        delete head->next; // delete the first node
        head->next = temp; // set head's next to the temporary node which was the second element
        num_of_element--; // decrement the number of elements
    } else if (num_of_element == 1) { // if there is exactly 1 element in the list
        delete head->next; // delete head's next
        head->next = NULL; // set head's next to null
        num_of_element--; // decrement the number of elements
    }
}

template<class T>
void LinkedList<T>::remove(T &val) {
    if (num_of_element > 0) { // only run if there is at least one element in the list
        // create temporary nodes to assist in the function
        ListNode <T> *curr = head->next;
        ListNode <T> *prev = head;
        ListNode <T> *temp;
        while (curr != nullptr) { // only run while curr is not a null pointer
            if (curr->val == val) { // if curr's value is a value to remove
                temp = curr->next; // set temp to the text element
                delete curr; // delete curr
                prev->next = temp; // set prev's next to temp
                curr = temp; // set current equal to the temp
                num_of_element--; // decrement the num of elements
            } else { // if curr's value is not a value to remove, then move each pointer to the next element
                curr = curr->next;
                prev = prev->next;
            }
        }
    }
}

template<class T>
void LinkedList<T>::merge(const List<T> &ot) {
    auto &other_list = (LinkedList<T> &)ot; // cast the list to be a LinkedList
    if (other_list.num_of_element == 0) { // don't do anything if there are no elements in the other list
        return;
    }

    // set 2 nodes to point to both lists' heads
    ListNode <T> *p1 = head;
    ListNode <T> *p2 = other_list.head;

    // only run if both lists have more elements to traverse through
    while (p1->next != nullptr && p2->next != nullptr) {
        if (p1->next->val > p2->next->val) {
            ListNode <T> *newNode = new ListNode<T> (p2->next->val);
            newNode->next = p1->next;
            p1->next = newNode;
            p1 = p1->next;
            p2 = p2->next;
        } else {
            p1 = p1->next;
        }
    }
    // there still may be elements in the other list to add to this list, and this loop takes care of that
    while (p2->next != nullptr) {
        p1->next = new ListNode<T>(p2->next->val);
        p2 = p2->next;
        p1 = p1->next;
    }
    // make sure that this num of elements combines the num of elements from both lists
    num_of_element += other_list.num_of_element;
}

template<class T>
void LinkedList<T>::reverse_iterative() {
    // if there are only 2 elements, one swap is made
    if (num_of_element == 2) {
        ListNode <T> *p0 = head;
        ListNode <T> *p1 = head->next;
        ListNode <T> *p2 = p1->next;
        p0->next = p2;
        p2->next = p1;
        p1->next = nullptr;

    } else if (num_of_element >= 3) {
        // otherwise, if there are at least three elements in the list, the following code occurs where each element
        // is iteratively swapped to the back of the list

        // first, ensure that you have enough nodes to assist the function
        ListNode <T> *p0 = head;
        ListNode <T> *p1 = head->next;
        ListNode <T> *p2 = head->next->next;

        // set a variable that will tell you how many swaps a specific element will need
        int numOfSwaps = num_of_element - 1;
        for (int i = 0; i < num_of_element; i++) { // the outer loop runs for as many elements there are in the list
            for (int j = 0; j < numOfSwaps; j++) { // the inner loop runs for as many swaps are needed for a given node
                // if p1's next next is a null pointer, then we must be swapping the last two elements of the list
                // therefore, you need to do a proper swap then set the last element to nullptr
                if (p1 -> next -> next == nullptr) {
                    p0->next = p2;
                    p2->next = p1;
                    p1->next = nullptr;
                } else { // otherwise, swap like normal
                    p1->next = p1->next->next;
                    p0->next = p2;
                    p2->next = p1;
                    p2 = p2->next->next;
                    p0 = p0->next;
                }
            }
            // after the inner loop is done running, decrement the num of swaps; elements will need one less
            // swap than the previous node that needed to be swapped since there will be one more correctly
            // placed node in the back of the list after one iteration of the inner for loop
            numOfSwaps--;

            // reset the pointers to go to the head and first two elements of the list
            p0 = head;
            p1 = head->next;
            p2 = head->next->next;
        }
    }
}