/*
 * Project Title : Student Academic Performance Management System
 * Course        : CSE103
 * Language      : C
 *
 * Concepts used in this project:
 *   Loops      - for, while and do-while loops
 *   2D Array   - marks[MAX_STUDENTS][MAX_COURSES] stores marks of all students
 *   Functions  - separate user-defined function for each task
 *   Pointers   - used in input_count(), calculate_result(), find_highest_lowest(),
 *                count_pass_fail() and search_student()
 *   Strings    - student names are stored in a 2D character array
 */

#include <stdio.h>

#define MAX_STUDENTS 10
#define MAX_COURSES 5
#define NAME_SIZE 30

/*
 * Colors for the terminal output.
 * These are special characters (escape sequences). printf() prints them
 * like normal text, and the terminal changes the text color.
 */
#define RED    "\033[1;31m"
#define GREEN  "\033[1;32m"
#define YELLOW "\033[1;33m"
#define CYAN   "\033[1;36m"
#define RESET  "\033[0m"

/* Function prototypes */
void show_menu();
void pause_screen();
int get_valid_number(int min, int max);
void input_count(int *num_students, int *num_courses);
void input_student_data(int num_students, int num_courses, int ids[],
                        char names[][NAME_SIZE], int marks[][MAX_COURSES]);
void calculate_result(int marks[], int num_courses, int *total, float *average);
void get_grade(float average, char grade[]);
void display_all_results(int num_students, int ids[], char names[][NAME_SIZE],
                         int total[], float average[]);
void find_highest_lowest(float *average, int num_students, int *high_index, int *low_index);
void count_pass_fail(float *average, int num_students, int *pass, int *fail);
void display_class_summary(int num_students, int num_courses, int ids[],
                           char names[][NAME_SIZE], int marks[][MAX_COURSES], float average[]);
int search_student(int *ids, int num_students, int search_id);
void display_one_student(int index, int num_courses, int ids[], char names[][NAME_SIZE],
                         int marks[][MAX_COURSES], int total[], float average[]);

int main()
{
    int ids[MAX_STUDENTS];
    char names[MAX_STUDENTS][NAME_SIZE];
    int marks[MAX_STUDENTS][MAX_COURSES];   /* 2D array: row = student, column = course */
    int total[MAX_STUDENTS];
    float average[MAX_STUDENTS];

    int num_students = 0, num_courses = 0;
    int choice, i, search_id, index;

    /* Menu will be shown again and again until the user selects 5 (Exit) */
    do
    {
        show_menu();
        choice = get_valid_number(1, 5);

        /* Options 2, 3 and 4 need data first */
        if (choice >= 2 && choice <= 4 && num_students == 0)
        {
            printf(RED "\n  No data found. Please select option 1 first.\n" RESET);
            pause_screen();
            continue;
        }

        switch (choice)
        {
        case 1:
            input_count(&num_students, &num_courses);
            input_student_data(num_students, num_courses, ids, names, marks);

            /* calculate total and average of every student */
            for (i = 0; i < num_students; i++)
            {
                calculate_result(marks[i], num_courses, &total[i], &average[i]);
            }
            printf(GREEN "\n  Data of %d students saved successfully.\n" RESET, num_students);
            break;

        case 2:
            display_all_results(num_students, ids, names, total, average);
            break;

        case 3:
            display_class_summary(num_students, num_courses, ids, names, marks, average);
            break;

        case 4:
            printf("\n  Enter Student ID to search: ");
            search_id = get_valid_number(1, 999999);
            index = search_student(ids, num_students, search_id);

            if (index == -1)
            {
                printf(RED "\n  Student with ID %d does not exist.\n" RESET, search_id);
            }
            else
            {
                display_one_student(index, num_courses, ids, names, marks, total, average);
            }
            break;

        case 5:
            printf(CYAN "\n  Thank you for using the system. Goodbye!\n\n" RESET);
            break;
        }

        /* wait before showing the menu again, so the output can be read */
        if (choice != 5)
            pause_screen();

    } while (choice != 5);

    return 0;
}

/* Displays the main menu */
void show_menu()
{
    printf(CYAN "\n  +==================================================+\n");
    printf("  |  STUDENT ACADEMIC PERFORMANCE MANAGEMENT SYSTEM  |\n");
    printf("  +==================================================+\n" RESET);
    printf("  |  [1] Enter Student Information and Marks         |\n");
    printf("  |  [2] Display All Students' Results               |\n");
    printf("  |  [3] Display Class Performance Summary           |\n");
    printf("  |  [4] Search for a Student by ID                  |\n");
    printf("  |  [5] Exit                                        |\n");
    printf("  +--------------------------------------------------+\n");
    printf(YELLOW "  Enter your choice (1-5): " RESET);
}

/* Waits until the user presses Enter */
void pause_screen()
{
    printf("\n  Press Enter to continue...");
    while (getchar() != '\n')   /* remove the Enter left by scanf() */
        ;
    getchar();                  /* wait for the user to press Enter */
}

/*
 * Takes a number from the keyboard (input validation).
 * scanf() returns 1 if a number was read. If the user types letters,
 * scanf() returns 0, so the wrong characters are removed with getchar().
 * If the number is not between min and max, it asks again.
 */
int get_valid_number(int min, int max)
{
    int number;

    while (scanf("%d", &number) != 1 || number < min || number > max)
    {
        while (getchar() != '\n')   /* clear the wrong input */
            ;
        printf(RED "  Invalid input! Enter a value between %d and %d: " RESET, min, max);
    }
    return number;
}

/*
 * Takes number of students and number of courses.
 * POINTER: values are stored directly in main()'s variables
 * through *num_students and *num_courses.
 */
void input_count(int *num_students, int *num_courses)
{
    printf(CYAN "\n  ---------- ENTER STUDENT INFORMATION ----------\n\n" RESET);
    printf("  Enter number of students (1-%d): ", MAX_STUDENTS);
    *num_students = get_valid_number(1, MAX_STUDENTS);

    printf("  Enter number of courses (1-%d) : ", MAX_COURSES);
    *num_courses = get_valid_number(1, MAX_COURSES);
}

/* Takes ID, name and marks of every student */
void input_student_data(int num_students, int num_courses, int ids[],
                        char names[][NAME_SIZE], int marks[][MAX_COURSES])
{
    int i, j, id;

    for (i = 0; i < num_students; i++)
    {
        printf(YELLOW "\n  >> Student %d\n" RESET, i + 1);

        /* ID must be positive and must not be repeated */
        printf("     Student ID                 : ");
        id = get_valid_number(1, 999999);
        while (search_student(ids, i, id) != -1)
        {
            printf(RED "     This ID already exists! Enter another ID: " RESET);
            id = get_valid_number(1, 999999);
        }
        ids[i] = id;

        printf("     Student Name (no space)    : ");
        scanf("%s", names[i]);

        /* nested loop: fills one row of the 2D array */
        for (j = 0; j < num_courses; j++)
        {
            printf("     Marks of Course %d (0-100)  : ", j + 1);
            marks[i][j] = get_valid_number(0, 100);
        }
    }
}

/*
 * Calculates total and average marks of ONE student.
 * marks[] is one row of the 2D array.
 * POINTER: result is stored in the variables pointed to by total and average.
 */
void calculate_result(int marks[], int num_courses, int *total, float *average)
{
    int j;
    *total = 0;

    for (j = 0; j < num_courses; j++)
    {
        *total = *total + marks[j];
    }
    *average = (float)(*total) / num_courses;
}

/* Puts the letter grade in grade[] according to the average */
void get_grade(float average, char grade[])
{
    grade[1] = '\0';

    if (average >= 80)
    {
        grade[0] = 'A';
        grade[1] = '+';
        grade[2] = '\0';
    }
    else if (average >= 70)
        grade[0] = 'A';
    else if (average >= 60)
        grade[0] = 'B';
    else if (average >= 50)
        grade[0] = 'C';
    else if (average >= 40)
        grade[0] = 'D';
    else
        grade[0] = 'F';
}

/* Shows the result of all students in a table */
void display_all_results(int num_students, int ids[], char names[][NAME_SIZE],
                         int total[], float average[])
{
    int i;
    char grade[3];

    printf(CYAN "\n  ------------------- ALL STUDENTS' RESULTS -------------------\n\n" RESET);
    printf("  +--------+-----------------+-------+---------+-------+--------+\n");
    printf("  | %-6s | %-15s | %-5s | %-7s | %-5s | %-6s |\n",
           "ID", "Name", "Total", "Average", "Grade", "Status");
    printf("  +--------+-----------------+-------+---------+-------+--------+\n");

    for (i = 0; i < num_students; i++)
    {
        get_grade(average[i], grade);
        printf("  | %-6d | %-15s | %5d | %7.2f | %-5s | ",
               ids[i], names[i], total[i], average[i], grade);

        /* Pass in green, Fail in red */
        if (average[i] >= 40)
            printf(GREEN "%-6s" RESET " |\n", "Pass");
        else
            printf(RED "%-6s" RESET " |\n", "Fail");
    }
    printf("  +--------+-----------------+-------+---------+-------+--------+\n");
}

/*
 * Finds the index of the student with highest and lowest average.
 * POINTER: array is received using a pointer, and the two answers
 * are returned through *high_index and *low_index.
 */
void find_highest_lowest(float *average, int num_students, int *high_index, int *low_index)
{
    int i;
    *high_index = 0;
    *low_index = 0;

    for (i = 1; i < num_students; i++)
    {
        if (*(average + i) > *(average + *high_index))
            *high_index = i;

        if (*(average + i) < *(average + *low_index))
            *low_index = i;
    }
}

/*
 * Counts how many students passed and failed (pass mark = 40).
 * POINTER: the counts are returned through *pass and *fail.
 */
void count_pass_fail(float *average, int num_students, int *pass, int *fail)
{
    int i = 0;
    *pass = 0;
    *fail = 0;

    while (i < num_students)
    {
        if (*(average + i) >= 40)
            (*pass)++;
        else
            (*fail)++;
        i++;
    }
}

/* Shows highest, lowest, course-wise average and pass/fail count */
void display_class_summary(int num_students, int num_courses, int ids[],
                           char names[][NAME_SIZE], int marks[][MAX_COURSES], float average[])
{
    int i, j, sum;
    int high, low, pass, fail;

    find_highest_lowest(average, num_students, &high, &low);
    count_pass_fail(average, num_students, &pass, &fail);

    printf(CYAN "\n  ---------------- CLASS PERFORMANCE SUMMARY ----------------\n\n" RESET);
    printf("  +----------------+-----------------+--------+---------+\n");
    printf("  | %-14s | %-15s | %-6s | %-7s |\n", "", "Name", "ID", "Average");
    printf("  +----------------+-----------------+--------+---------+\n");
    printf("  | %-14s | %-15s | %-6d | " GREEN "%7.2f" RESET " |\n",
           "Highest", names[high], ids[high], average[high]);
    printf("  | %-14s | %-15s | %-6d | " RED "%7.2f" RESET " |\n",
           "Lowest", names[low], ids[low], average[low]);
    printf("  +----------------+-----------------+--------+---------+\n");

    /* outer loop = course (column), inner loop = student (row) */
    printf("\n  Class average in each course:\n");
    printf("  +------------+---------------+\n");
    printf("  | %-10s | %-13s |\n", "Course", "Class Average");
    printf("  +------------+---------------+\n");
    for (j = 0; j < num_courses; j++)
    {
        sum = 0;
        for (i = 0; i < num_students; i++)
        {
            sum = sum + marks[i][j];
        }
        printf("  | Course %-3d | %13.2f |\n", j + 1, (float)sum / num_students);
    }
    printf("  +------------+---------------+\n");

    printf("\n  Students passed : " GREEN "%d" RESET "\n", pass);
    printf("  Students failed : " RED "%d" RESET "\n", fail);
    printf("  Total students  : %d\n", num_students);
}

/*
 * Searches an ID in the ids array.
 * POINTER: the array is received using a pointer.
 * Returns the index if found, otherwise returns -1.
 */
int search_student(int *ids, int num_students, int search_id)
{
    int i;
    for (i = 0; i < num_students; i++)
    {
        if (*(ids + i) == search_id)
            return i;
    }
    return -1;
}

/* Shows the complete result of one student */
void display_one_student(int index, int num_courses, int ids[], char names[][NAME_SIZE],
                         int marks[][MAX_COURSES], int total[], float average[])
{
    int j;
    char grade[3];

    get_grade(average[index], grade);

    printf(CYAN "\n  ---------------- STUDENT FOUND ----------------\n\n" RESET);
    printf("  +-----------------+---------------------+\n");
    printf("  | %-15s | %-19d |\n", "Student ID", ids[index]);
    printf("  | %-15s | %-19s |\n", "Name", names[index]);
    printf("  +-----------------+---------------------+\n");
    for (j = 0; j < num_courses; j++)
    {
        printf("  | Course %-8d | %-19d |\n", j + 1, marks[index][j]);
    }
    printf("  +-----------------+---------------------+\n");
    printf("  | %-15s | %-19d |\n", "Total", total[index]);
    printf("  | %-15s | %-19.2f |\n", "Average", average[index]);
    printf("  | %-15s | %-19s |\n", "Grade", grade);

    if (average[index] >= 40)
        printf("  | %-15s | " GREEN "%-19s" RESET " |\n", "Status", "Pass");
    else
        printf("  | %-15s | " RED "%-19s" RESET " |\n", "Status", "Fail");
    printf("  +-----------------+---------------------+\n");
}
