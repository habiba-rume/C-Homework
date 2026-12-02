#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct date {
    int year, month, day;
};

struct student {
    int number;
    char name[10];
    double grade;
    struct date *birthday;
    struct student *next;
};

struct student *create_student(int num, const char *name, double grade, int y, int m, int d) {
    struct student *s = malloc(sizeof(struct student));
    s->birthday = malloc(sizeof(struct date));
    s->number = num;
    strcpy(s->name, name);
    s->grade = grade;
    s->birthday->year = y;
    s->birthday->month = m;
    s->birthday->day = d;
    s->next = NULL;
    return s;
}

int main(void) {
    struct student *head = create_student(202611111, "Park", 3.42, 2005, 3, 15);
    struct student *second = create_student(202622222, "Kim", 4.31, 2004, 11, 2);
    struct student *third = create_student(202633333, "Lee", 2.98, 2006, 7, 21);
    struct student *fourth = create_student(0, "", 0.0, 0, 0, 0);

    scanf("%d %9s %lf", &fourth->number, fourth->name, &fourth->grade);
    scanf("%d %d %d", &fourth->birthday->year, &fourth->birthday->month, &fourth->birthday->day);

    head->next = second;
    second->next = third;
    third->next = fourth;

    struct student *p, *best = head, *next;
    double total = 0.0;
    int i = 1;

    for (p = head; p != NULL; p = p->next) {
        printf("Student %d: %d %s %.2f %04d-%02d-%02d\n",
               i++, p->number, p->name, p->grade,
               p->birthday->year, p->birthday->month, p->birthday->day);
        total += p->grade;
        if (p->grade > best->grade) best = p;
    }

    printf("Total: %.2f\nAverage: %.2f\nBest: %s\n", total, total / 4.0, best->name);

    for (p = head; p != NULL; p = next) {
        next = p->next;
        free(p->birthday);
        free(p);
    }

    return 0;
}