#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Song {
    unsigned id;
    char title[20];
    int duration;
} Song;

typedef struct Node {
    Song data;
    struct Node* prev;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
    Node* tail;
    int length;
    char title[20];
} Playlist;

Node* createNode(Song data) {
    Node* newNode = malloc(sizeof(*newNode));
    if (!newNode)
    {
        return NULL;
    }
    
    newNode->data = data;
    newNode->prev = NULL;
    newNode->next = NULL;
    return newNode;
}

// Function to insert a song at the beginning of the playlist
void insertAtBeginning(Playlist* list, Song data) {
    Node* newNode = createNode(data);
    if (newNode != NULL) {
        if (list->head == NULL) {
            list->head = newNode;
            list->tail = newNode;
        } else {
            newNode->next = list->head;
            list->head->prev = newNode;
            list->head = newNode;
        }
        list->length++;
    }
}

// Function to insert a song at the end of the playlist
void insertAtEnd(Playlist* list, Song data) {
    Node* newNode = createNode(data);
    if (newNode != NULL) {
        if (list->head == NULL) {
            list->head = newNode;
            list->tail = newNode;
        } else {
            newNode->prev = list->tail;
            list->tail->next = newNode;
            list->tail = newNode;
        }
        list->length++;
    }
}

// Function to delete a song with a specific id
void deleteSong(Playlist* list, unsigned int id) {
    Node* current = list->head;
    int found = 0;
    while (current != NULL) {
        Node* next = current->next;
        if (current->data.id == id) {
            if (current->prev != NULL) {
                current->prev->next = current->next;
            } else {
                list->head = current->next;
            }

            if (current->next != NULL) {
                current->next->prev = current->prev;
            } else {
                list->tail = current->prev;
            }

            free(current);
            list->length--;
            found = 1;
        }
        current = next;
    }
    if (!found)
    {
        printf("Song with id %d not found.\n", id);
    }
}

void displayPlaylist(Playlist* list) {
    Node* current = list->head;
    printf("Playlist title: %s\n", list->title);
    while (current != NULL) {
        printf("%d <-> ", current->data.id);
        current = current->next;
    }
    printf("NULL\n");
}

void clearPlaylist(Playlist* list) {
    Node* current = list->head;
    while (current != NULL) {
        Node* next = current->next;
        free(current);
        current = next;
    }
    list->head = NULL;
    list->tail = NULL;
}

void moveSong(Playlist* list, unsigned int songId, int newPosition) {
    if(newPosition < 0 && newPosition >= list->length){
        printf("New position out of playlist scope.");
        return;
    }
    //Finding song with given id
    Node* current = list->head;
    int oldPosition = -1, i = 0;
    while(i < list->length){
        if(current->data.id == songId){
            oldPosition = i;
            break;
        }
        i++;
        current = current->next;
    }
    if(oldPosition == -1){
        printf("Song with id %d is not in playlist.", songId);
        return;
    }
    if(oldPosition == newPosition){
        return;
    }

    //Removing given song from current position
    if (list->head == current) {
        current->next->prev = NULL;
        list->head = current->next;
    }
    else if (list->tail == current) {
        current->prev->next = NULL;
        list->tail = current->prev;
    } else {
        current->prev->next = current->next;
        current->next->prev = current->prev;
    }

    //Inserting song on new position
    if(newPosition == 0){
        current->prev = NULL;
        current->next = list->head;
        list->head->prev = current;
        list->head = current;
    }
    else if(newPosition == list->length - 1){
        current->next = NULL;
        current->prev = list->tail;
        list->tail->next = current;
        list->tail = current;
    } else {
        Node* tmp = list->head;
        int i = 0;
        while(i != newPosition){
            i++;
            tmp = tmp->next;
        }

        tmp->prev->next = current;
        current->prev = tmp->prev;
        tmp->prev = current;
        current->next = tmp;
    }
}
Playlist initializePlaylist( char* title ) {
    Playlist myPlaylist;
    myPlaylist.head = NULL;
    myPlaylist.tail = NULL;
    myPlaylist.length = 0;

    strncpy(myPlaylist.title, title, sizeof(myPlaylist.title) - 1);
    myPlaylist.title[sizeof(myPlaylist.title) - 1] = '\0';

    return myPlaylist;
}
int main(void) {

    Playlist myPlaylist = initializePlaylist("Album 1");

    int n = 0;
    for(; n < 10; n++){
        Song s = {
            .id=n,
            .duration=n*30,
            .title="Tune"
        };
        insertAtBeginning(&myPlaylist, s);
    }

    for(; n < 20; n++){
        Song s = {
            .id=n,
            .duration=n*30,
            .title="Tune name"
        };
        insertAtEnd(&myPlaylist, s);
    }

    displayPlaylist(&myPlaylist);

    deleteSong(&myPlaylist, 17);
    printf("Playlist after delete: \n");
    displayPlaylist(&myPlaylist);

    moveSong(&myPlaylist, 20, 1);
    printf("Playlist after modification: \n");
    displayPlaylist(&myPlaylist);

    clearPlaylist(&myPlaylist);

    return 0;
}
