#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "pharmacy.txt"

struct Medicine {
    int id;
    char name[50];
    int quantity;
    float price;
    char mfg_date[15];
    char exp_date[15];
};

// ✅ Add a new medicine
void addMedicine() {
    struct Medicine m;
    FILE *fp = fopen("pharmacy.txt", "a");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    printf("\nEnter Medicine ID: ");
    scanf("%d", &m.id);
    printf("Enter Medicine Name: ");
    scanf(" %[^\n]", m.name);
    printf("Enter Quantity: ");
    scanf("%d", &m.quantity);
    printf("Enter Price per Unit: ");
    scanf("%f", &m.price);
    printf("Enter Manufacture Date (dd-mm-yyyy): ");
    scanf("%s", m.mfg_date);
    printf("Enter Expiry Date (dd-mm-yyyy): ");
    scanf("%s", m.exp_date);

    fprintf(fp, "MEDICINE ID:%d\nMEDICINE NAME:%s\nMEDICINE QUANTITY:%d\nMEDICINE PRICE:%.2f\nMEDICINE MANUFACTURTE DATE:%s\nMEDICINE EXPIROY DATE:%s\n",
            m.id, m.name, m.quantity, m.price, m.mfg_date, m.exp_date);
    fclose(fp);

    printf("\n✅ Medicine record added successfully!\n");
}

// ✅ Display all medicines
void displayAll() {
    struct Medicine m;
    FILE *fp = fopen("pharmacy.txt", "r");
    char line[200];

    if (fp == NULL) {
        printf("\nNo records found!\n");
        return;
    }

    printf("\n========== PHARMACY RECORDS ==========\n");

    while (fgets(line, sizeof(line), fp)) {
        if (sscanf(line, "%d,%49[^,],%d,%f,%14[^,],%14[^\n]",
                   &m.id, m.name, &m.quantity, &m.price, m.mfg_date, m.exp_date) == 6) {
            printf("\nMedicine ID: %d\n", m.id);
            printf("Medicine Name: %s\n", m.name);
            printf("Medicine Quantity: %d\n", m.quantity);
            printf("Medicine Price: %.2f\n", m.price);
            printf("Manufacture Date: %s\n", m.mfg_date);
            printf("Expiry Date: %s\n", m.exp_date);
        }
    }
    fclose(fp);
}

// ✅ Search a medicine by ID
void searchMedicine() {
    struct Medicine m;
    int id, found = 0;
    FILE *fp = fopen("pharmacy.txt", "r");
    char line[200];

    if (fp == NULL) {
        printf("\nNo records found!\n");
        return;
    }

    printf("\nEnter Medicine ID to search: ");
    scanf("%d", &id);

    while (fgets(line, sizeof(line), fp)) {
        if (sscanf(line, "%d,%49[^,],%d,%f,%14[^,],%14[^\n]",
                   &m.id, m.name, &m.quantity, &m.price, m.mfg_date, m.exp_date) == 6) {
            if (m.id == id) {
                found = 1;
                printf("\n✅ Medicine Found!\n");
                printf("ID: %d\nName: %s\nQuantity: %d\nPrice: %.2f\nMFG: %s\nEXP: %s\n",
                       m.id, m.name, m.quantity, m.price, m.mfg_date, m.exp_date);
                break;
            }
        }
    }

    if (!found)
        printf("\n❌ Medicine with ID %d not found!\n", id);

    fclose(fp);
}

// ✅ Update medicine details
void updateMedicine() {
    struct Medicine m;
    int id, found = 0;
    FILE *fp = fopen("pharmacy.txt", "r");
    FILE *temp = fopen("temp.txt", "w");
    char line[200];

    if (fp == NULL || temp == NULL) {
        printf("\nError opening file!\n");
        return;
    }

    printf("\nEnter Medicine ID to update: ");
    scanf("%d", &id);

    while (fgets(line, sizeof(line), fp)) {
        if (sscanf(line, "%d,%49[^,],%d,%f,%14[^,],%14[^\n]",
                   &m.id, m.name, &m.quantity, &m.price, m.mfg_date, m.exp_date) == 6) {
            if (m.id == id) {
                found = 1;
                printf("\nEnter new details:\n");
                printf("Enter Medicine Name: ");
                scanf(" %[^\n]", m.name);
                printf("Enter Quantity: ");
                scanf("%d", &m.quantity);
                printf("Enter Price per Unit: ");
                scanf("%f", &m.price);
                printf("Enter Manufacture Date: ");
                scanf("%s", m.mfg_date);
                printf("Enter Expiry Date: ");
                scanf("%s", m.exp_date);
            }
            fprintf(temp, "%d,%s,%d,%.2f,%s,%s\n",
                    m.id, m.name, m.quantity, m.price, m.mfg_date, m.exp_date);
        }
    }

    fclose(fp);
    fclose(temp);

    remove("pharmacy.txt");
    rename("temp.txt","pharmacy.txt");

    if (found)
        printf("\n✅ Record updated successfully!\n");
    else
        printf("\n❌ Medicine with ID %d not found!\n", id);
}

// ✅ Delete a record
void deleteMedicine() {
    struct Medicine m;
    int id, found = 0;
	FILE *fp = fopen("pharmacy.txt", "r");
    FILE *temp = fopen("temp.txt", "w");
    char line[200];

    if (fp == NULL || temp == NULL) {
        printf("\nError opening file!\n");
        return;
    }

    printf("\nEnter Medicine ID to delete: ");
    scanf("%d", &id);

    while (fgets(line, sizeof(line), fp)) {
        if (sscanf(line, "%d,%49[^,],%d,%f,%14[^,],%14[^\n]",
                   &m.id, m.name, &m.quantity, &m.price, m.mfg_date, m.exp_date) == 6) {
            if (m.id == id)
                found = 1;
            else
                fprintf(temp, "%d,%s,%d,%.2f,%s,%s\n",
                        m.id, m.name, m.quantity, m.price, m.mfg_date, m.exp_date);
        }
    }

    fclose(fp);
    fclose(temp);

    remove("pharmacy.txt");
    rename("temp.txt","pharmacy.txt");

    if (found)
        printf("\n✅ Record deleted successfully!\n");
    else
        printf("\n❌ Medicine with ID %d not found!\n", id);
}

// ✅ Main Menu
int main() {
    int choice;
    do {
        printf("\n========== PHARMACY MANAGEMENT SYSTEM ==========\n");
        printf("1. Add Medicine\n");
        printf("2. Display All Medicines\n");
        printf("3. Search Medicine by ID\n");
        printf("4. Update Medicine\n");
        printf("5. Delete Medicine\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addMedicine(); break;
            case 2: displayAll(); break;
            case 3: searchMedicine(); break;
            case 4: updateMedicine(); break;
            case 5: deleteMedicine(); break;
            case 6: printf("\nExiting... Thank you!\n"); break;
            default: printf("\n❌ Invalid choice! Try again.\n");
        }
    } while (choice != 6);

    return 0;
}
