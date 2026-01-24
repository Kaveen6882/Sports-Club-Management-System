#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

// ---------- COLOR FUNCTION ----------
void setColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

// ---------- STRUCTURES ----------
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

// ---------- FUNCTION PROTOTYPES ----------
struct Node* newNode(int id, char name[], int age, char sport[], float fee);
void insertFront(struct Node **head);
void insertRear(struct Node **head);
void display(struct Node *head);
void search(struct Node *head);
void deleteMember(struct Node **head);
void updateFee(struct Node *head);

// ---------- CREATE NODE ----------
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

// ---------- INSERT FRONT ----------
void insertFront(struct Node **head) {
    int id, age;
    char name[50], sport[50];
    float fee;

    setColor(11);
    printf("\n--- Insert Member at Beginning ---\n");
    setColor(7);

    printf("Enter ID: ");
    scanf("%d", &id);
    getchar();

    printf("Enter Name: ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = '\0';

    printf("Enter Age: ");
    scanf("%d", &age);
    getchar();

    printf("Enter Sport: ");
    fgets(sport, sizeof(sport), stdin);
    sport[strcspn(sport, "\n")] = '\0';

    printf("Enter Membership Fee: ");
    scanf("%f", &fee);

    struct Node *temp = newNode(id, name, age, sport, fee);
    temp->next = *head;
    *head = temp;

    setColor(10);
    printf(" Member added successfully!\n");
    setColor(7);
}

// ---------- INSERT REAR ----------
void insertRear(struct Node **head) {
    int id, age;
    char name[50], sport[50];
    float fee;

    setColor(11);
    printf("\n--- Insert Member at End ---\n");
    setColor(7);

    printf("Enter ID: ");
    scanf("%d", &id);
    getchar();

    printf("Enter Name: ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = '\0';

    printf("Enter Age: ");
    scanf("%d", &age);
    getchar();

    printf("Enter Sport: ");
    fgets(sport, sizeof(sport), stdin);
    sport[strcspn(sport, "\n")] = '\0';

    printf("Enter Membership Fee: ");
    scanf("%f", &fee);

    struct Node *temp = newNode(id, name, age, sport, fee);

    if (*head == NULL) {
        *head = temp;
    } else {
        struct Node *cur = *head;
        while (cur->next != NULL)
            cur = cur->next;
        cur->next = temp;
    }

    setColor(10);
    printf(" Member added successfully!\n");
    setColor(7);
}

// ---------- DISPLAY ----------
void display(struct Node *head) {
    if (head == NULL) {
        setColor(12);
        printf("✘ No members available.\n");
        setColor(7);
        return;
    }

    setColor(14);
    printf("\n-----------------------------------------------------------------------------\n");
    printf("| %-4s | %-18s | %-3s | %-18s | %-10s |\n",
           "ID", "Name", "Age", "Sport", "Fee (Rs.)");
    printf("-----------------------------------------------------------------------------\n");
    setColor(7);

    struct Node *cur = head;
    while (cur != NULL) {
        printf("| %-4d | %-18s | %-3d | %-18s | %-10.2f |\n",
               cur->data.id,
               cur->data.name,
               cur->data.age,
               cur->data.sport,
               cur->data.fee);
        cur = cur->next;
    }

    setColor(14);
    printf("-----------------------------------------------------------------------------\n");
    setColor(7);
}

// ---------- SEARCH ----------
void search(struct Node *head) {
    int id;
    printf("Enter Member ID to search: ");
    scanf("%d", &id);

    struct Node *cur = head;
    while (cur != NULL) {
        if (cur->data.id == id) {
            setColor(10);
            printf(" Member Found: %s (%s)\n", cur->data.name, cur->data.sport);
            setColor(7);
            return;
        }
        cur = cur->next;
    }

    setColor(12);
    printf(" Member not found.\n");
    setColor(7);
}

// ---------- DELETE ----------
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
        setColor(12);
        printf(" Member not found.\n");
        setColor(7);
        return;
    }

    if (prev == NULL)
        *head = cur->next;
    else
        prev->next = cur->next;

    free(cur);

    setColor(10);
    printf(" Member deleted successfully.\n");
    setColor(7);
}

// ---------- UPDATE FEE ----------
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
            setColor(10);
            printf(" Fee updated successfully.\n");
            setColor(7);
            return;
        }
        cur = cur->next;
    }

    setColor(12);
    printf(" Member not found.\n");
    setColor(7);
}

// ---------- MAIN ----------
int main() {
    system("color 0B"); // Black background, Aqua text

    struct Node *head = NULL;
    int choice;

    do {
        setColor(11);
        printf("\n\n--- SPORTS CLUB MEMBER MANAGEMENT ---\n\n");
        setColor(7);

        printf("         1. Insert Member at Beginning\n");
        printf("         2. Insert Member at End\n");
        printf("         3. Display Members\n");
        printf("         4. Search Member\n");
        printf("         5. Delete Member\n");
        printf("         6. Update Membership Fee\n");
        printf("         0. Exit\n\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: insertFront(&head); break;
            case 2: insertRear(&head); break;
            case 3: display(head); break;
            case 4: search(head); break;
            case 5: deleteMember(&head); break;
            case 6: updateFee(head); break;
            case 0:
                setColor(14);
                printf("Exiting program...\n");
                setColor(7);
                break;
            default:
                setColor(12);
                printf("Invalid choice!\n");
                setColor(7);
        }
    } while (choice != 0);

    return 0;
}
