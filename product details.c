#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define N 5

struct Product {
    int id;
    char name[30];
    int quantity;
    float price;
    float total;
};

int main() {
    struct Product p[N];
    FILE *fp;
    int i, searchId, found = 0;
    float grandTotal = 0;

    // Taking input
    printf("Enter Product Details:\n");
    for (i = 0; i < N; i++) {
        printf("\nProduct %d\n", i + 1);
        printf("Product ID: ");
        scanf("%d", &p[i].id);

        printf("Product Name: ");
        scanf("%s", p[i].name);

        printf("Quantity: ");
        scanf("%d", &p[i].quantity);

        printf("Price: ");
        scanf("%f", &p[i].price);

        p[i].total = p[i].quantity * p[i].price;
    }

    // Save to file
    fp = fopen("products.txt", "w");
    for (i = 0; i < N; i++) {
        fprintf(fp, "%d %s %d %.2f %.2f\n",
                p[i].id, p[i].name, p[i].quantity, p[i].price, p[i].total);
    }
    fclose(fp);

    // Read from file and display
    fp = fopen("products.txt", "r");

    printf("\n------------------------------------------------------------\n");
    printf("ID\tName\tQty\tPrice\tTotal\n");
    printf("------------------------------------------------------------\n");

    while (fscanf(fp, "%d %s %d %f %f",
                  &p[0].id, p[0].name, &p[0].quantity,
                  &p[0].price, &p[0].total) != EOF) {

        printf("%d\t%s\t%d\t%.2f\t%.2f\n",
               p[0].id, p[0].name, p[0].quantity,
               p[0].price, p[0].total);

        grandTotal += p[0].total;
    }

    printf("------------------------------------------------------------\n");
    printf("Total Bill: %.2f\n", grandTotal);
    fclose(fp);

    // Search product by ID
    printf("\nEnter Product ID to search: ");
    scanf("%d", &searchId);

    fp = fopen("products.txt", "r");
    while (fscanf(fp, "%d %s %d %f %f",
                  &p[0].id, p[0].name, &p[0].quantity,
                  &p[0].price, &p[0].total) != EOF) {

        if (p[0].id == searchId) {
            printf("\nProduct Found!\n");
            printf("ID: %d\nName: %s\nQuantity: %d\nPrice: %.2f\nTotal: %.2f\n",
                   p[0].id, p[0].name, p[0].quantity,
                   p[0].price, p[0].total);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("\nProduct not found!\n");
    }

    fclose(fp);
    return 0;
}