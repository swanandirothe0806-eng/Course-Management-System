#include "portal.h"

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
