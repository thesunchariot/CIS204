// Zia Anderson
// Chpt 9 PA

#include <stdio.h>

int main(void) {
    // File Declarations
    FILE* inFile = NULL;
    FILE* outFile = NULL;

    // Variable Declarations
    char fileName[26];
    char lastName[26];
    char firstName[26];

    int midterm1;
    int midterm2;
    int finalScore;

    double average;
    char grade;

    int midterm1Total;
    int midterm2Total;
    int finalScoreTotal;
    int studentCount;


    // Ask user for file name
    printf("Enter the name of the file: ");
    scanf("%25s", fileName);

    // Open input file
    inFile = fopen(fileName, "r");
    // Check if input file could be opened
    if (inFile == NULL) {
        printf("Could not open file.\n");
        return 1;
    }

    // Create output file
    outFile = fopen("report.txt", "w");
    // Check if output file was created
    if (outFile == NULL) {
        printf("report.txt file could not be created.\n");
        // Close file
        fclose(inFile);
        return 1;
    }

    // Read student info
    while (fscanf(inFile, "%49s %49s %d %d %d", lastName, firstName, &midterm1, &midterm2, &finalScore) == 5) {
       
        // Calculate average
        average = (midterm1 + midterm2 + finalScore) / 3.0;

        // Calculate grade
        if (average >= 90) {
            grade = 'A';
        } else if (average < 90 && average >= 80) {
            grade = 'B';
        } else if (average < 80 && average >= 70) {
            grade = 'C';
        } else if (average < 70 && average >= 60) {
            grade = 'D';
        } else {
            grade = 'F';
        }

        // Write student info to file
        fprintf(outFile, "%s\t%s\t%d\t%d\t%d\t%c\n", lastName, firstName, midterm1, midterm2, finalScore, grade);

        // Add test scores to total
        midterm1Total += midterm1;
        midterm2Total += midterm2;
        finalScoreTotal += finalScore;

        // Increment student count
        studentCount++;

    }

    // Calculate and write test totals
    if (studentCount > 0) {
        fprintf(outFile, "\nAverages:  midterm1 %.2f, midterm2 %.2f, final %.2f",
            (double)midterm1Total / studentCount,
            (double)midterm2Total / studentCount,
            (double)finalScoreTotal / studentCount);
    }

    // Close files
    fclose(inFile);
    fclose(outFile);

    // Give confirmation
    printf("The report.txt file has been created and written to!\n");

    return 0;

}