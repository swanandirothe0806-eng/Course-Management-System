#include "portal.h"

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
