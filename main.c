#include "portal.h"

int main()
{
    int choice;
    initStack();
    printf("Loading saved records...\n");
    loadCourses();
    loadStudents();
    loadRegistrations();
    loadCounters();
    loadWaitingList();
    loadHistory();
    do
    {
        printf("\n===============================\n");
        printf("COURSE MANAGEMENT PORTAL\n");
        printf("===============================\n");
        printf("1.Course Management\n");
        printf("2.Student Management\n");
        printf("3.Course Registration\n");
        printf("4.Waiting List Management\n");
        printf("5.Reports and Analytics\n");
        printf("6.Undo last operation\n");
        printf("7.View Activity History\n");
        printf("8.Save All Records\n");
        printf("9.Exit\n");
        printf("===============================\n");
        printf("Enter your choice: ");
        choice = readInt();
        switch (choice)
        {
            case 1:
                coursemanagement();
                break;
            case 2:
                studentmanagement();
                break;
            case 3:
                courseregistration();
                break;
            case 4:
                waitinglistmanagement();
                break;
            case 5:
                reportsandanalytics();
                break;
            case 6:
                undolastoperation();
                pauseScreen();
                break;
            case 7:
                viewactivityhistory();
                pauseScreen();
                break;
            case 8:
                saveallrecords();
                pauseScreen();
                break;
            case 9:
                break;
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    } while (choice != 9);
    printf("Saving all records before exit...\n");
    saveallrecords();
    freeAllLists();
    printf("Thank you for using the Course Management Portal.\n");
    return 0;
}
