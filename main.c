#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// node structure
struct Member {
    int id;
    char name[50];
    int age;
    char sport[50];
    float fee;
};

struct Node {
    struct Member data;
    struct Node *next;
};

//Function Prototypes

struct Node* newNode(int id, char name[], int age, char sport[], float fee);
void insertFront(struct Node **head);
void insertRear(struct Node **head);
void display(struct Node *head);
void search(struct Node *head);
void deleteMember(struct Node **head);
void updateFee(struct Node *head);   // Special Function

//Create New Node

struct Node* newNode(int id, char name[], int age, char sport[], float fee) {
    struct Node *temp = (struct Node*)malloc(sizeof(struct Node));
    temp->data.id = id;
    strcpy(temp->data.name, name);
    temp->data.age = age;
    strcpy(temp->data.sport, sport);
    temp->data.fee = fee;
    temp->next = NULL;
    return temp;
}

//Insert at Front

void insertFront(struct Node **head) {
    int id, age;
    char name[50], sport[50];
    float fee;

    printf("Enter ID: ");
    scanf("%d", &id);

    getchar(); // clear leftover newline

    printf("Enter Name: ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = '\0'; // remove newline

    printf("Enter Age: ");
    scanf("%d", &age);

    getchar(); // clear newline

    printf("Enter Sport: ");
    fgets(sport, sizeof(sport), stdin);
    sport[strcspn(sport, "\n")] = '\0';

    printf("Enter Membership Fee: ");
    scanf("%f", &fee);

    struct Node *temp = newNode(id, name, age, sport, fee);
    temp->next = *head;
    *head = temp;
}


//Insert at Rear

void insertRear(struct Node **head) {
    int id, age;
    char name[50], sport[50];
    float fee;

    printf("Enter ID: ");
    scanf("%d", &id);
    getchar(); // clear newline from buffer

    printf("Enter Name: ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = '\0'; // remove newline

    printf("Enter Age: ");
    scanf("%d", &age);
    getchar(); // clear newline

    printf("Enter Sport: ");
    fgets(sport, sizeof(sport), stdin);
    sport[strcspn(sport, "\n")] = '\0';

    printf("Enter Membership Fee: ");
    scanf("%f", &fee);

    struct Node *temp = newNode(id, name, age, sport, fee);
    temp->next = NULL;

    if (*head == NULL) {
        *head = temp;
        return;
    }

    struct Node *cur = *head;
    while (cur->next != NULL) {
        cur = cur->next;
    }

    cur->next = temp;
}

//Display Members

void display(struct Node *head) {
    if (head == NULL) {
        printf("No members available.\n");
        return;
    }

    struct Node *cur = head;
    while (cur != NULL) {
        printf("\nID: %d", cur->data.id);
        printf("\nName: %s", cur->data.name);
        printf("\nAge: %d", cur->data.age);
        printf("\nSport: %s", cur->data.sport);
        printf("\nFee: %.2f\n", cur->data.fee);
        cur = cur->next;
    }
}

//Search Member by ID

void search(struct Node *head) {
    int id;
    printf("Enter Member ID to search: ");
    scanf("%d", &id);

    struct Node *cur = head;
    while (cur != NULL) {
        if (cur->data.id == id) {
            printf("Member Found: %s (%s)\n", cur->data.name, cur->data.sport);
            return;
        }
        cur = cur->next;
    }
    printf("Member not found.\n");
}

//Delete Member

void deleteMember(struct Node **head) {
    int id;
    printf("Enter Member ID to delete: ");
    scanf("%d", &id);

    struct Node *cur = *head, *prev = NULL;

    while (cur != NULL && cur->data.id != id) {
        prev = cur;
        cur = cur->next;
    }

    if (cur == NULL) {
        printf("Member not found.\n");
        return;
    }

    if (prev == NULL)
        *head = cur->next;
    else
        prev->next = cur->next;

    free(cur);
    printf("Member deleted successfully.\n");
}

//Special Function – Update Membership Fee

void updateFee(struct Node *head) {
    int id;
    float newFee;

    printf("Enter Member ID: ");
    scanf("%d", &id);
    printf("Enter New Fee: ");
    scanf("%f", &newFee);

    struct Node *cur = head;
    while (cur != NULL) {
        if (cur->data.id == id) {
            cur->data.fee = newFee;
            printf("Fee updated successfully.\n");
            return;
        }
        cur = cur->next;
    }
    printf("Member not found.\n");
}

//Main Menu

int main() {
    struct Node *head = NULL;
    int choice;

    do {
        printf("\n--- Sports Club Member Management ---\n");
        printf("1. Insert Member at Front\n");
        printf("2. Insert Member at Rear\n");
        printf("3. Display Members\n");
        printf("4. Search Member\n");
        printf("5. Delete Member\n");
        printf("6. Update Membership Fee\n");
        printf("0. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: insertFront(&head); break;
            case 2: insertRear(&head); break;
            case 3: display(head); break;
            case 4: search(head); break;
            case 5: deleteMember(&head); break;
            case 6: updateFee(head); break;
            case 0: printf("Exiting...\n"); break;
            default: printf("Invalid choice!\n");
        }
    } while (choice != 0);

    return 0;
}
