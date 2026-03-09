#ifndef SINGLY_LINKED_LIST_IMPL_H
#define SINGLY_LINKED_LIST_IMPL_H

#include "SinglyLinkedList.h"
#include "Exception.h"

// -------------------------
// Node Implementation
// -------------------------
template <class T>
SLLNode<T>::SLLNode(const T& data, SLLNode<T>* next)
    : data(data), next(next) {}

// -------------------------
// Constructors & Destructor
// -------------------------
template <class T>
SinglyLinkedList<T>::SinglyLinkedList() {
    // dummy head node
    head = new SLLNode<T>(T(), NULL);
}

template <class T>
SinglyLinkedList<T>::~SinglyLinkedList() {
   Clear();
   delete head;
}

template <class T>
SinglyLinkedList<T>::SinglyLinkedList(const SinglyLinkedList<T>& other) {
     head = new SLLNode <T> ( T(),NULL);
    
     if ( other.head->next == NULL){
        
        return ;
    }
    else{
        
        SLLNode<T>* current = head;
        SLLNode<T>* otherCurrent = other.head ->next;
        while(otherCurrent != NULL){
            current -> next = new SLLNode <T>(otherCurrent ->data,NULL);
            current = current -> next;
            otherCurrent = otherCurrent -> next;
        }
    }
}

template <class T>
SinglyLinkedList<T>& SinglyLinkedList<T>::operator=(const SinglyLinkedList<T>& other) {
    if (this != &other){
        Clear();

    if ( other.head->next == NULL){
        return *this;
    }
   else{
        
        SLLNode<T>* current = head;
        SLLNode<T>* otherCurrent = other.head ->next;
        while(otherCurrent != NULL){
            current -> next = new SLLNode <T>(otherCurrent ->data,NULL);
            current = current -> next;
            otherCurrent = otherCurrent -> next;
        }
    }
  }
    return *this;
}

// -------------------------
// Basic Operations
// -------------------------
template <class T>
void SinglyLinkedList<T>::PushFront(const T& value) {
     
   head-> next = new SLLNode <T>(value,head->next);
    
}

template <class T>
void SinglyLinkedList<T>::PushBack(const T& value) {
     
        SLLNode<T>* current = head;
        while(current ->next != NULL){
            current = current->next;
            
        }
        current -> next = new SLLNode <T>(value,current->next);
}

template <class T>
T SinglyLinkedList<T>::PopFront() {
    if (head->next == NULL)
    throw EmptyCollectionException();
    
    
    
    head -> data = head -> next -> data;
    SLLNode <T>* temp = head -> next;
    head -> next = head -> next ->next;
    delete temp;
    return head->data;
}

template <class T>
T SinglyLinkedList<T>::PopBack() {
     if (head->next == NULL)
    throw EmptyCollectionException();
    
     SLLNode<T>* current = head;
     while(current ->next -> next != NULL){
            current = current->next;
            
        }
    head->data = current->next -> data;
     SLLNode <T>* temp = current -> next;
     current -> next = current ->next -> next;
     delete temp;
    return head->data;
}

// -------------------------
// Accessors
// -------------------------
template <class T>
bool SinglyLinkedList<T>::IsEmpty() const {
    return head -> next == NULL;
}

template <class T>
size_t SinglyLinkedList<T>::GetSize() const {
   int count = 0 ;
   SLLNode<T>* current = head->next;
     while(current  != NULL){
         count +=1 ;
         current = current->next;
            
        }
    return count;
}

template <class T>
T& SinglyLinkedList<T>::Front() {
    if ( head-> next == NULL)
        throw EmptyCollectionException() ;
    
    else 
        return head->next->data;
}

template <class T>
const T& SinglyLinkedList<T>::Front() const {
    if ( head-> next == NULL)
        throw EmptyCollectionException() ;
    
    else 
        return  head->next->data;
}

template <class T>
T& SinglyLinkedList<T>::Back() {
    if ( head-> next == NULL)
        throw EmptyCollectionException() ;
  
  else{
  SLLNode<T>* current = head->next;
  while(current -> next != NULL){
         
         current = current->next;
            
        }
        
    return current->data;
}}

template <class T>
const T& SinglyLinkedList<T>::Back() const {
    if ( head-> next == NULL)
        throw EmptyCollectionException() ;
  
  else{
  SLLNode<T>* current = head->next;
  while(current -> next != NULL){
         
         current = current->next;
            
        }
        
    return current->data;
}
}

// -------------------------
// Searching & Removal
// -------------------------
template <class T>
bool SinglyLinkedList<T>::Contains(const T& value) const {
  SLLNode<T>* current = head->next;
  while(current != NULL){
         if (current -> data == value )
         return true;
         current = current->next;
            
        }
    return false;
}

template <class T>
bool SinglyLinkedList<T>::Remove(const T& value) {
  
  
  SLLNode<T>* current = head;
  while(current ->next != NULL && current ->next ->next != NULL){
         if (current ->next -> data == value ){
         
         SLLNode<T>* tmp = current -> next;
         current -> next = current ->next -> next;
         delete tmp;
         return true;}
         current = current->next;
            
        }
    return false;
}

// -------------------------
// Utility
// -------------------------
template <class T>
void SinglyLinkedList<T>::Clear() {
    if (!head) return;                
    SLLNode<T>* current = head->next;  
    head->next = NULL;              

    while (current) {
        SLLNode<T>* temp = current;
        current = current->next;
        delete temp;
    }
}

template <class T>
void SinglyLinkedList<T>::Reverse() {
     SLLNode<T>* current = head->next; 
     SLLNode<T>*  prev = NULL;
     SLLNode<T>* next  = NULL;
     while(current != NULL){
         next = current ->next;
         current ->next =prev;
         prev = current;
         current =next;
         
     }
     head->next = prev;
    
}

// -------------------------
// Operator << Overload
// -------------------------
template <class T>
std::ostream& operator<<(std::ostream& os, const SinglyLinkedList<T>& list) {
    if (list.head->next == NULL) {
        os << "Empty";
        return os;
    }
    SLLNode<T>* curr = list.head->next; 
    while (curr != NULL) {
        os << curr->data;
        if (curr->next != NULL)
            os << " -> ";
        curr = curr->next;
    }
    return os;
}

#endif // SINGLY_LINKED_LIST_IMPL_H
