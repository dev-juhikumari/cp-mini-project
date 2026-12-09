#include <stdio.h>

#define GST_RATE        0.05
#define COMBO_DISCOUNT  10
#define BULK_LIMIT      300
#define BULK_DISCOUNT   0.05
#define MAX_QTY         20

int main()
{

    char itemName[6][15] = { "Samosa", "Vada Pav", "Sandwich",
                             "Masala Dosa", "Cold Coffee", "Thali" };
    int itemPrice[6] = { 15, 20, 40, 60, 35, 90 };
    int qty[6];

    int choice, quantity, i;
    int token = 100;
    int nextCustomer;
    float total, discount, gst, finalAmount, cash;

    printf("====== WELCOME TO COLLEGE CANTEEN ======\n");
    printf("Offers:\n");
    printf(" 1. Vada Pav + Cold Coffee -> Rs 10 off\n");
    printf(" 2. Bill above Rs 300      -> 5%% off\n");

    do
    {
        token++;
        for (i = 0; i < 6; i++)
            qty[i] = 0;

        printf("\n------ Token No: %d ------\n", token);

        while (1)
        {
            printf("\n----- MENU -----\n");
            for (i = 0; i < 6; i++)
                printf("%d. %-12s Rs %d\n", i + 1, itemName[i], itemPrice[i]);
            printf("0. Finish order\n");

            printf("Enter item number: ");
            if (scanf("%d", &choice) != 1)
            {
                while (getchar() != '\n');
                printf("Please enter a number!\n");
                continue;
            }

            if (choice == 0)
                break;

            if (choice < 1 || choice > 6)
            {
                printf("Invalid item! Try again.\n");
                continue;
            }

            printf("Enter quantity (1-%d): ", MAX_QTY);
            if (scanf("%d", &quantity) != 1)
            {
                while (getchar() != '\n');
                printf("Please enter a number!\n");
                continue;
            }

            if (quantity < 1 || quantity > MAX_QTY)
            {
                printf("Quantity must be between 1 and %d!\n", MAX_QTY);
                continue;
            }

            qty[choice - 1] += quantity;
            printf("Added %d x %s\n", quantity, itemName[choice - 1]);
        }

        total = 0;
        for (i = 0; i < 6; i++)
            total += qty[i] * itemPrice[i];

        if (total == 0)
        {
            printf("No items ordered.\n");
        }
        else
        {
            discount = 0;

            if (qty[1] > 0 && qty[4] > 0)
                discount += COMBO_DISCOUNT;

            if (total > BULK_LIMIT)
                discount += total * BULK_DISCOUNT;

            gst = (total - discount) * GST_RATE;
            finalAmount = total - discount + gst;
            finalAmount = (int)(finalAmount * 100 + 0.5) / 100.0;

            printf("\n=============== BILL ===============\n");
            printf("Token No: %d\n", token);
            printf("------------------------------------\n");
            for (i = 0; i < 6; i++)
            {
                if (qty[i] > 0)
                    printf("%-12s %2d x %3d = Rs %6d\n",
                           itemName[i], qty[i], itemPrice[i], qty[i] * itemPrice[i]);
            }
            printf("------------------------------------\n");
            printf("Total          : Rs %8.2f\n", total);
            printf("Discount       : Rs %8.2f\n", discount);
            printf("GST (5%%)       : Rs %8.2f\n", gst);
            printf("Final Amount   : Rs %8.2f\n", finalAmount);
            printf("====================================\n");

            do
            {
                printf("Enter cash received: Rs ");
                if (scanf("%f", &cash) != 1)
                {
                    while (getchar() != '\n');
                    cash = 0;
                }
                if (cash < finalAmount)
                    printf("Not enough cash!\n");
            } while (cash < finalAmount);

            printf("Change to return: Rs %.2f\n", cash - finalAmount);
            printf("Thank you! Visit again.\n");
        }

        printf("\nNext customer? (1 = Yes, 0 = No): ");
        if (scanf("%d", &nextCustomer) != 1)
        {
            while (getchar() != '\n');
            nextCustomer = 1;
        }

    } while (nextCustomer == 1);

    printf("\nCanteen closed. Goodbye!\n");
    return 0;
}