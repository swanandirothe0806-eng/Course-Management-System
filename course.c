#include "portal.h"

void printCourseHeader()
{
    printf("%-6s %-25s %-9s %-9s %-9s %-9s %s\n", "ID", "Course Name", "Duration", "Fees", "Capacity", "Enrolled", "Status");
    printf("-----------------------------------------------------------------------------------\n");
}

void printCourseRow(struct Course c)
{
    printf("%-6d %-25.25s %-9d %-9.2f %-9d %-9d %s\n", c.courseId, c.courseName, c.duration, c.fees,
           c.capacity, c.enrolledCount, statusText(c.status));
}

void printCourseDetails(struct Course c)
{
    printf("\nCourse ID     : %d\n", c.courseId);
    printf("Course Name   : %s\n", c.courseName);
    printf("Description   : %s\n", c.description);
    printf("Duration      : %d hours\n", c.duration);
    printf("Fees          : %.2f\n", c.fees);
    printf("Capacity      : %d\n", c.capacity);
    printf("Enrolled      : %d\n", c.enrolledCount);
    printf("Status        : %s\n", statusText(c.status));
}

void addCourse()
{
    struct Course c;
    struct UndoAction action;
    printf("\n--- Add New Course ---\n");
    printf("Enter Course ID: ");
    c.courseId = readInt();
    if (c.courseId <= 0)
    {
        printf("Error: Course ID must be a positive number.\n");
        return;
    }
    if (searchCourseNode(c.courseId) != NULL)
    {
        printf("Error: Course ID %d already exists.\n", c.courseId);
        return;
    }
    readRequired("Enter Course Name: ", c.courseName, 100);
    printf("Enter Description: ");
    readString(c.description, 200);
    c.duration = readPositiveInt("Enter Duration (hours): ");
    c.fees = readNonNegativeFloat("Enter Fees: ");
    c.capacity = readPositiveInt("Enter Capacity: ");
    c.enrolledCount = 0;
    c.status = 1;
    if (insertCourseNode(c) == 0)
        return;
    saveCourses();
    memset(&action, 0, sizeof(struct UndoAction));
    action.operationType = 1;
    action.recordId = c.courseId;
    action.previousStatus = 0;
    action.oldCourse = c;
    push(action);
    printf("Course saved successfully.\n");
}

void displayCourses()
{
    printf("\n--- All Courses ---\n");
    displayCourseList();
}

void searchCourse()
{
    int choice;
    int id;
    int found = 0;
    char key[100];
    struct CourseNode *node;
    printf("\n1.Search by Course ID\n");
    printf("2.Search by Course Name\n");
    printf("Enter your choice: ");
    choice = readInt();
    if (choice == 1)
    {
        printf("Enter Course ID: ");
        id = readInt();
        node = searchCourseNode(id);
        if (node == NULL)
            printf("Course not found.\n");
        else
            printCourseDetails(node->data);
    }
    else if (choice == 2)
    {
        printf("Enter Course Name (or part of it): ");
        readString(key, 100);
        node = courseHead;
        while (node != NULL)
        {
            if (containsText(node->data.courseName, key))
            {
                if (found == 0)
                    printCourseHeader();
                printCourseRow(node->data);
                found = 1;
            }
            node = node->next;
        }
        if (found == 0)
            printf("Course not found.\n");
    }
    else
        printf("Invalid choice.\n");
}

void updateCourse()
{
    int id;
    int newCapacity;
    struct CourseNode *node;
    struct UndoAction action;
    struct Course old;
    printf("\n--- Update Course ---\n");
    printf("Enter Course ID: ");
    id = readInt();
    node = searchCourseNode(id);
    if (node == NULL)
    {
        printf("Course not found.\n");
        return;
    }
    printCourseDetails(node->data);
    old = node->data;
    printf("\nEnter the new details:\n");
    readRequired("Enter Course Name: ", node->data.courseName, 100);
    printf("Enter Description: ");
    readString(node->data.description, 200);
    node->data.duration = readPositiveInt("Enter Duration (hours): ");
    node->data.fees = readNonNegativeFloat("Enter Fees: ");
    do
    {
        newCapacity = readPositiveInt("Enter Capacity: ");
        if (newCapacity < node->data.enrolledCount)
            printf("Capacity cannot be less than the enrolled students (%d).\n", node->data.enrolledCount);
    } while (newCapacity < node->data.enrolledCount);
    node->data.capacity = newCapacity;
    saveCourses();
    memset(&action, 0, sizeof(struct UndoAction));
    action.operationType = 2;
    action.recordId = id;
    action.previousStatus = old.status;
    action.oldCourse = old;
    push(action);
    printf("Course updated successfully.\n");
}

void deleteCourse()
{
    int id;
    struct CourseNode *node;
    printf("\n--- Delete / Deactivate Course ---\n");
    printf("Enter Course ID: ");
    id = readInt();
    node = searchCourseNode(id);
    if (node == NULL)
    {
        printf("Course not found.\n");
        return;
    }
    if (node->data.status == 0)
    {
        printf("This course is already inactive.\n");
        return;
    }
    if (countActiveRegistrationsOfCourse(id) > 0)
    {
        printf("Deletion prevented: this course has active registrations.\n");
        return;
    }
    node->data.status = 0;
    saveCourses();
    printf("Course deactivated successfully.\n");
}

void sortCourses()
{
    int choice;
    int count = 0;
    int i;
    int j;
    int needSwap;
    struct CourseNode *temp = courseHead;
    struct Course *list;
    struct Course swap;
    while (temp != NULL)
    {
        count++;
        temp = temp->next;
    }
    if (count == 0)
    {
        printf("No courses available to sort.\n");
        return;
    }
    printf("\n1.Sort by Name\n");
    printf("2.Sort by Fees\n");
    printf("Enter your choice: ");
    choice = readInt();
    if (choice != 1 && choice != 2)
    {
        printf("Invalid choice.\n");
        return;
    }
    list = (struct Course *)malloc(count * sizeof(struct Course));
    if (list == NULL)
    {
        printf("Memory allocation failed!\n");
        return;
    }
    temp = courseHead;
    i = 0;
    while (temp != NULL)
    {
        list[i] = temp->data;
        i++;
        temp = temp->next;
    }
    for (i = 0; i < count - 1; i++)
    {
        for (j = 0; j < count - i - 1; j++)
        {
            needSwap = 0;
            if (choice == 1)
            {
                if (compareNames(list[j].courseName, list[j + 1].courseName) > 0)
                    needSwap = 1;
            }
            else
            {
                if (list[j].fees > list[j + 1].fees)
                    needSwap = 1;
            }
            if (needSwap == 1)
            {
                swap = list[j];
                list[j] = list[j + 1];
                list[j + 1] = swap;
            }
        }
    }
    if (choice == 1)
        printf("\n--- Courses Sorted by Name ---\n");
    else
        printf("\n--- Courses Sorted by Fees ---\n");
    printCourseHeader();
    for (i = 0; i < count; i++)
        printCourseRow(list[i]);
    free(list);
}

void displayAvailableCourses()
{
    struct CourseNode *temp = courseHead;
    int found = 0;
    printf("\n--- Available Courses ---\n");
    while (temp != NULL)
    {
        if (temp->data.status == 1 && temp->data.enrolledCount < temp->data.capacity)
        {
            if (found == 0)
                printCourseHeader();
            printCourseRow(temp->data);
            found = 1;
        }
        temp = temp->next;
    }
    if (found == 0)
        printf("No courses with free seats are available.\n");
}

void coursemanagement()
{
    int choice;
    do
    {
        printf("\n===============================\n");
        printf("COURSE MANAGEMENT \n");
        printf("===============================\n");
        printf("1.Add New Course\n");
        printf("2.Display All Courses\n");
        printf("3.Search Course\n");
        printf("4.Update Course\n");
        printf("5.Delete / Deactivate Course\n");
        printf("6.Sort Courses\n");
        printf("7.Display Available Courses\n");
        printf("8.Back to Main Menu\n");
        printf("===============================\n");
        printf("Enter your choice: ");
        choice = readInt();
        switch (choice)
        {
            case 1:
                addCourse();
                pauseScreen();
                break;
            case 2:
                displayCourses();
                pauseScreen();
                break;
            case 3:
                searchCourse();
                pauseScreen();
                break;
            case 4:
                updateCourse();
                pauseScreen();
                break;
            case 5:
                deleteCourse();
                pauseScreen();
                break;
            case 6:
                sortCourses();
                pauseScreen();
                break;
            case 7:
                displayAvailableCourses();
                pauseScreen();
                break;
            case 8:
                break;
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    } while (choice != 8);
}
