#include <stdio.h>
#include <string.h>

#define MAX_ORDERS 100
#define PRICE_PER_CLOTH 10.0

typedef enum {
    RECEIVED = 0,
    WASHING,
    READY,
    DELIVERED
} Status;

typedef struct {
    int token;
    char customer[50];
    int clothes;
    double bill;
    Status status;
} Order;

Order orders[MAX_ORDERS];
int orderCount = 0;
int nextToken = 1001;

const char *statusName(Status status) {
    switch (status) {
        case RECEIVED: return "Received";
        case WASHING: return "Washing";
        case READY: return "Ready";
        case DELIVERED: return "Delivered";
        default: return "Unknown";
    }
}

void addOrder(void) {
    if (orderCount >= MAX_ORDERS) {
        printf("\nOrder limit reached.\n");
        return;
    }

    Order *o = &orders[orderCount];

    printf("\nEnter customer name: ");
    scanf(" %49[^\n]", o->customer);

    printf("Enter number of clothes: ");
    if (scanf("%d", &o->clothes) != 1 || o->clothes <= 0) {
        printf("Invalid number of clothes. Order not added.\n");
        while (getchar() != '\n');
        return;
    }

    o->token = nextToken++;
    o->bill = o->clothes * PRICE_PER_CLOTH;
    o->status = RECEIVED;
    orderCount++;

    printf("\nOrder added successfully!\n");
    printf("Token number : %d\n", o->token);
    printf("Customer     : %s\n", o->customer);
    printf("Clothes      : %d\n", o->clothes);
    printf("Total bill   : Rs. %.2f\n", o->bill);
}

void displayOrders(void) {
    int i;

    if (orderCount == 0) {
        printf("\nNo orders found.\n");
        return;
    }

    printf("\n%-8s %-20s %-8s %-12s %-12s\n",
           "Token", "Customer", "Clothes", "Bill(Rs.)", "Status");
    printf("---------------------------------------------------------------------\n");

    for (i = 0; i < orderCount; i++) {
        printf("%-8d %-20.20s %-8d %-12.2f %-12s\n",
               orders[i].token, orders[i].customer, orders[i].clothes,
               orders[i].bill, statusName(orders[i].status));
    }
}

int findOrder(int token) {
    int i;
    for (i = 0; i < orderCount; i++) {
        if (orders[i].token == token) return i;
    }
    return -1;
}

void updateStatus(void) {
    int token, choice, index;

    printf("\nEnter token number: ");
    if (scanf("%d", &token) != 1) {
        printf("Invalid token.\n");
        while (getchar() != '\n');
        return;
    }

    index = findOrder(token);
    if (index == -1) {
        printf("Order with token %d was not found.\n", token);
        return;
    }

    printf("\nCurrent status: %s\n", statusName(orders[index].status));
    printf("1. Received\n2. Washing\n3. Ready\n4. Delivered\n");
    printf("Choose new status: ");

    if (scanf("%d", &choice) != 1 || choice < 1 || choice > 4) {
        printf("Invalid status choice.\n");
        while (getchar() != '\n');
        return;
    }

    orders[index].status = (Status)(choice - 1);
    printf("Order %d status updated to %s.\n",
           token, statusName(orders[index].status));
}

void displayReadyOrders(void) {
    int i, found = 0;

    printf("\nREADY ORDERS - NOT YET COLLECTED\n");
    printf("%-8s %-20s %-8s %-12s\n",
           "Token", "Customer", "Clothes", "Bill(Rs.)");
    printf("--------------------------------------------------------\n");

    for (i = 0; i < orderCount; i++) {
        if (orders[i].status == READY) {
            printf("%-8d %-20.20s %-8d %-12.2f\n",
                   orders[i].token, orders[i].customer,
                   orders[i].clothes, orders[i].bill);
            found = 1;
        }
    }

    if (!found) {
        printf("No ready orders are waiting for collection.\n");
    }
}

int main(void) {
    int choice;

    do {
        printf("\n========== LAUNDRY SHOP TOKEN TRACKER ==========\n");
        printf("1. Add new laundry order\n");
        printf("2. View all orders\n");
        printf("3. Update order status\n");
        printf("4. View ready orders (not collected)\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Please enter a valid number.\n");
            while (getchar() != '\n');
            continue;
        }

        switch (choice) {
            case 1: addOrder(); break;
            case 2: displayOrders(); break;
            case 3: updateStatus(); break;
            case 4: displayReadyOrders(); break;
            case 5: printf("\nThank you for using Laundry Shop Token Tracker!\n"); break;
            default: printf("\nInvalid choice. Please try again.\n");
        }
    } while (choice != 5);

    return 0;
}
