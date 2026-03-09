#ifndef SORTED_DOUBLY_LINKED_LIST_IMPL_H
#define SORTED_DOUBLY_LINKED_LIST_IMPL_H

#include "SortedDoublyLinkedList.h"
#include "Exception.h"

// -------------------------
// Node Implementation
// -------------------------
template <class T>
DLLNode<T>::DLLNode(const T& item, DLLNode<T>* nextNode, DLLNode<T>* prevNode)
    : item(item), next(nextNode), prev(prevNode) {}

// -------------------------
// Constructors & Destructor
// -------------------------
template <class T>
SortedDoublyLinkedList<T>::SortedDoublyLinkedList() {
    head = new DLLNode<T>(T());
    tail = new DLLNode<T>(T());
    head->next = tail;
    tail->prev = head;
}

template <class T>
SortedDoublyLinkedList<T>::~SortedDoublyLinkedList() {
    Clear();
   delete head;
   delete tail;
}

template <class T>
SortedDoublyLinkedList<T>::SortedDoublyLinkedList(const SortedDoublyLinkedList<T>& other) {
   
    head = new DLLNode<T>(T());
    tail = new DLLNode<T>(T());
    
    head -> next = tail ; 
    tail->prev = head ;
    
    DLLNode<T> * currOther = other.head->next;
    DLLNode<T> * curr = head;
    while(currOther != other.tail){
        DLLNode<T>* newNode = new DLLNode<T>(currOther->item , tail , curr);
        curr -> next = newNode;
        newNode->next->prev = newNode;
         curr=curr->next;
        currOther =currOther ->next;
    }
    
    tail->prev = curr;
    
}

template <class T>
SortedDoublyLinkedList<T>& SortedDoublyLinkedList<T>::operator=(const SortedDoublyLinkedList<T>& other) {
    if (!(this == &other))
    {
    Clear();
    head -> next = tail ; 
    tail->prev = head ;

    
    DLLNode<T> * currOther = other.head->next;
    DLLNode<T> * curr = head;
    while(currOther != other.tail){
        DLLNode<T>* newNode = new DLLNode<T>(currOther->item , tail , curr);
        curr -> next = newNode;
        curr->next->next->prev = newNode;
        
        curr=curr->next;
        currOther =currOther ->next;}
       
    
    
    tail->prev = curr;
        
    }
    return *this;
}

// -------------------------
// Core Operations
// -------------------------
template <class T>
void SortedDoublyLinkedList<T>::InsertItem(const T& item) {
    DLLNode <T> * curr = head->next;
    if(head->next == tail){
        DLLNode<T>* newNode = new DLLNode<T>(item , tail , head);
        head->next = newNode;
        tail->prev = newNode;
    }
    else {
        while(curr!=tail  && (curr->item < item || curr->item == item)){
            curr = curr->next;
            
        }
         DLLNode<T>* newNode = new DLLNode<T>(item , curr , curr->prev);
         curr->prev->next = newNode;
         curr->prev=newNode;
         
    }
    
}

template <class T>
void SortedDoublyLinkedList<T>::InsertItemPrior(const T& item) {
    DLLNode <T> * curr = head->next;
    if(head->next == tail){
        DLLNode<T>* newNode = new DLLNode<T>(item , tail , head);
        head->next = newNode;
        tail->prev = newNode;
    }
    else {
        while((curr!=tail )&& curr->item < item ){
            curr = curr->next;
            
        }
         DLLNode<T>* newNode = new DLLNode<T>(item , curr , curr->prev);
         curr->prev->next = newNode;
         curr->prev=newNode;
    }
}

template <class T>
T SortedDoublyLinkedList<T>::RemoveFirstItem() {
    if (head->next == tail) throw EmptyCollectionException();
    
    T element = head->next->item;
    DLLNode<T>* temp = head->next;
    head->next->next->prev = head;
    head->next = head->next->next;
    
    delete temp;
    return element;
}

template <class T>
T SortedDoublyLinkedList<T>::RemoveFirstItem(int priority) {
     if (head->next == tail) throw EmptyCollectionException();
     
     DLLNode <T> * curr = head->next;
     while (curr != tail){
         if(curr->item == priority){
            T element = curr->item;
            DLLNode<T>* temp = curr;
            curr->prev->next = curr->next;
            curr->next->prev = curr->prev;
            delete curr;
            return element;
         }
          curr=curr->next;
     }
     throw NotFoundException();
     
    
}

template <class T>
T SortedDoublyLinkedList<T>::RemoveLastItem(int priority) {
     if (head->next == tail) throw EmptyCollectionException();
     
     DLLNode <T> * curr = head->next;
     while (curr != tail){
         if(curr->item == priority && ( curr->next==tail||curr->next->item != priority )){
            T element = curr->item;
            DLLNode<T>* temp = curr;
            curr->prev->next = curr->next;
            curr->next->prev = curr->prev;
            delete curr;
            return element;
         }
         curr=curr->next;
     }
     throw NotFoundException();
     
    
}

// -------------------------
// Query
// -------------------------
template <class T>
const T& SortedDoublyLinkedList<T>::FirstItem() const {
   if(head->next==tail) throw EmptyCollectionException();
   
    return head->next->item;
}

template <class T>
const T& SortedDoublyLinkedList<T>::LastItem() const {
    if(head->next==tail) throw EmptyCollectionException();
    return tail->prev->item;
}

template <class T>
bool SortedDoublyLinkedList<T>::IsEmpty() const {
    return head->next==tail;

}

template <class T>
size_t SortedDoublyLinkedList<T>::GetSize() const {
     if(head->next==tail) return 0;
     DLLNode <T>* curr = head->next;
     int count = 0;
     
     while(curr!=tail){
         count+=1;
         curr=curr->next;
     }
     
    return count;
}

// -------------------------
// Modification
// -------------------------
template <class T>
void SortedDoublyLinkedList<T>::SplitByPriority(SortedDoublyLinkedList<T>& low,
                                                SortedDoublyLinkedList<T>& high,
                                                int pivotPriority) {
    DLLNode <T>* curr = head->next; 
    while(curr!= tail && (curr->item < T(pivotPriority) || curr->item==T(pivotPriority))){
        low.InsertItem(curr->item);
        curr=curr->next;
    }
    while(curr!= tail){
        high.InsertItem(curr->item);
        curr=curr->next;

    }
    
}

template <class T>
void SortedDoublyLinkedList<T>::SplitAlternating(SortedDoublyLinkedList<T>& listA,
                                                 SortedDoublyLinkedList<T>& listB) {
    DLLNode <T>* curr1 = head->next; 
    DLLNode <T>* curr2 = head->next->next; 
    
    while(curr1!= tail && curr1!= NULL){
        listA.InsertItem(curr1->item);
        curr1=curr1->next->next;
        
    }
    while(curr2!= tail && curr2!= NULL){
        listB.InsertItem(curr2->item);
        curr2=curr2->next->next;
        
    }
}


template <class T>
SortedDoublyLinkedList<T>
SortedDoublyLinkedList<T>::Merge(const SortedDoublyLinkedList<T>& a,
                                 const SortedDoublyLinkedList<T>& b) {
    
     SortedDoublyLinkedList<T>myList;
     
     DLLNode <T>* curr1 = a.head->next; 
     DLLNode <T>* curr2 = b.head->next; 
    
    while(curr1 != a.tail || curr2 != b.tail){
        if (curr2==b.tail|| (curr1!=a.tail && curr1->item < curr2->item )){
            myList.InsertItemPrior(curr1->item);
            curr1 = curr1->next;
        }
        else if (curr1==a.tail || (curr2!=b.tail && curr2->item < curr1->item )){
            myList.InsertItemPrior(curr2->item);
            curr2 = curr2->next;
        }
    }
    
     return myList;
}

// -------------------------
// Modification
// -------------------------
template <class T>
void SortedDoublyLinkedList<T>::Clear() {

    DLLNode<T>* current = head->next;
    while(current != tail){
        DLLNode<T>* temp = current;
        current = current->next;
        delete temp;
        
    }
    head -> next = tail;
    tail -> prev = head;
    
    
}

// -------------------------
// Operator <<
// -------------------------
template <class T>
std::ostream& operator<<(std::ostream& os, const SortedDoublyLinkedList<T>& list) {
    if (list.head->next == list.tail) {
        os << "Empty";
        return os;
    }
    DLLNode<T>* curr = list.head->next;
    while (curr != list.tail) {
        os << curr->item;
        if (curr->next != list.tail)
            os << " -> ";
        curr = curr->next;
    }
    return os;
}

#endif // SORTED_DOUBLY_LINKED_LIST_IMPL_H
