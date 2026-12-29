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
