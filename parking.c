#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define CAPACITY 3
#define RATE 20

// Structure for vehicle information
struct Vehicle
{
    int id;
    char number[20];
    char type[20];
    time_t entry;
};

// Singly Linked List Node
struct ParkNode
{
    struct Vehicle data;
    struct ParkNode *next;
};

// Queue Node
struct QueueNode
{
    struct Vehicle data;
    struct QueueNode *next;
};

// Stack Node
struct StackNode
{
    struct Vehicle data;
    double duration;
    double bill;
    time_t exit;
    struct StackNode *next;
};

// Global pointers
struct ParkNode *parkHead = NULL;

struct QueueNode *front = NULL;
struct QueueNode *rear = NULL;

struct StackNode *top = NULL;

int parkedCount = 0;


// Function declarations
void parkVehicle();
void exitVehicle();
void searchVehicle();
void displayParked();
void displayQueue();
void displayHistory();
void calculateBill();
void saveRecords();

void addToParking(struct Vehicle v);
void enqueue(struct Vehicle v);
struct Vehicle dequeue();

void push(struct Vehicle v,
           double duration,
           double bill,
           time_t exitTime);

int calculateCharge(time_t entry, time_t exitTime);


// Check whether vehicle ID already exists
int vehicleExists(int id)
{
    struct ParkNode *p = parkHead;
    struct QueueNode *q = front;

    while (p != NULL)
    {
        if (p->data.id == id)
            return 1;

        p = p->next;
    }

    while (q != NULL)
    {
        if (q->data.id == id)
            return 1;

        q = q->next;
    }

    return 0;
}


// Add vehicle to parking (SLL)
void addToParking(struct Vehicle v)
{
    struct ParkNode *newNode;

    newNode = (struct ParkNode *)malloc(sizeof(struct ParkNode));

    if (newNode == NULL)
    {
        printf("Memory allocation failed!\n");
        return;
    }

    newNode->data = v;
    newNode->next = NULL;

    if (parkHead == NULL)
    {
        parkHead = newNode;
    }
    else
    {
        struct ParkNode *temp = parkHead;

        while (temp->next != NULL)
            temp = temp->next;

        temp->next = newNode;
    }

    parkedCount++;
}


// Insert vehicle into Queue
void enqueue(struct Vehicle v)
{
    struct QueueNode *newNode;

    newNode = (struct QueueNode *)malloc(sizeof(struct QueueNode));

    if (newNode == NULL)
    {
        printf("Memory allocation failed!\n");
        return;
    }

    newNode->data = v;
    newNode->next = NULL;

    if (front == NULL)
    {
        front = rear = newNode;
    }
    else
    {
        rear->next = newNode;
        rear = newNode;
    }
}


// Remove vehicle from Queue
struct Vehicle dequeue()
{
    struct QueueNode *temp;
    struct Vehicle v;

    temp = front;
    v = temp->data;

    front = front->next;

    if (front == NULL)
        rear = NULL;

    free(temp);

    return v;
}


// Push exited vehicle into Stack
void push(struct Vehicle v,
          double duration,
          double bill,
          time_t exitTime)
{
    struct StackNode *newNode;

    newNode = (struct StackNode *)malloc(sizeof(struct StackNode));

    if (newNode == NULL)
    {
        printf("Memory allocation failed!\n");
        return;
    }

    newNode->data = v;
    newNode->duration = duration;
    newNode->bill = bill;
    newNode->exit = exitTime;

    newNode->next = top;
    top = newNode;
}


// Calculate parking charge
int calculateCharge(time_t entry, time_t exitTime)
{
    double seconds;
    int hours;

    seconds = difftime(exitTime, entry);

    hours = (int)(seconds / 3600);

    if (seconds > hours * 3600)
        hours++;

    if (hours < 1)
        hours = 1;

    return hours * RATE;
}


// 1. Park Vehicle
void parkVehicle()
{
    struct Vehicle v;

    printf("\nEnter Vehicle ID: ");
    scanf("%d", &v.id);

    if (vehicleExists(v.id))
    {
        printf("Vehicle ID already exists!\n");
        return;
    }

    printf("Enter Vehicle Number: ");
    scanf("%19s", v.number);

    printf("Enter Vehicle Type: ");
    scanf("%19s", v.type);

    v.entry = time(NULL);

    if (parkedCount < CAPACITY)
    {
        addToParking(v);

        printf("\nVehicle parked successfully!\n");
    }
    else
    {
        enqueue(v);

        printf("\nParking Full!\n");
        printf("Vehicle added to waiting queue.\n");
    }
}


// 2. Exit Vehicle
void exitVehicle()
{
    int id, found = 0;

    struct ParkNode *temp = parkHead;
    struct ParkNode *prev = NULL;

    time_t exitTime;

    double duration;
    int bill;

    printf("\nEnter Vehicle ID to Exit: ");
    scanf("%d", &id);

    while (temp != NULL)
    {
        if (temp->data.id == id)
        {
            found = 1;
            break;
        }

        prev = temp;
        temp = temp->next;
    }

    if (!found)
    {
        printf("Vehicle not found in parking area!\n");
        return;
    }

    exitTime = time(NULL);

    duration = difftime(exitTime, temp->data.entry) / 3600.0;

    bill = calculateCharge(temp->data.entry, exitTime);

    printf("\n----- EXIT DETAILS -----\n");

    printf("Vehicle ID: %d\n", temp->data.id);
    printf("Vehicle Number: %s\n", temp->data.number);
    printf("Duration: %.2f hours\n", duration);
    printf("Parking Bill: Rs.%d\n", bill);

    // Push into Exit History Stack
    push(temp->data, duration, bill, exitTime);

    // Delete from SLL
    if (prev == NULL)
        parkHead = temp->next;
    else
        prev->next = temp->next;

    free(temp);

    parkedCount--;

    printf("\nVehicle exited successfully!\n");

    // Move waiting vehicle into parking
    if (front != NULL)
    {
        struct Vehicle v = dequeue();

        // Start parking time when actual parking begins
        v.entry = time(NULL);

        addToParking(v);

        printf("\nWaiting vehicle %s moved to parking.\n",
               v.number);
    }
}


// 3. Search Vehicle
void searchVehicle()
{
    int id, found = 0;

    struct ParkNode *p = parkHead;
    struct QueueNode *q = front;

    printf("\nEnter Vehicle ID to Search: ");
    scanf("%d", &id);

    while (p != NULL)
    {
        if (p->data.id == id)
        {
            printf("\nVehicle Found in Parking Area!\n");
            printf("Vehicle Number: %s\n", p->data.number);
            printf("Vehicle Type: %s\n", p->data.type);

            found = 1;
            break;
        }

        p = p->next;
    }

    if (!found)
    {
        while (q != NULL)
        {
            if (q->data.id == id)
            {
                printf("\nVehicle Found in Waiting Queue!\n");
                printf("Vehicle Number: %s\n", q->data.number);
                printf("Vehicle Type: %s\n", q->data.type);

                found = 1;
                break;
            }

            q = q->next;
        }
    }

    if (!found)
        printf("\nVehicle Not Found!\n");
}


// 4. Display Parked Vehicles
void displayParked()
{
    struct ParkNode *temp = parkHead;

    if (temp == NULL)
    {
        printf("\nNo Vehicles Parked!\n");
        return;
    }

    printf("\n----- PARKED VEHICLES -----\n");

    while (temp != NULL)
    {
        printf("\nID: %d", temp->data.id);
        printf("\nNumber: %s", temp->data.number);
        printf("\nType: %s\n", temp->data.type);

        temp = temp->next;
    }
}


// 5. Display Waiting Queue
void displayQueue()
{
    struct QueueNode *temp = front;

    if (temp == NULL)
    {
        printf("\nWaiting Queue is Empty!\n");
        return;
    }

    printf("\n----- WAITING VEHICLES -----\n");

    while (temp != NULL)
    {
        printf("\nID: %d", temp->data.id);
        printf("\nNumber: %s", temp->data.number);
        printf("\nType: %s\n", temp->data.type);

        temp = temp->next;
    }
}


// 6. Display Exit History
void displayHistory()
{
    struct StackNode *temp = top;

    if (temp == NULL)
    {
        printf("\nNo Exit History Available!\n");
        return;
    }

    printf("\n----- EXIT HISTORY (LIFO) -----\n");

    while (temp != NULL)
    {
        printf("\nVehicle ID: %d", temp->data.id);
        printf("\nVehicle Number: %s", temp->data.number);
        printf("\nDuration: %.2f hours", temp->duration);
        printf("\nBill: Rs.%.2f\n", temp->bill);

        temp = temp->next;
    }
}


// 7. Calculate Parking Bill
void calculateBill()
{
    int id, found = 0;

    struct ParkNode *temp = parkHead;

    time_t currentTime;

    printf("\nEnter Vehicle ID: ");
    scanf("%d", &id);

    currentTime = time(NULL);

    while (temp != NULL)
    {
        if (temp->data.id == id)
        {
            double duration;

            int bill;

            duration = difftime(currentTime,
                                temp->data.entry) / 3600.0;

            bill = calculateCharge(temp->data.entry,
                                   currentTime);

            printf("\n----- PARKING BILL -----\n");

            printf("Vehicle ID: %d\n", id);
            printf("Duration: %.2f hours\n", duration);
            printf("Rate: Rs.%d per hour\n", RATE);
            printf("Total Bill: Rs.%d\n", bill);

            found = 1;
            break;
        }

        temp = temp->next;
    }

    if (!found)
        printf("\nVehicle not found in parking area!\n");
}


// 8. Save Records into File
void saveRecords()
{
    FILE *fp;

    struct ParkNode *p;
    struct QueueNode *q;
    struct StackNode *s;

    fp = fopen("parking_records.txt", "w");

    if (fp == NULL)
    {
        printf("\nFile Opening Failed!\n");
        return;
    }

    fprintf(fp, "PARKING MANAGEMENT SYSTEM\n");

    fprintf(fp, "\n--- PARKED VEHICLES ---\n");

    p = parkHead;

    while (p != NULL)
    {
        fprintf(fp, "ID: %d Number: %s Type: %s\n",
                p->data.id,
                p->data.number,
                p->data.type);

        p = p->next;
    }

    fprintf(fp, "\n--- WAITING QUEUE ---\n");

    q = front;

    while (q != NULL)
    {
        fprintf(fp, "ID: %d Number: %s Type: %s\n",
                q->data.id,
                q->data.number,
                q->data.type);

        q = q->next;
    }

    fprintf(fp, "\n--- EXIT HISTORY ---\n");

    s = top;

    while (s != NULL)
    {
        fprintf(fp,
                "ID: %d Number: %s Duration: %.2f Bill: %.2f\n",
                s->data.id,
                s->data.number,
                s->duration,
                s->bill);

        s = s->next;
    }

    fclose(fp);

    printf("\nRecords Saved Successfully!\n");
}


// Main Function
int main()
{
    int choice;

    do
    {
        printf("\n=========================================\n");
        printf("       PARKING MANAGEMENT SYSTEM\n");
        printf("=========================================\n");

        printf("1. Park Vehicle\n");
        printf("2. Exit Vehicle\n");
        printf("3. Search Vehicle\n");
        printf("4. Display Parked Vehicles\n");
        printf("5. Display Waiting Queue\n");
        printf("6. Display Exit History\n");
        printf("7. Calculate Parking Bill\n");
        printf("8. Save Records\n");
        printf("9. Exit Application\n");

        printf("=========================================\n");

        printf("Enter Your Choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                parkVehicle();
                break;

            case 2:
                exitVehicle();
                break;

            case 3:
                searchVehicle();
                break;

            case 4:
                displayParked();
                break;

            case 5:
                displayQueue();
                break;

            case 6:
                displayHistory();
                break;

            case 7:
                calculateBill();
                break;

            case 8:
                saveRecords();
                break;

            case 9:
                printf("\nThank You!\n");
                break;

            default:
                printf("\nInvalid Choice!\n");
        }

    } while (choice != 9);

    return 0;
}

