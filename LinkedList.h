//
// Created by Christopher Vaughn on 10/24/25.
//

#ifndef CIRCULARTEMPLATEDLIST_LINKEDLIST_H
#define CIRCULARTEMPLATEDLIST_LINKEDLIST_H

#include "Media.h"
#include <iostream>
template <typename T>
struct Node {
    // Data is now hard-coded to the BASE CLASS pointer: Media*
    T data;
    Node<T>* next;

    // Constructor initializes data and pointer
    Node(T data) : data(data), next(nullptr) {}
};

// === 5. Hard-coded LinkedList Class (Singly, Non-Circular) ===
// This list is only capable of managing Media* objects (Song*, Podcast*, etc.) and is forward-only.
template <typename T>
class LinkedList {
private:
    Node<T>* head;
    Node<T>* tail;
    Node<T>* current;

public:
    // Constructor: Initializes an empty list
    LinkedList() : head(nullptr), tail(nullptr), current(nullptr){}

    // Destructor: Cleans up all nodes and the Media objects they point to.
    ~LinkedList() {
        Node<T>* current = head;
        Node<T>* next_node = nullptr;

        if(head==nullptr){
            return;
        }
        else{
            do{
                next_node=current->next;
                delete current->data;
                delete current;
                current=next_node;
                

            }while(current!=head);
        }
        // Traverse the list until the end (nullptr) is reached
        head = nullptr; // Ensure head is reset
        std::cout << "\n[Playlist cleanup complete. All memory deallocated.]" << std::endl;
    }

    // Insertion: Adds a new Media pointer to the end of the list.
    void insert(T newdata) {
        Node<T>* newNode = new Node<T>(newdata);
        if(head==nullptr){
            head=newNode;
            tail=newNode;
            newNode->next=head;


        }else{
        
            tail->next=newNode;
            tail=newNode;
            tail->next=head;
        }
    }

    // Traversal: Displays all media items in the list.
    void displayList() const {
        if (head ==nullptr ) {
            std::cout << "\n[Playlist is empty.]" << std::endl;
            return;
        }else{

        std::cout << "\n--- Current Playlist ---" << std::endl;
        Node<T>* current = head;
        int index = 1;
        do{
            std::cout << index++ << ". " << current->data->toString() << std::endl;
            current = current->next;
        }while (current != head);
        std::cout << "------------------------" << std::endl;
    }
    }
    // Simple play method for demonstration (students will expand this later)
    void playCurrent() const {
        if (head != nullptr) {
            head->data->play(); // Calls the virtual play() method
        } else {
            std::cout << "[Playlist is empty. Nothing to play.]" << std::endl;
        }
    
    }
    void playNext(){
    if(current==nullptr){
        current=head;
    }
            current->data->play();
            current=current->next;

    
}
};

#endif //CIRCULARTEMPLATEDLIST_LINKEDLIST_H