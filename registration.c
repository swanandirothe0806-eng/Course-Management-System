#include "portal.h"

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
