#include <stdio.h>
#define ITEMS 5
#define MAX_ORDERS 100

int main(void)
{
    char food[ITEMS][20] = {"Idly", "Dosa", "Puri", "Meals", "Tea"};
    float price[ITEMS] = {30, 40, 35, 80, 15};
    int stock[ITEMS] = {30, 25, 20, 15, 50};
    int orderItem[MAX_ORDERS], orderQty[MAX_ORDERS];
    float orderBill[MAX_ORDERS];
    int orderCount = 0, choice, qty, i;
    float bill;

    do {
        printf("\n===== COLLEGE CANTEEN =====\n");
        printf("No.  Food       Price   Stock\n");
        for (i = 0; i < ITEMS; i++)
            printf("%-4d %-10s Rs.%-6.2f %d\n",
                   i+1, food[i], price[i], stock[i]);

        printf("\n1. Place Order\n2. View Order History\n3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter food item number: ");
            scanf("%d", &i);
            if (i < 1 || i > ITEMS) {
                printf("Invalid item number!\n");
                break;
            }
            printf("Enter quantity: ");
            scanf("%d", &qty);

            if (qty <= 0)
                printf("Quantity must be positive.\n");
            else if (qty > stock[i-1])
                printf("Sorry! Required stock is not available.\n");
            else if (orderCount >= MAX_ORDERS)
                printf("Order history is full.\n");
            else {
                bill = price[i-1] * qty;
                stock[i-1] -= qty;
                orderItem[orderCount] = i-1;
                orderQty[orderCount] = qty;
                orderBill[orderCount] = bill;
                orderCount++;

                printf("\nOrder placed successfully!\n");
                printf("Item: %s\n", food[i-1]);
                printf("Quantity: %d\n", qty);
                printf("Total Bill: Rs. %.2f\n", bill);
                printf("Remaining Stock: %d\n", stock[i-1]);
            }
            break;

        case 2:
            if (orderCount == 0)
                printf("No orders placed yet.\n");
            else {
                printf("\n===== ORDER HISTORY =====\n");
                printf("Item       Qty    Amount\n");
                for (i = 0; i < orderCount; i++)
                    printf("%-10s %-6d Rs. %.2f\n",
                           food[orderItem[i]], orderQty[i],
                           orderBill[i]);
            }
            break;

        case 3:
            printf("Thank you! Visit again.\n");
            break;
        default:
            printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 3);

    return 0;
}
