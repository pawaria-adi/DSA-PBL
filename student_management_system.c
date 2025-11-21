/*
 Student Management System in C
 Data structure: singly linked list
 Features: add, update, delete, search, sort (merge sort), save/load CSV, stats
 Compile: gcc -o student_system student_system.c
 Run: ./student_system
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define NAME_LEN 64
#define GENDER_LEN 8
#define LINE_LEN 256
#define FILE_NAME "students.csv"

typedef struct Student {
    int id;
    char name[NAME_LEN];
    int age;
    char gender[GENDER_LEN];
    float marks;
    struct Student *next;
} Student;

/* ---------- Utility functions ---------- */

Student* create_student(int id, const char *name, int age, const char *gender, float marks) {
    Student *s = (Student*)malloc(sizeof(Student));
    if (!s) { perror("malloc"); exit(EXIT_FAILURE); }
    s->id = id;
    strncpy(s->name, name, NAME_LEN - 1); s->name[NAME_LEN - 1] = '\0';
    s->age = age;
    strncpy(s->gender, gender, GENDER_LEN - 1); s->gender[GENDER_LEN - 1] = '\0';
    s->marks = marks;
    s->next = NULL;
    return s;
}

void free_list(Student *head) {
    Student *cur = head;
    while (cur) {
        Student *tmp = cur;
        cur = cur->next;
        free(tmp);
    }
}

/* ---------- CRUD operations ---------- */

int id_exists(Student *head, int id) {
    while (head) {
        if (head->id == id) return 1;
        head = head->next;
    }
    return 0;
}

void add_student(Student **head_ref, Student *new_st) {
    if (!*head_ref) {
        *head_ref = new_st;
        return;
    }
    // Insert at end
    Student *cur = *head_ref;
    while (cur->next) cur = cur->next;
    cur->next = new_st;
}

Student* find_by_id(Student *head, int id) {
    while (head) {
        if (head->id == id) return head;
        head = head->next;
    }
    return NULL;
}

void delete_student(Student **head_ref, int id) {
    Student *cur = *head_ref, *prev = NULL;
    while (cur && cur->id != id) {
        prev = cur;
        cur = cur->next;
    }
    if (!cur) {
        printf("No student with ID %d found.\n", id);
        return;
    }
    if (!prev) *head_ref = cur->next;
    else prev->next = cur->next;
    free(cur);
    printf("Student with ID %d deleted.\n", id);
}

void update_student(Student *head, int id) {
    Student *s = find_by_id(head, id);
    if (!s) { printf("No student with ID %d found.\n", id); return; }
    printf("Updating student (ID %d). Leave field empty to keep current value.\n", id);
    char buf[LINE_LEN];

    printf("Current name: %s\nNew name: ", s->name);
    fgets(buf, sizeof(buf), stdin);
    if (buf[0] != '\n') {
        buf[strcspn(buf, "\n")] = 0;
        strncpy(s->name, buf, NAME_LEN-1); s->name[NAME_LEN-1] = '\0';
    }

    printf("Current age: %d\nNew age: ", s->age);
    fgets(buf, sizeof(buf), stdin);
    if (buf[0] != '\n') {
        int age = atoi(buf);
        if (age > 0) s->age = age;
    }

    printf("Current gender: %s\nNew gender: ", s->gender);
    fgets(buf, sizeof(buf), stdin);
    if (buf[0] != '\n') {
        buf[strcspn(buf, "\n")] = 0;
        strncpy(s->gender, buf, GENDER_LEN-1); s->gender[GENDER_LEN-1] = '\0';
    }

    printf("Current marks: %.2f\nNew marks: ", s->marks);
    fgets(buf, sizeof(buf), stdin);
    if (buf[0] != '\n') {
        float m = atof(buf);
        if (m >= 0.0f && m <= 100.0f) s->marks = m;
    }

    printf("Student updated.\n");
}

/* ---------- Search ---------- */

void search_by_name(Student *head, const char *q) {
    int found = 0;
    for (; head; head = head->next) {
        if (strcasestr(head->name, q)) {
            printf("ID: %d | Name: %s | Age: %d | Gender: %s | Marks: %.2f\n",
                   head->id, head->name, head->age, head->gender, head->marks);
            found = 1;
        }
    }
    if (!found) printf("No students matching '%s'.\n", q);
}

/* ---------- Display ---------- */

void display_student(const Student *s) {
    printf("ID: %d | Name: %s | Age: %d | Gender: %s | Marks: %.2f\n",
           s->id, s->name, s->age, s->gender, s->marks);
}

void display_all(Student *head) {
    if (!head) { printf("No students to display.\n"); return; }
    printf("---- Student List ----\n");
    while (head) {
        display_student(head);
        head = head->next;
    }
}

/* ---------- Sorting (merge sort on linked list) ---------- */

Student* sorted_merge(Student *a, Student *b, int sortByMarks, int ascending) {
    if (!a) return b;
    if (!b) return a;
    Student *result = NULL;
    int takeA;
    if (sortByMarks) {
        if (ascending) takeA = (a->marks <= b->marks);
        else takeA = (a->marks >= b->marks);
    } else {
        if (ascending) takeA = (a->id <= b->id);
        else takeA = (a->id >= b->id);
    }
    if (takeA) {
        result = a;
        result->next = sorted_merge(a->next, b, sortByMarks, ascending);
    } else {
        result = b;
        result->next = sorted_merge(a, b->next, sortByMarks, ascending);
    }
    return result;
}

void front_back_split(Student *source, Student **frontRef, Student **backRef) {
    Student *fast, *slow;
    if (!source || !source->next) {
        *frontRef = source;
        *backRef = NULL;
    } else {
        slow = source;
        fast = source->next;
        while (fast) {
            fast = fast->next;
            if (fast) {
                slow = slow->next;
                fast = fast->next;
            }
        }
        *frontRef = source;
        *backRef = slow->next;
        slow->next = NULL;
    }
}

void merge_sort(Student **headRef, int sortByMarks, int ascending) {
    Student *head = *headRef;
    if (!head || !head->next) return;
    Student *a, *b;
    front_back_split(head, &a, &b);
    merge_sort(&a, sortByMarks, ascending);
    merge_sort(&b, sortByMarks, ascending);
    *headRef = sorted_merge(a, b, sortByMarks, ascending);
}

/* ---------- Persistence (CSV) ---------- */

void save_to_file(Student *head, const char *filename) {
    FILE *f = fopen(filename, "w");
    if (!f) { perror("fopen"); return; }
    // CSV header
    fprintf(f, "id,name,age,gender,marks\n");
    while (head) {
        // Escape commas in name by replacing with space (simple approach)
        char namecpy[NAME_LEN];
        strncpy(namecpy, head->name, NAME_LEN-1);
        namecpy[NAME_LEN-1] = '\0';
        for (int i = 0; namecpy[i]; ++i) if (namecpy[i] == ',') namecpy[i] = ' ';
        fprintf(f, "%d,%s,%d,%s,%.2f\n", head->id, namecpy, head->age, head->gender, head->marks);
        head = head->next;
    }
    fclose(f);
    printf("Saved to %s\n", filename);
}

void load_from_file(Student **headRef, const char *filename) {
    FILE *f = fopen(filename, "r");
    if (!f) {
        printf("No file %s found. Start with empty database.\n", filename);
        return;
    }
    char line[LINE_LEN];
    // Skip header
    if (!fgets(line, sizeof(line), f)) { fclose(f); return; }
    while (fgets(line, sizeof(line), f)) {
        // parse CSV: id,name,age,gender,marks
        char *tok;
        int id = 0, age = 0;
        char name[NAME_LEN] = "";
        char gender[GENDER_LEN] = "";
        float marks = 0.0f;

        tok = strtok(line, ",");
        if (!tok) continue;
        id = atoi(tok);

        tok = strtok(NULL, ",");
        if (!tok) continue;
        strncpy(name, tok, NAME_LEN-1);
        name[strcspn(name, "\n")] = '\0'; // trim
        // Next token is age
        tok = strtok(NULL, ",");
        if (!tok) continue;
        age = atoi(tok);
        tok = strtok(NULL, ",");
        if (!tok) continue;
        strncpy(gender, tok, GENDER_LEN-1);
        gender[strcspn(gender, "\n")] = '\0';
        tok = strtok(NULL, ",");
        if (!tok) continue;
        marks = atof(tok);

        if (!id_exists(*headRef, id)) {
            Student *s = create_student(id, name, age, gender, marks);
            add_student(headRef, s);
        }
    }
    fclose(f);
    printf("Loaded data from %s\n", filename);
}

/* ---------- Statistics ---------- */

void show_average(Student *head) {
    if (!head) { printf("No students.\n"); return; }
    int cnt = 0;
    double sum = 0.0;
    for (; head; head = head->next) {
        sum += head->marks;
        cnt++;
    }
    printf("Count: %d | Average marks: %.2f\n", cnt, (double)sum / cnt);
}

void show_top_n(Student *head, int n) {
    if (!head) { printf("No students.\n"); return; }
    // Make a copy (shallow) and sort by marks descending
    Student *copy = NULL;
    for (Student *p = head; p; p = p->next) {
        Student *s = create_student(p->id, p->name, p->age, p->gender, p->marks);
        add_student(&copy, s);
    }
    merge_sort(&copy, 1, 0); // sortByMarks=1, ascending=0 -> descending
    printf("Top %d students by marks:\n", n);
    int i = 0;
    for (Student *p = copy; p && i < n; p = p->next, ++i) {
        printf("%d) ", i+1);
        display_student(p);
    }
    free_list(copy);
}

/* ---------- Input helpers ---------- */

int read_int(const char *prompt) {
    char buf[LINE_LEN];
    int val;
    while (1) {
        printf("%s", prompt);
        if (!fgets(buf, sizeof(buf), stdin)) return 0;
        if (buf[0] == '\n') return -1;
        val = atoi(buf);
        if (val != 0 || strcmp(buf, "0\n") == 0) return val;
        printf("Enter a valid integer.\n");
    }
}

float read_float(const char *prompt) {
    char buf[LINE_LEN];
    float val;
    while (1) {
        printf("%s", prompt);
        if (!fgets(buf, sizeof(buf), stdin)) return 0.0f;
        if (buf[0] == '\n') return -1.0f;
        val = atof(buf);
        return val;
    }
}

void read_str(const char *prompt, char *out, int maxlen) {
    printf("%s", prompt);
    if (!fgets(out, maxlen, stdin)) { out[0] = '\0'; return; }
    out[strcspn(out, "\n")] = 0;
}

/* ---------- Menu / Main ---------- */

void show_menu() {
    printf("\n==== Student Management System ====\n"
           "1. Add student\n"
           "2. Update student\n"
           "3. Delete student\n"
           "4. Search by ID\n"
           "5. Search by name\n"
           "6. Display all\n"
           "7. Sort (by ID or marks)\n"
           "8. Show average marks\n"
           "9. Show top N students\n"
           "10. Save to file\n"
           "11. Load from file (merge)\n"
           "0. Exit\n"
           "Choose an option: ");
}

int main() {
    Student *head = NULL;
    load_from_file(&head, FILE_NAME);

    int choice;
    char buf[LINE_LEN];

    while (1) {
        show_menu();
        if (!fgets(buf, sizeof(buf), stdin)) break;
        choice = atoi(buf);

        if (choice == 0) {
            save_to_file(head, FILE_NAME);
            break;
        }

        if (choice == 1) { // Add
            int id = read_int("Enter ID (integer): ");
            if (id < 0) { printf("Cancelled.\n"); continue; }
            if (id_exists(head, id)) { printf("ID already exists.\n"); continue; }
            char name[NAME_LEN];
            read_str("Enter name: ", name, NAME_LEN);
            int age = read_int("Enter age: ");
            char gender[GENDER_LEN];
            read_str("Enter gender: ", gender, GENDER_LEN);
            float marks = read_float("Enter marks (0-100): ");
            Student *s = create_student(id, name, age, gender, marks);
            add_student(&head, s);
            printf("Student added.\n");
        }
        else if (choice == 2) { // Update
            int id = read_int("Enter ID to update: ");
            if (id < 0) { printf("Cancelled.\n"); continue; }
            update_student(head, id);
        }
        else if (choice == 3) { // Delete
            int id = read_int("Enter ID to delete: ");
            if (id < 0) { printf("Cancelled.\n"); continue; }
            delete_student(&head, id);
        }
        else if (choice == 4) { // Search by ID
            int id = read_int("Enter ID to search: ");
            Student *s = find_by_id(head, id);
            if (s) display_student(s); else printf("Not found.\n");
        }
        else if (choice == 5) { // Search by name
            char q[NAME_LEN];
            read_str("Enter name (or part of it): ", q, NAME_LEN);
            search_by_name(head, q);
        }
        else if (choice == 6) { display_all(head); }
        else if (choice == 7) {
            printf("Sort by: 1) ID  2) Marks\nChoose: ");
            if (!fgets(buf, sizeof(buf), stdin)) continue;
            int by = atoi(buf);
            printf("Order: 1) Ascending 2) Descending\nChoose: ");
            if (!fgets(buf, sizeof(buf), stdin)) continue;
            int ord = atoi(buf);
            int sortByMarks = (by == 2);
            int ascending = (ord == 1);
            merge_sort(&head, sortByMarks, ascending);
            printf("Sorted.\n");
        }
        else if (choice == 8) { show_average(head); }
        else if (choice == 9) {
            int n = read_int("Enter N: ");
            if (n > 0) show_top_n(head, n);
            else printf("Invalid N.\n");
        }
        else if (choice == 10) { save_to_file(head, FILE_NAME); }
        else if (choice == 11) { load_from_file(&head, FILE_NAME); }
        else printf("Invalid option.\n");
    }

    free_list(head);
    printf("Goodbye.\n");
    return 0;
}
