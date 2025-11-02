#include <stdio.h>

void updateSector(int grid[10][10], int row, int col, int flag, int value);
void querySector(int grid[10][10], int row, int col);
void systemDiagnostic(int grid[10][10], int rows, int cols);

int main() {
    int grid[10][10] = {0};
    int rows, cols;
    int choice, r, c, flag, value;

    printf("Enter grid rows and cols (max 10 each): ");
    scanf("%d %d", &rows, &cols);

    if (rows > 10 || cols > 10 || rows <= 0 || cols <= 0) {
        printf("Invalid size\n");
        return 0;
    }

    do {
        printf(" IESCO Power Grid \n");
        printf("1. Update Sector Status\n");
        printf("2. Query Sector Status\n");
        printf("3. Run System Diagnostic\n");
        printf("4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter sector (row col): ");
                scanf("%d %d", &r, &c);
                if (r >= rows || c >= cols || r < 0 || c < 0) {
                    printf("Invalid sector\n");
                    break;
                }
                printf("Enter flag (0=Power, 1=Overload, 2=Maintenance): ");
                scanf("%d", &flag);
                printf("Enter value (1=Set, 0=Clear): ");
                scanf("%d", &value);
                updateSector(grid, r, c, flag, value);
                break;

            case 2:
                printf("Enter sector (row col): ");
                scanf("%d %d", &r, &c);
                if (r >= rows || c >= cols || r < 0 || c < 0) {
                    printf("Invalid sector\n");
                    break;
                }
                querySector(grid, r, c);
                break;

            case 3:
                systemDiagnostic(grid, rows, cols);
                break;

            case 4:
                printf("Exiting system...\n");
                break;

            default:
                printf("Invalid choice\n");
        }
    } while (choice != 4);

    return 0;
}

void updateSector(int grid[10][10], int row, int col, int flag, int value) {
    if (value == 1)
        grid[row][col] |= (1 << flag);   // set 
    else
        grid[row][col] &= ~(1 << flag);  // 

    printf("Sector (%d,%d) updated. Current value: %d\n", row, col, grid[row][col]);
}

void querySector(int grid[10][10], int row, int col) {
    int s = grid[row][col];
    printf(" Sector (%d,%d) Status \n", row, col);
    printf("Power: %s\n", (s & (1 << 0)) ? "ON" : "OFF");
    printf("Overload: %s\n", (s & (1 << 1)) ? "YES" : "NO");
    printf("Maintenance: %s\n", (s & (1 << 2)) ? "REQUIRED" : "NO");
}

void systemDiagnostic(int grid[10][10], int rows, int cols) {
    int overload = 0, maintenance = 0;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (grid[i][j] & (1 << 1)) overload++;
            if (grid[i][j] & (1 << 2)) maintenance++;
        }
    }
    printf(" System Diagnostic \n");
    printf("Total overloaded sectors: %d\n", overload);
    printf("Total needing maintenance: %d\n", maintenance);
}

