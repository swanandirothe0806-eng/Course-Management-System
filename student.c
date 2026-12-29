#include "portal.h"

void printStudentHeader()
{
    printf("%-6s %-22s %-8s %-13s %-24s %s\n", "ID", "Student Name", "Gender", "Phone", "Email", "Status");
    printf("-----------------------------------------------------------------------------------\n");
}

void printStudentRow(struct Student s)
{
    printf("%-6d %-22.22s %-8.8s %-13.13s %-24.24s %s\n", s.studentId, s.studentName, s.gender, s.phone,
           s.email, statusText(s.status));
}

void printStudentDetails(struct Student s)
{
    printf("\nStudent ID     : %d\n", s.studentId);
    printf("Name           : %s\n", s.studentName);
    printf("Gender         : %s\n", s.gender);
    printf("Email          : %s\n", s.email);
    printf("Phone          : %s\n", s.phone);
    printf("Address        : %s\n", s.address);
    printf("Admission Date : %s\n", s.admissionDate);
    printf("Status         : %s\n", statusText(s.status));
}

void addStudent()
{
    struct Student s;
    printf("\n--- Add New Student ---\n");
    s.studentId = nextStudentId;
    readRequired("Enter Student Name: ", s.studentName, 100);
    readRequired("Enter Gender: ", s.gender, 10);
    printf("Enter Email: ");
    readString(s.email, 100);
    printf("Enter Phone: ");
    readString(s.phone, 15);
    printf("Enter Address: ");
    readString(s.address, 200);
    getCurrentDate(s.admissionDate);
    s.status = 1;
    if (insertStudentNode(s) == 0)
        return;
    nextStudentId++;
    saveStudents();
    saveCounters();
    printf("Student saved successfully. Student ID: %d\n", s.studentId);
}

void displayStudents()
{
    struct StudentNode *temp = studentHead;
    printf("\n--- All Students ---\n");
    if (temp == NULL)
    {
        printf("No students found.\n");
        return;
    }
    printStudentHeader();
    while (temp != NULL)
    {
        printStudentRow(temp->data);
        temp = temp->next;
    }
}

void searchStudent()
{
    int choice;
    int id;
    int found = 0;
    char key[100];
    struct StudentNode *node;
    printf("\n1.Search by Student ID\n");
    printf("2.Search by Student Name\n");
    printf("Enter your choice: ");
    choice = readInt();
    if (choice == 1)
    {
        printf("Enter Student ID: ");
        id = readInt();
        node = searchStudentNode(id);
        if (node == NULL)
            printf("Student not found.\n");
        else
            printStudentDetails(node->data);
    }
    else if (choice == 2)
    {
        printf("Enter Student Name (or part of it): ");
        readString(key, 100);
        node = studentHead;
        while (node != NULL)
        {
            if (containsText(node->data.studentName, key))
            {
                if (found == 0)
                    printStudentHeader();
                printStudentRow(node->data);
                found = 1;
            }
            node = node->next;
        }
        if (found == 0)
            printf("Student not found.\n");
    }
    else
        printf("Invalid choice.\n");
}

void updateStudent()
{
    int id;
    struct StudentNode *node;
    printf("\n--- Update Student ---\n");
    printf("Enter Student ID: ");
    id = readInt();
    node = searchStudentNode(id);
    if (node == NULL)
    {
        printf("Student not found.\n");
        return;
    }
    printStudentDetails(node->data);
    printf("\nEnter the new details:\n");
    readRequired("Enter Student Name: ", node->data.studentName, 100);
    readRequired("Enter Gender: ", node->data.gender, 10);
    printf("Enter Email: ");
    readString(node->data.email, 100);
    printf("Enter Phone: ");
    readString(node->data.phone, 15);
    printf("Enter Address: ");
    readString(node->data.address, 200);
    saveStudents();
    printf("Student updated successfully.\n");
}

void deleteStudent()
{
    int id;
    struct StudentNode *node;
    printf("\n--- Delete / Deactivate Student ---\n");
    printf("Enter Student ID: ");
    id = readInt();
    node = searchStudentNode(id);
    if (node == NULL)
    {
        printf("Student not found.\n");
        return;
    }
    if (node->data.status == 0)
    {
        printf("This student is already inactive.\n");
        return;
    }
    if (countActiveRegistrationsOfStudent(id) > 0)
    {
        printf("Deletion prevented: this student has active registrations.\n");
        return;
    }
    node->data.status = 0;
    saveStudents();
    printf("Student deactivated successfully.\n");
}

void sortStudents()
{
    int count = 0;
    int i;
    int j;
    struct StudentNode *temp = studentHead;
    struct Student *list;
    struct Student swap;
    while (temp != NULL)
    {
        count++;
        temp = temp->next;
    }
    if (count == 0)
    {
        printf("No students available to sort.\n");
        return;
    }
    list = (struct Student *)malloc(count * sizeof(struct Student));
    if (list == NULL)
    {
        printf("Memory allocation failed!\n");
        return;
    }
    temp = studentHead;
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
            if (compareNames(list[j].studentName, list[j + 1].studentName) > 0)
            {
                swap = list[j];
                list[j] = list[j + 1];
                list[j + 1] = swap;
            }
        }
    }
    printf("\n--- Students in Alphabetical Order ---\n");
    printStudentHeader();
    for (i = 0; i < count; i++)
        printStudentRow(list[i]);
    free(list);
}

void studentmanagement()
{
    int choice;
    do
    {
        printf("\n===============================\n");
        printf("STUDENT MANAGEMENT \n");
        printf("===============================\n");
        printf("1.Add New Student\n");
        printf("2.Display All Students\n");
        printf("3.Search Student\n");
        printf("4.Update Student\n");
        printf("5.Delete / Deactivate Student\n");
        printf("6.Sort Students\n");
        printf("7.View Student Registrations\n");
        printf("8.Back to Main Menu\n");
        printf("===============================\n");
        printf("Enter your choice: ");
        choice = readInt();
        switch (choice)
        {
            case 1:
                addStudent();
                pauseScreen();
                break;
            case 2:
                displayStudents();
                pauseScreen();
                break;
            case 3:
                searchStudent();
                pauseScreen();
                break;
            case 4:
                updateStudent();
                pauseScreen();
                break;
            case 5:
                deleteStudent();
                pauseScreen();
                break;
            case 6:
                sortStudents();
                pauseScreen();
                break;
            case 7:
                viewCourseStudents();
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
