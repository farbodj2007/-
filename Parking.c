#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CARS 100
#define HOUR_RATE 10

typedef struct {
    int id;
    char plate[15];
    int entryHour, entryMin;
    int exitHour, exitMin;
    int isActive;
} CarRecord;

CarRecord cars[MAX_CARS];
int carCount = 0;
int capacity = 0;

// تابع محاسبه هزینه
int calculateCost(int entryHour, int entryMin, int exitHour, int exitMin) {
    int totalMinutes = (exitHour * 60 + exitMin) - (entryHour * 60 + entryMin);
    if (totalMinutes <= 0) totalMinutes += 24 * 60; // اگر بیشتر از یک روز شود
    int hours = (totalMinutes + 59) / 60; // گرد کردن به بالا
    return hours * HOUR_RATE;
}

// تابع بررسی پلاک تکراری
int isDuplicatePlate(char plate[]) {
    for (int i = 0; i < carCount; i++) {
        if (cars[i].isActive == 1 && strcmp(cars[i].plate, plate) == 0) {
            return 1;
        }
    }
    return 0;
}

// تابع شمارش خودروهای فعال
int countActiveCars() {
    int count = 0;
    for (int i = 0; i < carCount; i++) {
        if (cars[i].isActive == 1) {
            count++;
        }
    }
    return count;
}

// تابع تنظیم ظرفیت
void setCapacity() {
    printf("Enter parking capacity: ");
    scanf("%d", &capacity);
    printf("Capacity set to %d\n", capacity);
}

// تابع ثبت ورود خودرو
void carEntry() {
    if (capacity == 0) {
        printf("Please set capacity first!\n");
        return;
    }

    if (countActiveCars() >= capacity) {
        printf("Parking is full!\n");
        return;
    }

    if (carCount >= MAX_CARS) {
        printf("Maximum record limit reached!\n");
        return;
    }

    CarRecord newCar;
    newCar.id = carCount + 1;

    printf("Enter license plate: ");
    scanf("%s", newCar.plate);

    if (isDuplicatePlate(newCar.plate)) {
        printf("Car with this plate is already in the parking!\n");
        return;
    }

    printf("Enter entry time (hour minute): ");
    scanf("%d %d", &newCar.entryHour, &newCar.entryMin);

    newCar.exitHour = 0;
    newCar.exitMin = 0;
    newCar.isActive = 1;

    cars[carCount] = newCar;
    carCount++;

    printf("Car entered successfully. ID: %d\n", newCar.id);
}

// تابع ثبت خروج خودرو
void carExit() {
    char plate[15];
    printf("Enter license plate: ");
    scanf("%s", plate);

    for (int i = 0; i < carCount; i++) {
        if (cars[i].isActive == 1 && strcmp(cars[i].plate, plate) == 0) {
            printf("Enter exit time (hour minute): ");
            scanf("%d %d", &cars[i].exitHour, &cars[i].exitMin);

            int cost = calculateCost(cars[i].entryHour, cars[i].entryMin,
                                     cars[i].exitHour, cars[i].exitMin);

            printf("\n=== Parking Receipt ===\n");
            printf("Plate: %s\n", cars[i].plate);
            printf("Entry: %02d:%02d\n", cars[i].entryHour, cars[i].entryMin);
            printf("Exit: %02d:%02d\n", cars[i].exitHour, cars[i].exitMin);
            printf("Cost: %d units\n", cost);
            printf("==================\n");

            cars[i].isActive = 0;
            return;
        }
    }

    printf("Car not found or already exited!\n");
}

// تابع نمایش خودروهای فعال
void listActiveCars() {
    int activeCount = 0;
    printf("\n=== Active Cars ===\n");
    for (int i = 0; i < carCount; i++) {
        if (cars[i].isActive == 1) {
            printf("ID: %d, Plate: %s, Entry: %02d:%02d\n",
                   cars[i].id, cars[i].plate,
                   cars[i].entryHour, cars[i].entryMin);
            activeCount++;
        }
    }
    if (activeCount == 0) {
        printf("No active cars.\n");
    }
    printf("==================\n");
}

// تابع جستجو بر اساس پلاک
void searchByPlate() {
    char plate[15];
    printf("Enter license plate: ");
    scanf("%s", plate);

    for (int i = 0; i < carCount; i++) {
        if (strcmp(cars[i].plate, plate) == 0) {
            printf("\n=== Car Found ===\n");
            printf("ID: %d\n", cars[i].id);
            printf("Plate: %s\n", cars[i].plate);
            printf("Entry: %02d:%02d\n", cars[i].entryHour, cars[i].entryMin);
            printf("Exit: %02d:%02d\n", cars[i].exitHour, cars[i].exitMin);
            printf("Status: %s\n", cars[i].isActive ? "Active" : "Exited");
            printf("==================\n");
            return;
        }
    }

    printf("Car not found!\n");
}

// تابع نمایش خلاصه
void showSummary() {
    int active = countActiveCars();
    printf("\n=== Parking Summary ===\n");
    printf("Total records: %d\n", carCount);
    printf("Active cars: %d\n", active);
    printf("Available: %d/%d\n", capacity - active, capacity);
    printf("==================\n");
}

// تابع ذخیره در فایل
void saveToFile() {
    FILE *file = fopen("parking.txt", "w");
    if (file == NULL) {
        printf("Error opening file!\n");
        return;
    }

    for (int i = 0; i < carCount; i++) {
        fprintf(file, "%d|%s|%d|%d|%d|%d|%d\n",
                cars[i].id,
                cars[i].plate,
                cars[i].entryHour,
                cars[i].entryMin,
                cars[i].exitHour,
                cars[i].exitMin,
                cars[i].isActive);
    }

    fclose(file);
    printf("Data saved to parking.txt\n");
}

// تابع بارگذاری از فایل
void loadFromFile() {
    FILE *file = fopen("parking.txt", "r");
    if (file == NULL) {
        printf("No existing data found.\n");
        return;
    }

    carCount = 0;
    while (fscanf(file, "%d|%14[^|]|%d|%d|%d|%d|%d\n",
                  &cars[carCount].id,
                  cars[carCount].plate,
                  &cars[carCount].entryHour,
                  &cars[carCount].entryMin,
                  &cars[carCount].exitHour,
                  &cars[carCount].exitMin,
                  &cars[carCount].isActive) == 7) {
        carCount++;
        if (carCount >= MAX_CARS) break;
    }

    fclose(file);
    printf("Loaded %d records from file.\n", carCount);
}

// تابع نمایش منو
void displayMenu() {
    printf("\n=== Parking Management System ===\n");
    printf("1. Set capacity\n");
    printf("2. Car entry\n");
    printf("3. Car exit\n");
    printf("4. List active cars\n");
    printf("5. Search by plate\n");
    printf("6. Show summary\n");
    printf("7. Save to file\n");
    printf("8. Exit\n");
    printf("Enter your choice (1-8): ");
}

int main() {
    int choice;

    // بارگذاری داده‌های قبلی
    loadFromFile();

    do {
        displayMenu();
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                setCapacity();
                break;
            case 2:
                carEntry();
                break;
            case 3:
                carExit();
                break;
            case 4:
                listActiveCars();
                break;
            case 5:
                searchByPlate();
                break;
            case 6:
                showSummary();
                break;
            case 7:
                saveToFile();
                break;
            case 8:
                saveToFile(); // ذخیره خودکار قبل از خروج
                printf("Goodbye!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 8);

    return 0;
}