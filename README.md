# Bank Simulation System

A discrete event-driven bank simulation implemented in C++ as part of METU CENG213 (Data Structures) coursework.

## Overview

This project simulates a bank environment where customers arrive, wait in queues managed by security officers, and get served by bankers. The simulation processes events in chronological order using a priority-based event queue.

## Data Structures Implemented from Scratch

- `SinglyLinkedList<T>` - Generic singly linked list with dummy head node
- `SortedDoublyLinkedList<T>` - Generic sorted doubly linked list with dummy head & tail
- `Queue<T>` - Generic FIFO queue built on top of SinglyLinkedList
- `MultipleQueue<T>` - Array of queues managed by multiple security officers

## System Components

- **Customer** - Has an ID, priority level, and service time
- **Banker** - Serves customers; each has a unique service duration
- **SecurityOfficer** - Manages the waiting queue and dispatches customers
- **Event** - Represents simulation events (arrival, queue enter/exit, service start/complete)
- **Bank** - Core simulation engine that processes events step by step

## How to Run
```bash
g++ -o bank main.cpp Bank.cpp Entities.cpp
./bank
```

## Key Concepts

- Event-driven simulation
- Priority queue management
- Template-based generic data structures in C++
- Operator overloading
- Custom exception handling

## Tech Stack

Language: C++ | Course: CENG213 - Data Structures, METU
