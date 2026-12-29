/*
 * COURSE MANAGEMENT PORTAL - SINGLE FILE VERSION
 * This file combines the original modular project files into one C source file.
 * Compile this file directly in VS Code using a C compiler such as GCC.
 */

#ifndef PORTAL_H
#define PORTAL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* Windows uses conio.h. On Linux/macOS, getchar() is used as getch(). */
#ifdef _WIN32
#include <conio.h>
#else
#define getch getchar
#endif

struct Course
{
 int courseId;
 char courseName[100];
 char description[200];
 int duration;
 float fees;
 int capacity;
 int enrolledCount;
 int status;
};
struct Student
{
 int studentId;
 char studentName[100];
 char gender[10];
 char email[100];
 char phone[15];
 char address[200];
 char admissionDate[11];
 int status;
};
struct Registration
{
 int registrationId;
 int studentId;
 int courseId;
 char registrationDate[11];
 float amountPaid;
 int status;
};
struct CourseNode
{
 struct Course data;
 struct CourseNode *next;
};
struct StudentNode
{
 struct Student data;
 struct StudentNode *next;
};
struct RegistrationNode
{
 struct Registration data;
 struct RegistrationNode *next;
};
#define MAX_STACK 100
struct UndoAction
{
 int operationType;
 int recordId;
 int previousStatus;
 struct Course oldCourse;
 struct Student oldStudent;
 struct Registration oldRegistration;
};
struct Stack
{
 struct UndoAction items[MAX_STACK];
 int top;
};
#define MAX_WAITLIST 100
struct WaitingEntry
{
 int studentId;
 int courseId;
 char requestDate[11];
};
struct CircularQueue
{
 struct WaitingEntry items[MAX_WAITLIST];
 int front;
 int rear;
 int count;
};

/* Extra structures needed for activity history and ID counters */
struct Activity
{
 int studentId;
 int courseId;
 char operation[30];
 char activityDate[11];
 char activityTime[9];
};
struct Counters
{
 int nextStudentId;
 int nextRegistrationId;
};

/* Shared global data: defined once in undo_save.c */
extern struct CourseNode *courseHead;
extern struct StudentNode *studentHead;
extern struct RegistrationNode *registrationHead;
extern struct Stack undoStack;
extern struct CircularQueue allQueues[100];
extern int queueCourseId[100];
extern int queueTotal;
extern int nextStudentId;
extern int nextRegistrationId;

/* ===================== FUNCTION PROTOTYPES ===================== */
int readInt();
float readFloat();
void readString(char text[], int size);
void readRequired(char prompt[], char text[], int size);
int readPositiveInt(char prompt[]);
float readNonNegativeFloat(char prompt[]);
void getCurrentDate(char date[]);
void getCurrentTime(char timeText[]);
void pauseScreen();
void makeLower(char source[], char dest[]);
int compareNames(char a[], char b[]);
int containsText(char name[], char key[]);
char *statusText(int status);
char *registrationStatusText(int status);

int insertCourseNode(struct Course c);
struct CourseNode *searchCourseNode(int id);
int deleteCourseNode(int id);
void displayCourseList();
int insertStudentNode(struct Student s);
struct StudentNode *searchStudentNode(int id);
int insertRegistrationNode(struct Registration r);
struct RegistrationNode *searchRegistrationNode(int id);
int deleteRegistrationNode(int id);
void freeAllLists();
char *studentNameOf(int id);
char *courseNameOf(int id);
int countActiveRegistrationsOfCourse(int courseId);
int countActiveRegistrationsOfStudent(int studentId);
int isAlreadyRegistered(int studentId, int courseId);
int courseHasAnyRegistration(int courseId);

int countRecordsInFile(char fileName[], int recordSize);
void loadCourses();
int saveCourses();
void loadStudents();
int saveStudents();
void loadRegistrations();
int saveRegistrations();
void loadWaitingList();
int saveWaitingList();
void loadCounters();
int saveCounters();
void loadHistory();
void recordActivity(int studentId, int courseId, char operation[]);

void initStack();
int push(struct UndoAction action);
int pop(struct UndoAction *action);
int peek(struct UndoAction *action);
void displayStack();
char *operationName(int type);

void initQueue(struct CircularQueue *q);
int enqueue(struct CircularQueue *q, struct WaitingEntry entry);
int dequeue(struct CircularQueue *q, struct WaitingEntry *entry);
int peekQueue(struct CircularQueue *q, struct WaitingEntry *entry);
void displayQueue(struct CircularQueue *q);
int searchQueue(struct CircularQueue *q, int studentId);
void removeFromQueue(struct CircularQueue *q, int studentId);
struct CircularQueue *findQueue(int courseId);
struct CircularQueue *getQueue(int courseId);
int addToWaitingList(int studentId, int courseId);
void offerSeatToWaitingList(int courseId);

void printCourseHeader();
void printCourseRow(struct Course c);
void printCourseDetails(struct Course c);
void addCourse();
void displayCourses();
void searchCourse();
void updateCourse();
void deleteCourse();
void sortCourses();
void displayAvailableCourses();

void printStudentHeader();
void printStudentRow(struct Student s);
void printStudentDetails(struct Student s);
void addStudent();
void displayStudents();
void searchStudent();
void updateStudent();
void deleteStudent();
void sortStudents();

void printRegistrationHeader();
void printRegistrationRow(struct Registration r);
int createRegistration(int studentId, int courseId, char operation[]);
void registerStudent();
void displayRegistrations();
void searchRegistration();
void viewStudentCourses();
void viewCourseStudents();
void cancelRegistration();
void completeRegistration();
void checkCourseAvailability();

void enqueueStudentMenu();
void dequeueStudentMenu();
void peekQueueMenu();
void displayQueueMenu();
void searchQueueMenu();
void displayPendingRegistrations();

void showDashboard();
void showCourseWiseAllocation();
void generateCourseReport();
void generateStudentReport();
void generateEnrollmentReport();
void generateStudentCourseReport();
void generateFeeReport();
void generateCancellationReport();
void generateCapacityReport();

void coursemanagement();
void studentmanagement();
void courseregistration();
void waitinglistmanagement();
void reportsandanalytics();
void undolastoperation();
void viewactivityhistory();
void saveallrecords();

#endif


/* ==================== COURSE MANAGEMENT ==================== */


/* ==================== COURSE MANAGEMENT ==================== */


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


/* ==================== STUDENT MANAGEMENT ==================== */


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


/* ==================== COURSE REGISTRATION AND WAITING LIST ==================== */


void initQueue(struct CircularQueue *q)
{
    q->front = 0;
    q->rear = -1;
    q->count = 0;
}

int enqueue(struct CircularQueue *q, struct WaitingEntry entry)
{
    if (q->count == MAX_WAITLIST)
        return 0;
    q->rear = (q->rear + 1) % MAX_WAITLIST;
    q->items[q->rear] = entry;
    q->count++;
    return 1;
}

int dequeue(struct CircularQueue *q, struct WaitingEntry *entry)
{
    if (q->count == 0)
        return 0;
    *entry = q->items[q->front];
    q->front = (q->front + 1) % MAX_WAITLIST;
    q->count--;
    return 1;
}

int peekQueue(struct CircularQueue *q, struct WaitingEntry *entry)
{
    if (q->count == 0)
        return 0;
    *entry = q->items[q->front];
    return 1;
}

void displayQueue(struct CircularQueue *q)
{
    int i;
    int idx;
    if (q == NULL || q->count == 0)
    {
        printf("The waiting list is empty.\n");
        return;
    }
    printf("%-9s %-11s %-25s %s\n", "Position", "Student ID", "Student Name", "Request Date");
    for (i = 0; i < q->count; i++)
    {
        idx = (q->front + i) % MAX_WAITLIST;
        printf("%-9d %-11d %-25.25s %s\n", i + 1, q->items[idx].studentId,
               studentNameOf(q->items[idx].studentId), q->items[idx].requestDate);
    }
}

int searchQueue(struct CircularQueue *q, int studentId)
{
    int i;
    int idx;
    if (q == NULL)
        return -1;
    for (i = 0; i < q->count; i++)
    {
        idx = (q->front + i) % MAX_WAITLIST;
        if (q->items[idx].studentId == studentId)
            return i;
    }
    return -1;
}

void removeFromQueue(struct CircularQueue *q, int studentId)
{
    struct WaitingEntry temp[MAX_WAITLIST];
    int total = q->count;
    int i;
    for (i = 0; i < total; i++)
        dequeue(q, &temp[i]);
    for (i = 0; i < total; i++)
    {
        if (temp[i].studentId != studentId)
            enqueue(q, temp[i]);
    }
}

struct CircularQueue *findQueue(int courseId)
{
    int i;
    for (i = 0; i < queueTotal; i++)
    {
        if (queueCourseId[i] == courseId)
            return &allQueues[i];
    }
    return NULL;
}

struct CircularQueue *getQueue(int courseId)
{
    struct CircularQueue *q;
    q = findQueue(courseId);
    if (q != NULL)
        return q;
    if (queueTotal >= 100)
        return NULL;
    initQueue(&allQueues[queueTotal]);
    queueCourseId[queueTotal] = courseId;
    queueTotal++;
    return &allQueues[queueTotal - 1];
}

int addToWaitingList(int studentId, int courseId)
{
    struct CircularQueue *q;
    struct WaitingEntry entry;
    q = getQueue(courseId);
    if (q == NULL)
    {
        printf("Waiting list limit reached. Cannot add to waiting list.\n");
        return 0;
    }
    if (searchQueue(q, studentId) != -1)
    {
        printf("This student is already on the waiting list for this course.\n");
        return 0;
    }
    entry.studentId = studentId;
    entry.courseId = courseId;
    getCurrentDate(entry.requestDate);
    if (enqueue(q, entry) == 0)
    {
        printf("The waiting list for this course is full (maximum %d students).\n", MAX_WAITLIST);
        return 0;
    }
    saveWaitingList();
    recordActivity(studentId, courseId, "Added to Waiting List");
    printf("Course Full - Added to Waiting List (position %d).\n", q->count);
    return 1;
}

void offerSeatToWaitingList(int courseId)
{
    struct CircularQueue *q;
    struct CourseNode *cn;
    struct StudentNode *sn;
    struct WaitingEntry entry;
    int position = 0;
    int answer;
    int newId;
    q = findQueue(courseId);
    cn = searchCourseNode(courseId);
    if (q == NULL || cn == NULL || q->count == 0)
    {
        printf("No students are waiting for this course.\n");
        return;
    }
    while (position < q->count && cn->data.enrolledCount < cn->data.capacity)
    {
        entry = q->items[(q->front + position) % MAX_WAITLIST];
        sn = searchStudentNode(entry.studentId);
        if (sn == NULL || sn->data.status == 0 || isAlreadyRegistered(entry.studentId, courseId))
        {
            /* not eligible, skip but keep in the queue */
            position++;
            continue;
        }
        printf("\nA seat is available in %s.\n", cn->data.courseName);
        printf("Offering the seat to Student %d (%s).\n", entry.studentId, sn->data.studentName);
        printf("Does the student accept the seat? (1 = Yes, 0 = No): ");
        answer = readInt();
        if (answer == 1)
        {
            newId = createRegistration(entry.studentId, courseId, "Registered (Waiting List)");
            if (newId != 0)
            {
                removeFromQueue(q, entry.studentId);
                printf("Student %d is now enrolled. Registration ID: %d\n", entry.studentId, newId);
            }
            else
                position++;
        }
        else
        {
            recordActivity(entry.studentId, courseId, "Declined Seat Offer");
            printf("Offer not accepted. Student %d stays in pending status on the waiting list.\n", entry.studentId);
            position++;
        }
    }
    if (cn->data.enrolledCount < cn->data.capacity)
        printf("The seat is still available.\n");
    saveWaitingList();
}

void printRegistrationHeader()
{
    printf("%-7s %-10s %-18s %-9s %-20s %-11s %-9s %s\n", "Reg ID", "Student ID", "Student Name", "Course ID",
           "Course Name", "Date", "Amount", "Status");
    printf("--------------------------------------------------------------------------------------------------\n");
}

void printRegistrationRow(struct Registration r)
{
    printf("%-7d %-10d %-18.18s %-9d %-20.20s %-11s %-9.2f %s\n", r.registrationId, r.studentId,
           studentNameOf(r.studentId), r.courseId, courseNameOf(r.courseId), r.registrationDate,
           r.amountPaid, registrationStatusText(r.status));
}

int createRegistration(int studentId, int courseId, char operation[])
{
    struct Registration r;
    struct CourseNode *cn;
    cn = searchCourseNode(courseId);
    if (cn == NULL)
        return 0;
    r.registrationId = nextRegistrationId;
    r.studentId = studentId;
    r.courseId = courseId;
    getCurrentDate(r.registrationDate);
    r.amountPaid = cn->data.fees;
    r.status = 1;
    if (insertRegistrationNode(r) == 0)
        return 0;
    nextRegistrationId++;
    cn->data.enrolledCount++;
    saveRegistrations();
    saveCourses();
    saveCounters();
    recordActivity(studentId, courseId, operation);
    return r.registrationId;
}

void registerStudent()
{
    int studentId;
    int courseId;
    int newId;
    struct StudentNode *sn;
    struct CourseNode *cn;
    struct RegistrationNode *rn;
    struct UndoAction action;
    printf("\n--- Register Student for Course ---\n");
    printf("Enter Student ID: ");
    studentId = readInt();
    sn = searchStudentNode(studentId);
    if (sn == NULL || sn->data.status == 0)
    {
        printf("Invalid Student\n");
        return;
    }
    printf("Enter Course ID: ");
    courseId = readInt();
    cn = searchCourseNode(courseId);
    if (cn == NULL)
    {
        printf("Invalid Course\n");
        return;
    }
    if (cn->data.status == 0)
    {
        printf("Invalid Course: this course is inactive.\n");
        return;
    }
    if (isAlreadyRegistered(studentId, courseId))
    {
        printf("Already Registered\n");
        return;
    }
    if (cn->data.enrolledCount < cn->data.capacity)
    {
        newId = createRegistration(studentId, courseId, "Registered");
        if (newId == 0)
        {
            printf("Registration failed.\n");
            return;
        }
        rn = searchRegistrationNode(newId);
        memset(&action, 0, sizeof(struct UndoAction));
        action.operationType = 3;
        action.recordId = newId;
        action.previousStatus = 0;
        if (rn != NULL)
            action.oldRegistration = rn->data;
        push(action);
        printf("Registration Successful. Registration ID: %d, Amount Paid: %.2f\n", newId, cn->data.fees);
    }
    else
        addToWaitingList(studentId, courseId);
}

void displayRegistrations()
{
    struct RegistrationNode *temp = registrationHead;
    printf("\n--- All Registrations ---\n");
    if (temp == NULL)
    {
        printf("No registrations found.\n");
        return;
    }
    printRegistrationHeader();
    while (temp != NULL)
    {
        printRegistrationRow(temp->data);
        temp = temp->next;
    }
}

void searchRegistration()
{
    int id;
    struct RegistrationNode *node;
    printf("\n--- Search Registration ---\n");
    printf("Enter Registration ID: ");
    id = readInt();
    node = searchRegistrationNode(id);
    if (node == NULL)
    {
        printf("Registration not found.\n");
        return;
    }
    printRegistrationHeader();
    printRegistrationRow(node->data);
}

void viewStudentCourses()
{
    int id;
    int found = 0;
    struct StudentNode *sn;
    struct RegistrationNode *temp;
    printf("\n--- Courses Registered by a Student ---\n");
    printf("Enter Student ID: ");
    id = readInt();
    sn = searchStudentNode(id);
    if (sn == NULL)
    {
        printf("Student not found.\n");
        return;
    }
    printf("Student: %s (ID %d)\n\n", sn->data.studentName, id);
    temp = registrationHead;
    while (temp != NULL)
    {
        if (temp->data.studentId == id)
        {
            if (found == 0)
                printRegistrationHeader();
            printRegistrationRow(temp->data);
            found = 1;
        }
        temp = temp->next;
    }
    if (found == 0)
        printf("This student has no registrations.\n");
}

void viewCourseStudents()
{
    int id;
    int found = 0;
    struct CourseNode *cn;
    struct RegistrationNode *temp;
    printf("\n--- Students Registered for a Course ---\n");
    printf("Enter Course ID: ");
    id = readInt();
    cn = searchCourseNode(id);
    if (cn == NULL)
    {
        printf("Course not found.\n");
        return;
    }
    printf("Course: %s (ID %d)\n\n", cn->data.courseName, id);
    temp = registrationHead;
    while (temp != NULL)
    {
        if (temp->data.courseId == id && temp->data.status == 1)
        {
            if (found == 0)
                printRegistrationHeader();
            printRegistrationRow(temp->data);
            found = 1;
        }
        temp = temp->next;
    }
    if (found == 0)
        printf("No students are registered for this course.\n");
}

void cancelRegistration()
{
    int id;
    int courseId;
    struct RegistrationNode *rn;
    struct CourseNode *cn;
    struct UndoAction action;
    printf("\n--- Cancel Registration ---\n");
    printf("Enter Registration ID: ");
    id = readInt();
    rn = searchRegistrationNode(id);
    if (rn == NULL)
    {
        printf("Invalid Registration\n");
        return;
    }
    if (rn->data.status != 1)
    {
        printf("Registration is not active\n");
        return;
    }
    /* save the previous state for undo */
    memset(&action, 0, sizeof(struct UndoAction));
    action.operationType = 4;
    action.recordId = id;
    action.previousStatus = rn->data.status;
    action.oldRegistration = rn->data;
    cn = searchCourseNode(rn->data.courseId);
    if (cn != NULL)
        action.oldCourse = cn->data;
    push(action);

    courseId = rn->data.courseId;
    rn->data.status = 0;
    if (cn != NULL && cn->data.enrolledCount > 0)
        cn->data.enrolledCount--;
    saveRegistrations();
    saveCourses();
    recordActivity(rn->data.studentId, courseId, "Cancelled");
    printf("Registration cancelled. The seat is now available.\n");
    offerSeatToWaitingList(courseId);
}

void completeRegistration()
{
    int id;
    int courseId;
    struct RegistrationNode *rn;
    struct CourseNode *cn;
    printf("\n--- Complete Registration ---\n");
    printf("Enter Registration ID: ");
    id = readInt();
    rn = searchRegistrationNode(id);
    if (rn == NULL)
    {
        printf("Invalid Registration\n");
        return;
    }
    if (rn->data.status != 1)
    {
        printf("Registration is not active\n");
        return;
    }
    courseId = rn->data.courseId;
    rn->data.status = 2;
    cn = searchCourseNode(courseId);
    if (cn != NULL && cn->data.enrolledCount > 0)
        cn->data.enrolledCount--;
    saveRegistrations();
    saveCourses();
    recordActivity(rn->data.studentId, courseId, "Completed");
    printf("Registration marked as completed. The seat is now free.\n");
    offerSeatToWaitingList(courseId);
}

void checkCourseAvailability()
{
    int id;
    struct CourseNode *cn;
    struct CircularQueue *q;
    int waiting = 0;
    printf("\n--- Check Course Availability ---\n");
    printf("Enter Course ID: ");
    id = readInt();
    cn = searchCourseNode(id);
    if (cn == NULL)
    {
        printf("Course not found.\n");
        return;
    }
    q = findQueue(id);
    if (q != NULL)
        waiting = q->count;
    printf("\nCourse Name    : %s\n", cn->data.courseName);
    printf("Status         : %s\n", statusText(cn->data.status));
    printf("Capacity       : %d\n", cn->data.capacity);
    printf("Occupied Seats : %d\n", cn->data.enrolledCount);
    printf("Available Seats: %d\n", cn->data.capacity - cn->data.enrolledCount);
    printf("Waiting List   : %d student(s)\n", waiting);
}

void enqueueStudentMenu()
{
    int studentId;
    int courseId;
    struct StudentNode *sn;
    struct CourseNode *cn;
    printf("\n--- Add Student to Waiting List (Enqueue) ---\n");
    printf("Enter Student ID: ");
    studentId = readInt();
    sn = searchStudentNode(studentId);
    if (sn == NULL || sn->data.status == 0)
    {
        printf("Invalid Student\n");
        return;
    }
    printf("Enter Course ID: ");
    courseId = readInt();
    cn = searchCourseNode(courseId);
    if (cn == NULL || cn->data.status == 0)
    {
        printf("Invalid Course\n");
        return;
    }
    if (isAlreadyRegistered(studentId, courseId))
    {
        printf("Already Registered\n");
        return;
    }
    if (cn->data.enrolledCount < cn->data.capacity)
    {
        printf("This course still has free seats. Please use Register Student instead.\n");
        return;
    }
    addToWaitingList(studentId, courseId);
}

void dequeueStudentMenu()
{
    int courseId;
    struct CircularQueue *q;
    struct WaitingEntry entry;
    printf("\n--- Remove First Student (Dequeue) ---\n");
    printf("Enter Course ID: ");
    courseId = readInt();
    if (searchCourseNode(courseId) == NULL)
    {
        printf("Course not found.\n");
        return;
    }
    q = findQueue(courseId);
    if (q == NULL || dequeue(q, &entry) == 0)
    {
        printf("The waiting list is empty.\n");
        return;
    }
    saveWaitingList();
    recordActivity(entry.studentId, courseId, "Removed from Waiting List");
    printf("Student %d (%s) was removed from the waiting list.\n", entry.studentId, studentNameOf(entry.studentId));
}

void peekQueueMenu()
{
    int courseId;
    struct CircularQueue *q;
    struct WaitingEntry entry;
    printf("\n--- View Next Student (Peek) ---\n");
    printf("Enter Course ID: ");
    courseId = readInt();
    if (searchCourseNode(courseId) == NULL)
    {
        printf("Course not found.\n");
        return;
    }
    q = findQueue(courseId);
    if (q == NULL || peekQueue(q, &entry) == 0)
    {
        printf("The waiting list is empty.\n");
        return;
    }
    printf("Next student: ID %d, Name %s, Requested on %s\n", entry.studentId, studentNameOf(entry.studentId),
           entry.requestDate);
}

void displayQueueMenu()
{
    int courseId;
    printf("\n--- Display Waiting List ---\n");
    printf("Enter Course ID: ");
    courseId = readInt();
    if (searchCourseNode(courseId) == NULL)
    {
        printf("Course not found.\n");
        return;
    }
    printf("Course: %s\n\n", courseNameOf(courseId));
    displayQueue(findQueue(courseId));
}

void searchQueueMenu()
{
    int courseId;
    int studentId;
    int position;
    printf("\n--- Search Student in Waiting List ---\n");
    printf("Enter Course ID: ");
    courseId = readInt();
    if (searchCourseNode(courseId) == NULL)
    {
        printf("Course not found.\n");
        return;
    }
    printf("Enter Student ID: ");
    studentId = readInt();
    position = searchQueue(findQueue(courseId), studentId);
    if (position == -1)
        printf("Student %d is not on the waiting list of this course.\n", studentId);
    else
        printf("Student %d (%s) is at position %d in the waiting list.\n", studentId, studentNameOf(studentId), position + 1);
}

void displayPendingRegistrations()
{
    int i;
    int found = 0;
    printf("\n--- Pending Registrations (Waiting Lists) ---\n");
    for (i = 0; i < queueTotal; i++)
    {
        if (allQueues[i].count > 0)
        {
            printf("\nCourse ID: %d   Course Name: %s\n", queueCourseId[i], courseNameOf(queueCourseId[i]));
            displayQueue(&allQueues[i]);
            found = 1;
        }
    }
    if (found == 0)
        printf("No pending registrations. All waiting lists are empty.\n");
}

void courseregistration()
{
    int choice;
    do
    {
        printf("\n===============================\n");
        printf("COURSE REGISTRATION \n");
        printf("===============================\n");
        printf("1.Register Student\n");
        printf("2.Display All Registrations\n");
        printf("3.Search Registration\n");
        printf("4.View Student Courses\n");
        printf("5.View Course Students\n");
        printf("6.Cancel Registration\n");
        printf("7.Complete Registration\n");
        printf("8.Back to Main Menu\n");
        printf("===============================\n");
        printf("Enter your choice: ");
        choice = readInt();
        switch (choice)
        {
            case 1:
                registerStudent();
                pauseScreen();
                break;
            case 2:
                displayRegistrations();
                pauseScreen();
                break;
            case 3:
                searchRegistration();
                pauseScreen();
                break;
            case 4:
                viewStudentCourses();
                pauseScreen();
                break;
            case 5:
                viewCourseStudents();
                pauseScreen();
                break;
            case 6:
                cancelRegistration();
                pauseScreen();
                break;
            case 7:
                completeRegistration();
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

void waitinglistmanagement()
{
    int choice;
    do
    {
        printf("\n===============================\n");
        printf("WAITING LIST MANAGEMENT \n");
        printf("===============================\n");
        printf("1.Add Student to Waiting List\n");
        printf("2.Remove First Student\n");
        printf("3.View Next Student\n");
        printf("4.Display Waiting List\n");
        printf("5.Search Student in Waiting List\n");
        printf("6.Display Pending Registrations\n");
        printf("7.Check Course Availability\n");
        printf("8.Back to Main Menu\n");
        printf("===============================\n");
        printf("Enter your choice: ");
        choice = readInt();
        switch (choice)
        {
            case 1:
                enqueueStudentMenu();
                pauseScreen();
                break;
            case 2:
                dequeueStudentMenu();
                pauseScreen();
                break;
            case 3:
                peekQueueMenu();
                pauseScreen();
                break;
            case 4:
                displayQueueMenu();
                pauseScreen();
                break;
            case 5:
                searchQueueMenu();
                pauseScreen();
                break;
            case 6:
                displayPendingRegistrations();
                pauseScreen();
                break;
            case 7:
                checkCourseAvailability();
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


/* ==================== REPORTS AND HISTORY ==================== */


void showDashboard()
{
    int stats[4] = {0, 0, 0, 0};
    int i;
    struct CourseNode *c = courseHead;
    struct StudentNode *s = studentHead;
    struct RegistrationNode *r = registrationHead;
    while (c != NULL)
    {
        if (c->data.status == 1)
            stats[0]++;
        c = c->next;
    }
    while (s != NULL)
    {
        if (s->data.status == 1)
            stats[1]++;
        s = s->next;
    }
    while (r != NULL)
    {
        if (r->data.status == 1)
            stats[2]++;
        r = r->next;
    }
    for (i = 0; i < queueTotal; i++)
        stats[3] = stats[3] + allQueues[i].count;
    printf("\n========================================\n");
    printf("       COURSE MANAGEMENT DASHBOARD\n");
    printf("========================================\n");
    printf("\nTotal Courses       : %d\n", stats[0]);
    printf("\nTotal Students      : %d\n", stats[1]);
    printf("\nRegistrations       : %d\n", stats[2]);
    printf("\nWaiting List        : %d\n", stats[3]);
    printf("\n========================================\n");
}

void showCourseWiseAllocation()
{
    struct CourseNode *c = courseHead;
    struct RegistrationNode *r;
    int found;
    printf("\n========================================\n");
    printf("       COURSE-WISE ALLOCATION\n");
    printf("========================================\n");
    if (c == NULL)
        printf("\nNo courses available.\n");
    while (c != NULL)
    {
        printf("\nCourse ID   : %d\n", c->data.courseId);
        printf("Course Name : %s\n", c->data.courseName);
        printf("\nAllocated Students:\n\n");
        found = 0;
        r = registrationHead;
        while (r != NULL)
        {
            if (r->data.courseId == c->data.courseId && r->data.status == 1)
            {
                if (found == 0)
                    printf("Student ID     Student Name\n");
                printf("%-14d %s\n", r->data.studentId, studentNameOf(r->data.studentId));
                found = 1;
            }
            r = r->next;
        }
        if (found == 0)
            printf("No students allocated.\n");
        printf("\n----------------------------------------\n");
        c = c->next;
    }
    printf("========================================\n");
}

void generateCourseReport()
{
    struct CourseNode *c = courseHead;
    int found = 0;
    printf("\n========================================\n");
    printf("            COURSE REPORT\n");
    printf("========================================\n");
    while (c != NULL)
    {
        if (c->data.status == 1)
        {
            if (found == 0)
                printCourseHeader();
            printCourseRow(c->data);
            found = 1;
        }
        c = c->next;
    }
    if (found == 0)
        printf("No available courses.\n");
}

void generateStudentReport()
{
    struct StudentNode *s = studentHead;
    struct RegistrationNode *r;
    int found = 0;
    int registered;
    int activeCount;
    printf("\n========================================\n");
    printf("            STUDENT REPORT\n");
    printf("========================================\n");
    while (s != NULL)
    {
        registered = 0;
        activeCount = 0;
        r = registrationHead;
        while (r != NULL)
        {
            if (r->data.studentId == s->data.studentId && (r->data.status == 1 || r->data.status == 2))
            {
                registered = 1;
                if (r->data.status == 1)
                    activeCount++;
            }
            r = r->next;
        }
        if (registered == 1)
        {
            if (found == 0)
                printf("%-6s %-25s %-13s %s\n", "ID", "Student Name", "Phone", "Active Courses");
            printf("%-6d %-25.25s %-13.13s %d\n", s->data.studentId, s->data.studentName, s->data.phone, activeCount);
            found = 1;
        }
        s = s->next;
    }
    if (found == 0)
        printf("No registered students.\n");
}

void generateEnrollmentReport()
{
    struct CourseNode *c = courseHead;
    struct RegistrationNode *r;
    printf("\n========================================\n");
    printf("           ENROLLMENT REPORT\n");
    printf("========================================\n");
    if (c == NULL)
        printf("No courses available.\n");
    while (c != NULL)
    {
        printf("\nCourse: %s (ID %d)  Enrolled: %d/%d\n", c->data.courseName, c->data.courseId,
               c->data.enrolledCount, c->data.capacity);
        r = registrationHead;
        while (r != NULL)
        {
            if (r->data.courseId == c->data.courseId && r->data.status == 1)
                printf("   Student %d - %s\n", r->data.studentId, studentNameOf(r->data.studentId));
            r = r->next;
        }
        c = c->next;
    }
}

void generateStudentCourseReport()
{
    int id;
    int found = 0;
    struct StudentNode *sn;
    struct RegistrationNode *r;
    printf("\n========================================\n");
    printf("         STUDENT COURSE REPORT\n");
    printf("========================================\n");
    printf("Enter Student ID: ");
    id = readInt();
    sn = searchStudentNode(id);
    if (sn == NULL)
    {
        printf("Student not found.\n");
        return;
    }
    printf("Student: %s (ID %d)\n\n", sn->data.studentName, id);
    r = registrationHead;
    while (r != NULL)
    {
        if (r->data.studentId == id)
        {
            if (found == 0)
                printf("%-9s %-25s %-11s %s\n", "Course ID", "Course Name", "Date", "Status");
            printf("%-9d %-25.25s %-11s %s\n", r->data.courseId, courseNameOf(r->data.courseId),
                   r->data.registrationDate, registrationStatusText(r->data.status));
            found = 1;
        }
        r = r->next;
    }
    if (found == 0)
        printf("This student has not selected any course.\n");
}

void generateFeeReport()
{
    struct CourseNode *c = courseHead;
    struct RegistrationNode *r;
    float courseTotal;
    float grandTotal = 0;
    int paidCount;
    printf("\n========================================\n");
    printf("              FEE REPORT\n");
    printf("========================================\n");
    printf("(Cancelled registrations are not counted)\n\n");
    if (c == NULL)
    {
        printf("No courses available.\n");
        return;
    }
    printf("%-9s %-25s %-12s %s\n", "Course ID", "Course Name", "Paid Regs", "Fees Collected");
    while (c != NULL)
    {
        courseTotal = 0;
        paidCount = 0;
        r = registrationHead;
        while (r != NULL)
        {
            if (r->data.courseId == c->data.courseId && (r->data.status == 1 || r->data.status == 2))
            {
                courseTotal = courseTotal + r->data.amountPaid;
                paidCount++;
            }
            r = r->next;
        }
        printf("%-9d %-25.25s %-12d %.2f\n", c->data.courseId, c->data.courseName, paidCount, courseTotal);
        grandTotal = grandTotal + courseTotal;
        c = c->next;
    }
    printf("\nTotal Fees Collected: %.2f\n", grandTotal);
}

void generateCancellationReport()
{
    struct RegistrationNode *r = registrationHead;
    int found = 0;
    printf("\n========================================\n");
    printf("          CANCELLATION REPORT\n");
    printf("========================================\n");
    while (r != NULL)
    {
        if (r->data.status == 0)
        {
            if (found == 0)
                printRegistrationHeader();
            printRegistrationRow(r->data);
            found = 1;
        }
        r = r->next;
    }
    if (found == 0)
        printf("No cancelled registrations.\n");
}

void generateCapacityReport()
{
    struct CourseNode *c = courseHead;
    printf("\n========================================\n");
    printf("        COURSE CAPACITY REPORT\n");
    printf("========================================\n");
    if (c == NULL)
    {
        printf("No courses available.\n");
        return;
    }
    printf("%-9s %-25s %-9s %-10s %s\n", "Course ID", "Course Name", "Capacity", "Occupied", "Available");
    while (c != NULL)
    {
        printf("%-9d %-25.25s %-9d %-10d %d\n", c->data.courseId, c->data.courseName, c->data.capacity,
               c->data.enrolledCount, c->data.capacity - c->data.enrolledCount);
        c = c->next;
    }
}

void reportsandanalytics()
{
    int choice;
    /* the dashboard and the course-wise allocation are always shown first */
    showDashboard();
    showCourseWiseAllocation();
    pauseScreen();
    do
    {
        printf("\n===============================\n");
        printf("REPORTS AND ANALYTICS \n");
        printf("===============================\n");
        printf("1.Dashboard and Course-wise Allocation\n");
        printf("2.Course Report\n");
        printf("3.Student Report\n");
        printf("4.Enrollment Report\n");
        printf("5.Student Course Report\n");
        printf("6.Fee Report\n");
        printf("7.Pending Report\n");
        printf("8.Cancellation Report\n");
        printf("9.Course Capacity Report\n");
        printf("10.Back to Main Menu\n");
        printf("===============================\n");
        printf("Enter your choice: ");
        choice = readInt();
        switch (choice)
        {
            case 1:
                showDashboard();
                showCourseWiseAllocation();
                pauseScreen();
                break;
            case 2:
                generateCourseReport();
                pauseScreen();
                break;
            case 3:
                generateStudentReport();
                pauseScreen();
                break;
            case 4:
                generateEnrollmentReport();
                pauseScreen();
                break;
            case 5:
                generateStudentCourseReport();
                pauseScreen();
                break;
            case 6:
                generateFeeReport();
                pauseScreen();
                break;
            case 7:
                displayPendingRegistrations();
                pauseScreen();
                break;
            case 8:
                generateCancellationReport();
                pauseScreen();
                break;
            case 9:
                generateCapacityReport();
                pauseScreen();
                break;
            case 10:
                break;
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    } while (choice != 10);
}

void viewactivityhistory()
{
    FILE *fp;
    struct Activity a;
    struct StudentNode *sn;
    int id;
    int found = 0;
    char today[11];
    printf("\n========================================\n");
    printf("          STUDENT ACTIVITY HISTORY\n");
    printf("========================================\n");
    printf("\nEnter Student ID: ");
    id = readInt();
    sn = searchStudentNode(id);
    if (sn == NULL)
    {
        printf("Student ID not found.\n");
        return;
    }
    getCurrentDate(today);
    printf("\nStudent Name: %s\n", sn->data.studentName);
    printf("Student ID  : %d\n", id);
    printf("Date        : %s\n", today);
    printf("\n----------------------------------------\n\n");
    fp = fopen("history.dat", "rb");
    if (fp == NULL)
    {
        printf("No activities found for this student today.\n");
        return;
    }
    while (fread(&a, sizeof(struct Activity), 1, fp) == 1)
    {
        if (a.studentId == id && strcmp(a.activityDate, today) == 0)
        {
            if (found == 0)
                printf("%-10s %-27s %s\n", "Time", "Operation", "Course");
            printf("%-10s %-27s ", a.activityTime, a.operation);
            if (a.courseId == 0)
                printf("-\n");
            else
                printf("%s\n", courseNameOf(a.courseId));
            found = 1;
        }
    }
    fclose(fp);
    if (found == 0)
        printf("No activities found for this student today.\n");
    printf("\n----------------------------------------\n");
}


/* ==================== UNDO, FILE HANDLING AND SHARED FUNCTIONS ==================== */


/* Shared global variables - exactly one definition for the whole project. */
struct CourseNode *courseHead = NULL;
struct StudentNode *studentHead = NULL;
struct RegistrationNode *registrationHead = NULL;
struct Stack undoStack;

struct CircularQueue allQueues[100];
int queueCourseId[100];
int queueTotal = 0;

int nextStudentId = 1001;
int nextRegistrationId = 1;


int countRecordsInFile(char fileName[], int recordSize)
{
    FILE *fp;
    long size;
    fp = fopen(fileName, "rb");
    if (fp == NULL)
        return -1;
    fseek(fp, 0, SEEK_END);
    size = ftell(fp);
    rewind(fp);
    fclose(fp);
    if (size % recordSize != 0)
        printf("Warning: %s may be corrupted.\n", fileName);
    return (int)(size / recordSize);
}

void loadCourses()
{
    FILE *fp;
    struct Course c;
    int total;
    total = countRecordsInFile("courses.dat", sizeof(struct Course));
    if (total == -1)
    {
        printf("courses.dat not found. Starting with an empty course list.\n");
        return;
    }
    fp = fopen("courses.dat", "rb");
    if (fp == NULL)
    {
        printf("Error: could not open courses.dat\n");
        return;
    }
    while (fread(&c, sizeof(struct Course), 1, fp) == 1)
        insertCourseNode(c);
    fclose(fp);
}

int saveCourses()
{
    FILE *fp;
    struct CourseNode *temp = courseHead;
    int ok = 1;
    fp = fopen("courses.tmp", "wb");
    if (fp == NULL)
    {
        printf("Error: could not create temporary courses file.\n");
        return 0;
    }
    while (temp != NULL)
    {
        if (fwrite(&temp->data, sizeof(struct Course), 1, fp) != 1)
            ok = 0;
        temp = temp->next;
    }
    fclose(fp);
    if (ok == 0)
    {
        remove("courses.tmp");
        printf("Error while writing courses. Old file kept safe.\n");
        return 0;
    }
    remove("courses.dat");
    rename("courses.tmp", "courses.dat");
    return 1;
}

void loadStudents()
{
    FILE *fp;
    struct Student s;
    int total;
    total = countRecordsInFile("students.dat", sizeof(struct Student));
    if (total == -1)
    {
        printf("students.dat not found. Starting with an empty student list.\n");
        return;
    }
    fp = fopen("students.dat", "rb");
    if (fp == NULL)
    {
        printf("Error: could not open students.dat\n");
        return;
    }
    while (fread(&s, sizeof(struct Student), 1, fp) == 1)
        insertStudentNode(s);
    fclose(fp);
}

int saveStudents()
{
    FILE *fp;
    struct StudentNode *temp = studentHead;
    int ok = 1;
    fp = fopen("students.tmp", "wb");
    if (fp == NULL)
    {
        printf("Error: could not create temporary students file.\n");
        return 0;
    }
    while (temp != NULL)
    {
        if (fwrite(&temp->data, sizeof(struct Student), 1, fp) != 1)
            ok = 0;
        temp = temp->next;
    }
    fclose(fp);
    if (ok == 0)
    {
        remove("students.tmp");
        printf("Error while writing students. Old file kept safe.\n");
        return 0;
    }
    remove("students.dat");
    rename("students.tmp", "students.dat");
    return 1;
}

void loadRegistrations()
{
    FILE *fp;
    struct Registration r;
    int total;
    total = countRecordsInFile("registrations.dat", sizeof(struct Registration));
    if (total == -1)
    {
        printf("registrations.dat not found. Starting with an empty registration list.\n");
        return;
    }
    fp = fopen("registrations.dat", "rb");
    if (fp == NULL)
    {
        printf("Error: could not open registrations.dat\n");
        return;
    }
    while (fread(&r, sizeof(struct Registration), 1, fp) == 1)
        insertRegistrationNode(r);
    fclose(fp);
}

int saveRegistrations()
{
    FILE *fp;
    struct RegistrationNode *temp = registrationHead;
    int ok = 1;
    fp = fopen("registrations.tmp", "wb");
    if (fp == NULL)
    {
        printf("Error: could not create temporary registrations file.\n");
        return 0;
    }
    while (temp != NULL)
    {
        if (fwrite(&temp->data, sizeof(struct Registration), 1, fp) != 1)
            ok = 0;
        temp = temp->next;
    }
    fclose(fp);
    if (ok == 0)
    {
        remove("registrations.tmp");
        printf("Error while writing registrations. Old file kept safe.\n");
        return 0;
    }
    remove("registrations.dat");
    rename("registrations.tmp", "registrations.dat");
    return 1;
}

void loadWaitingList()
{
    FILE *fp;
    struct WaitingEntry entry;
    struct CircularQueue *q;
    int total;
    total = countRecordsInFile("waitinglist.dat", sizeof(struct WaitingEntry));
    if (total == -1)
    {
        printf("waitinglist.dat not found. Starting with empty waiting lists.\n");
        return;
    }
    fp = fopen("waitinglist.dat", "rb");
    if (fp == NULL)
    {
        printf("Error: could not open waitinglist.dat\n");
        return;
    }
    while (fread(&entry, sizeof(struct WaitingEntry), 1, fp) == 1)
    {
        q = getQueue(entry.courseId);
        if (q != NULL)
            enqueue(q, entry);
    }
    fclose(fp);
}

int saveWaitingList()
{
    FILE *fp;
    struct CircularQueue *q;
    int i;
    int j;
    int idx;
    int ok = 1;
    fp = fopen("waitinglist.tmp", "wb");
    if (fp == NULL)
    {
        printf("Error: could not create temporary waiting list file.\n");
        return 0;
    }
    for (i = 0; i < queueTotal; i++)
    {
        q = &allQueues[i];
        for (j = 0; j < q->count; j++)
        {
            idx = (q->front + j) % MAX_WAITLIST;
            if (fwrite(&q->items[idx], sizeof(struct WaitingEntry), 1, fp) != 1)
                ok = 0;
        }
    }
    fclose(fp);
    if (ok == 0)
    {
        remove("waitinglist.tmp");
        printf("Error while writing waiting list. Old file kept safe.\n");
        return 0;
    }
    remove("waitinglist.dat");
    rename("waitinglist.tmp", "waitinglist.dat");
    return 1;
}

void loadCounters()
{
    FILE *fp;
    struct Counters c;
    struct StudentNode *s;
    struct RegistrationNode *r;
    fp = fopen("counters.dat", "rb");
    if (fp == NULL)
        printf("counters.dat not found. Starting ID counters from the beginning.\n");
    else
    {
        if (fread(&c, sizeof(struct Counters), 1, fp) == 1)
        {
            nextStudentId = c.nextStudentId;
            nextRegistrationId = c.nextRegistrationId;
        }
        fclose(fp);
    }
    /* safety: make sure counters are always above existing IDs so IDs are never reused */
    s = studentHead;
    while (s != NULL)
    {
        if (s->data.studentId >= nextStudentId)
            nextStudentId = s->data.studentId + 1;
        s = s->next;
    }
    r = registrationHead;
    while (r != NULL)
    {
        if (r->data.registrationId >= nextRegistrationId)
            nextRegistrationId = r->data.registrationId + 1;
        r = r->next;
    }
}

int saveCounters()
{
    FILE *fp;
    struct Counters c;
    c.nextStudentId = nextStudentId;
    c.nextRegistrationId = nextRegistrationId;
    fp = fopen("counters.tmp", "wb");
    if (fp == NULL)
    {
        printf("Error: could not create temporary counters file.\n");
        return 0;
    }
    if (fwrite(&c, sizeof(struct Counters), 1, fp) != 1)
    {
        fclose(fp);
        remove("counters.tmp");
        printf("Error while writing counters. Old file kept safe.\n");
        return 0;
    }
    fclose(fp);
    remove("counters.dat");
    rename("counters.tmp", "counters.dat");
    return 1;
}

void loadHistory()
{
    int total;
    total = countRecordsInFile("history.dat", sizeof(struct Activity));
    if (total == -1)
        printf("history.dat not found. A new history file will be created.\n");
    else
        printf("Activity history loaded: %d record(s).\n", total);
}

void recordActivity(int studentId, int courseId, char operation[])
{
    FILE *fp;
    struct Activity a;
    a.studentId = studentId;
    a.courseId = courseId;
    strcpy(a.operation, operation);
    getCurrentDate(a.activityDate);
    getCurrentTime(a.activityTime);
    fp = fopen("history.dat", "ab");
    if (fp == NULL)
    {
        printf("Warning: could not save activity history.\n");
        return;
    }
    if (fwrite(&a, sizeof(struct Activity), 1, fp) != 1)
        printf("Warning: could not write activity history.\n");
    fclose(fp);
}

void initStack()
{
    undoStack.top = -1;
}

int push(struct UndoAction action)
{
    int i;
    if (undoStack.top == MAX_STACK - 1)
    {
        /* stack is full, remove the oldest action to make room */
        for (i = 0; i < MAX_STACK - 1; i++)
            undoStack.items[i] = undoStack.items[i + 1];
        undoStack.top--;
    }
    undoStack.top++;
    undoStack.items[undoStack.top] = action;
    return 1;
}

int pop(struct UndoAction *action)
{
    if (undoStack.top == -1)
        return 0;
    *action = undoStack.items[undoStack.top];
    undoStack.top--;
    return 1;
}

int peek(struct UndoAction *action)
{
    if (undoStack.top == -1)
        return 0;
    *action = undoStack.items[undoStack.top];
    return 1;
}

char *operationName(int type)
{
    if (type == 1)
        return "Add Course";
    if (type == 2)
        return "Update Course";
    if (type == 3)
        return "Register Student";
    if (type == 4)
        return "Cancel Registration";
    return "Unknown";
}

void displayStack()
{
    int i;
    printf("\n========================================\n");
    printf("          RECENT OPERATIONS (UNDO)\n");
    printf("========================================\n");
    if (undoStack.top == -1)
    {
        printf("The undo stack is empty.\n");
        return;
    }
    for (i = undoStack.top; i >= 0; i--)
    {
        if (i == undoStack.top)
            printf("TOP -> ");
        else
            printf("       ");
        printf("%s", operationName(undoStack.items[i].operationType));
        if (undoStack.items[i].operationType <= 2)
            printf(" (Course ID %d - %s)\n", undoStack.items[i].recordId, undoStack.items[i].oldCourse.courseName);
        else
            printf(" (Registration ID %d, Student %d, Course %d)\n", undoStack.items[i].recordId,
                   undoStack.items[i].oldRegistration.studentId, undoStack.items[i].oldRegistration.courseId);
    }
}

void undolastoperation()
{
    struct UndoAction action;
    struct CourseNode *cn;
    struct RegistrationNode *rn;
    int success = 0;
    int answer;
    int courseId;
    int studentId;
    int enrolled;
    displayStack();
    if (peek(&action) == 0)
        return;
    printf("\nUndo the last operation (%s)? (1 = Yes, 0 = No): ", operationName(action.operationType));
    answer = readInt();
    if (answer != 1)
    {
        printf("Undo cancelled.\n");
        return;
    }

    if (action.operationType == 1)
    {
        /* undo Add Course */
        if (courseHasAnyRegistration(action.recordId))
            printf("Cannot undo: registrations already exist for this course.\n");
        else if (deleteCourseNode(action.recordId) == 1)
        {
            saveCourses();
            success = 1;
            printf("Course %d was removed. Undo successful.\n", action.recordId);
        }
        else
            printf("Cannot undo: the course no longer exists.\n");
    }
    else if (action.operationType == 2)
    {
        /* undo Update Course */
        cn = searchCourseNode(action.recordId);
        if (cn == NULL)
            printf("Cannot undo: the course no longer exists.\n");
        else if (action.oldCourse.capacity < cn->data.enrolledCount)
            printf("Cannot undo: old capacity is smaller than the current enrolled students.\n");
        else
        {
            enrolled = cn->data.enrolledCount;
            cn->data = action.oldCourse;
            cn->data.enrolledCount = enrolled;
            saveCourses();
            success = 1;
            printf("Course details restored. Undo successful.\n");
        }
    }
    else if (action.operationType == 3)
    {
        /* undo Register Student */
        rn = searchRegistrationNode(action.recordId);
        if (rn == NULL || rn->data.status != 1)
            printf("Cannot undo: the registration is no longer active.\n");
        else
        {
            courseId = rn->data.courseId;
            studentId = rn->data.studentId;
            cn = searchCourseNode(courseId);
            if (cn != NULL && cn->data.enrolledCount > 0)
                cn->data.enrolledCount--;
            deleteRegistrationNode(action.recordId);
            saveRegistrations();
            saveCourses();
            recordActivity(studentId, courseId, "Registration Undone");
            success = 1;
            printf("Registration removed. Undo successful.\n");
            offerSeatToWaitingList(courseId);
        }
    }
    else if (action.operationType == 4)
    {
        /* undo Cancel Registration */
        rn = searchRegistrationNode(action.recordId);
        if (rn == NULL || rn->data.status != 0)
            printf("Cannot undo: the registration is not in cancelled state.\n");
        else
        {
            cn = searchCourseNode(rn->data.courseId);
            if (cn == NULL || cn->data.status == 0)
                printf("Cannot undo: the course is not active.\n");
            else if (cn->data.enrolledCount >= cn->data.capacity)
                printf("Cannot undo: the seat has been taken by another student.\n");
            else if (isAlreadyRegistered(rn->data.studentId, rn->data.courseId))
                printf("Cannot undo: the student is already registered for this course.\n");
            else
            {
                rn->data.status = action.previousStatus;
                cn->data.enrolledCount++;
                saveRegistrations();
                saveCourses();
                recordActivity(rn->data.studentId, rn->data.courseId, "Cancellation Undone");
                success = 1;
                printf("Registration restored. Undo successful.\n");
            }
        }
    }

    if (success == 1)
        pop(&action);
    else
    {
        printf("The undo entry was kept on the stack.\n");
        printf("Discard this entry so older operations can be undone? (1 = Yes, 0 = No): ");
        answer = readInt();
        if (answer == 1)
        {
            pop(&action);
            printf("Entry discarded.\n");
        }
    }
}

void saveallrecords()
{
    int ok = 1;
    if (saveCourses() == 0)
        ok = 0;
    if (saveStudents() == 0)
        ok = 0;
    if (saveRegistrations() == 0)
        ok = 0;
    if (saveWaitingList() == 0)
        ok = 0;
    if (saveCounters() == 0)
        ok = 0;
    if (ok == 1)
        printf("All records saved successfully.\n");
    else
        printf("Some records could not be saved.\n");
}

int readInt()
{
    char line[50];
    int number;
    while (1)
    {
        if (fgets(line, 50, stdin) == NULL)
            exit(0);
        if (sscanf(line, "%d", &number) == 1)
            return number;
        printf("Invalid input. Please enter a number: ");
    }
}

float readFloat()
{
    char line[50];
    float number;
    while (1)
    {
        if (fgets(line, 50, stdin) == NULL)
            exit(0);
        if (sscanf(line, "%f", &number) == 1)
            return number;
        printf("Invalid input. Please enter a number: ");
    }
}

void readString(char text[], int size)
{
    int length;
    int ch;
    if (fgets(text, size, stdin) == NULL)
        exit(0);
    length = strlen(text);
    if (length > 0 && text[length - 1] == '\n')
        text[length - 1] = '\0';
    else
    {
        /* line was too long, throw away the extra characters */
        while ((ch = getchar()) != '\n' && ch != EOF)
        {
        }
    }
}

void readRequired(char prompt[], char text[], int size)
{
    do
    {
        printf("%s", prompt);
        readString(text, size);
        if (strlen(text) == 0)
            printf("This field cannot be empty.\n");
    } while (strlen(text) == 0);
}

int readPositiveInt(char prompt[])
{
    int number;
    do
    {
        printf("%s", prompt);
        number = readInt();
        if (number <= 0)
            printf("Value must be greater than 0.\n");
    } while (number <= 0);
    return number;
}

float readNonNegativeFloat(char prompt[])
{
    float number;
    do
    {
        printf("%s", prompt);
        number = readFloat();
        if (number < 0)
            printf("Value cannot be negative.\n");
    } while (number < 0);
    return number;
}

void getCurrentDate(char date[])
{
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(date, 11, "%d-%m-%Y", t);
}

void getCurrentTime(char timeText[])
{
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(timeText, 9, "%I:%M %p", t);
}

void pauseScreen()
{
    printf("\nPress any key to continue...");
    getch();
    printf("\n");
}

void makeLower(char source[], char dest[])
{
    int i = 0;
    while (source[i] != '\0')
    {
        if (source[i] >= 'A' && source[i] <= 'Z')
            dest[i] = source[i] + 32;
        else
            dest[i] = source[i];
        i++;
    }
    dest[i] = '\0';
}

int compareNames(char a[], char b[])
{
    char lowerA[200];
    char lowerB[200];
    makeLower(a, lowerA);
    makeLower(b, lowerB);
    return strcmp(lowerA, lowerB);
}

int containsText(char name[], char key[])
{
    char lowerName[200];
    char lowerKey[200];
    makeLower(name, lowerName);
    makeLower(key, lowerKey);
    if (strstr(lowerName, lowerKey) != NULL)
        return 1;
    return 0;
}

char *statusText(int status)
{
    if (status == 1)
        return "Active";
    return "Inactive";
}

char *registrationStatusText(int status)
{
    if (status == 1)
        return "Active";
    if (status == 2)
        return "Completed";
    return "Cancelled";
}

int insertCourseNode(struct Course c)
{
    struct CourseNode *newNode;
    struct CourseNode *temp;
    newNode = (struct CourseNode *)malloc(sizeof(struct CourseNode));
    if (newNode == NULL)
    {
        printf("Memory allocation failed!\n");
        return 0;
    }
    newNode->data = c;
    newNode->next = NULL;
    if (courseHead == NULL)
        courseHead = newNode;
    else
    {
        temp = courseHead;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newNode;
    }
    return 1;
}

struct CourseNode *searchCourseNode(int id)
{
    struct CourseNode *temp = courseHead;
    while (temp != NULL)
    {
        if (temp->data.courseId == id)
            return temp;
        temp = temp->next;
    }
    return NULL;
}

int deleteCourseNode(int id)
{
    struct CourseNode *temp = courseHead;
    struct CourseNode *prev = NULL;
    while (temp != NULL && temp->data.courseId != id)
    {
        prev = temp;
        temp = temp->next;
    }
    if (temp == NULL)
        return 0;
    if (prev == NULL)
        courseHead = temp->next;
    else
        prev->next = temp->next;
    free(temp);
    return 1;
}

void displayCourseList()
{
    struct CourseNode *temp = courseHead;
    if (temp == NULL)
    {
        printf("No courses found.\n");
        return;
    }
    printCourseHeader();
    while (temp != NULL)
    {
        printCourseRow(temp->data);
        temp = temp->next;
    }
}

int insertStudentNode(struct Student s)
{
    struct StudentNode *newNode;
    struct StudentNode *temp;
    newNode = (struct StudentNode *)malloc(sizeof(struct StudentNode));
    if (newNode == NULL)
    {
        printf("Memory allocation failed!\n");
        return 0;
    }
    newNode->data = s;
    newNode->next = NULL;
    if (studentHead == NULL)
        studentHead = newNode;
    else
    {
        temp = studentHead;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newNode;
    }
    return 1;
}

struct StudentNode *searchStudentNode(int id)
{
    struct StudentNode *temp = studentHead;
    while (temp != NULL)
    {
        if (temp->data.studentId == id)
            return temp;
        temp = temp->next;
    }
    return NULL;
}

int insertRegistrationNode(struct Registration r)
{
    struct RegistrationNode *newNode;
    struct RegistrationNode *temp;
    newNode = (struct RegistrationNode *)malloc(sizeof(struct RegistrationNode));
    if (newNode == NULL)
    {
        printf("Memory allocation failed!\n");
        return 0;
    }
    newNode->data = r;
    newNode->next = NULL;
    if (registrationHead == NULL)
        registrationHead = newNode;
    else
    {
        temp = registrationHead;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newNode;
    }
    return 1;
}

struct RegistrationNode *searchRegistrationNode(int id)
{
    struct RegistrationNode *temp = registrationHead;
    while (temp != NULL)
    {
        if (temp->data.registrationId == id)
            return temp;
        temp = temp->next;
    }
    return NULL;
}

int deleteRegistrationNode(int id)
{
    struct RegistrationNode *temp = registrationHead;
    struct RegistrationNode *prev = NULL;
    while (temp != NULL && temp->data.registrationId != id)
    {
        prev = temp;
        temp = temp->next;
    }
    if (temp == NULL)
        return 0;
    if (prev == NULL)
        registrationHead = temp->next;
    else
        prev->next = temp->next;
    free(temp);
    return 1;
}

void freeAllLists()
{
    struct CourseNode *c;
    struct StudentNode *s;
    struct RegistrationNode *r;
    while (courseHead != NULL)
    {
        c = courseHead;
        courseHead = courseHead->next;
        free(c);
    }
    while (studentHead != NULL)
    {
        s = studentHead;
        studentHead = studentHead->next;
        free(s);
    }
    while (registrationHead != NULL)
    {
        r = registrationHead;
        registrationHead = registrationHead->next;
        free(r);
    }
}

char *studentNameOf(int id)
{
    struct StudentNode *node = searchStudentNode(id);
    if (node == NULL)
        return "Unknown";
    return node->data.studentName;
}

char *courseNameOf(int id)
{
    struct CourseNode *node = searchCourseNode(id);
    if (node == NULL)
        return "Unknown";
    return node->data.courseName;
}

int countActiveRegistrationsOfCourse(int courseId)
{
    struct RegistrationNode *temp = registrationHead;
    int count = 0;
    while (temp != NULL)
    {
        if (temp->data.courseId == courseId && temp->data.status == 1)
            count++;
        temp = temp->next;
    }
    return count;
}

int countActiveRegistrationsOfStudent(int studentId)
{
    struct RegistrationNode *temp = registrationHead;
    int count = 0;
    while (temp != NULL)
    {
        if (temp->data.studentId == studentId && temp->data.status == 1)
            count++;
        temp = temp->next;
    }
    return count;
}

int isAlreadyRegistered(int studentId, int courseId)
{
    struct RegistrationNode *temp = registrationHead;
    while (temp != NULL)
    {
        if (temp->data.studentId == studentId && temp->data.courseId == courseId && temp->data.status == 1)
            return 1;
        temp = temp->next;
    }
    return 0;
}

int courseHasAnyRegistration(int courseId)
{
    struct RegistrationNode *temp = registrationHead;
    while (temp != NULL)
    {
        if (temp->data.courseId == courseId)
            return 1;
        temp = temp->next;
    }
    return 0;
}


/* ==================== MAIN FUNCTION ==================== */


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
