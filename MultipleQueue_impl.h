#ifndef MULTIPLE_QUEUE_IMPL_H
#define MULTIPLE_QUEUE_IMPL_H

#include "MultipleQueue.h"
#include "Exception.h"

// -------------------------
// Constructors & Destructor
// -------------------------
template <class T>
MultipleQueue<T>::MultipleQueue(size_t n)
    : count(n)
{
    queues = new Queue<T>[count];
}

template <class T>
MultipleQueue<T>::~MultipleQueue() {
    delete[] queues;
}

// -------------------------
// Core Operations
// -------------------------
template <class T>
int MultipleQueue<T>::Enqueue(const T& value) {
    if(count==0)return -1;
    size_t minVal = queues[0].GetSize();
    int index = 0;
    for(size_t i = 1 ; i<count ; i++){
        if(queues[i].GetSize() < minVal){
            minVal = queues[i].GetSize();
            index = i;
        }
        
    }
    queues[index].Enqueue(value);
    return index;
    
}

template <class T>
T MultipleQueue<T>::Dequeue(size_t index) {
    if(index >= count) throw IndexOutOfRangeException();

    return queues[index].Dequeue();
   
}

template <class T>
const Queue<T>& MultipleQueue<T>::GetQueue(size_t index) const {
     if(index >= count) throw IndexOutOfRangeException();
      return queues[index];
}

// -------------------------
// Utility
// -------------------------
template <class T>
size_t MultipleQueue<T>::GetNumberOfQueues() const {
    return count;
    return 0;
}

template <class T>
size_t MultipleQueue<T>::GetTotalSize() const {
    if (count == 0) return 0;
    int total =0;
    for(int i = 0 ; i<count ; i++){
        total += queues[i].GetSize();
    }
    return total;
}

template <class T>
size_t MultipleQueue<T>::GetSizeOfQueue(size_t index) const {
    if(index>=count) return 0;
    return queues[index].GetSize();
    return 0;
}

// -------------------------
// Operator <<
// -------------------------
template <class T>
std::ostream& operator<<(std::ostream& os, const MultipleQueue<T>& mq) {
    for (size_t i = 0; i < mq.count; ++i) {
        os << "Queue " << i << ": " << mq.queues[i];
        if (i < mq.count - 1) {
            os << std::endl;
        }
    }
    return os;
}
#endif // MULTIPLE_QUEUE_IMPL_H