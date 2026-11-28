#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct {
    int *assessments;
    int num_assessments;
} Course;

typedef struct {
    Course *courses;
    int num_courses;
} Student;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    
    Student *students = (Student *)malloc(n * sizeof(Student));
    if (!students) return 0;
    
    for (int i = 0; i < n; i++) {
        int c;
        scanf("%d", &c);
        students[i].num_courses = c;
        students[i].courses = (Course *)malloc(c * sizeof(Course));
        
        for (int j = 0; j < c; j++) {
            int a;
            scanf("%d", &a);
            students[i].courses[j].num_assessments = a;
            students[i].courses[j].assessments = (int *)malloc(a * sizeof(int));
            
            for (int k = 0; k < a; k++) {
                scanf("%d", &students[i].courses[j].assessments[k]);
            }
        }
    }
    
    for (int i = 0; i < n; i++) {
        printf("Student %d:\n", i + 1);
        double course_avg_sum = 0.0;
        
        for (int j = 0; j < students[i].num_courses; j++) {
            double sum = 0.0;
            for (int k = 0; k < students[i].courses[j].num_assessments; k++) {
                sum += students[i].courses[j].assessments[k];
            }
            double avg = sum / students[i].courses[j].num_assessments;
            printf("Course %d Average: %.2f\n", j + 1, avg);
            course_avg_sum += avg;
        }
        
        double overall_avg = course_avg_sum / students[i].num_courses;
        printf("Overall Average: %.2f\n", overall_avg);
    }
    
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < students[i].num_courses; j++) {
            free(students[i].courses[j].assessments);
        }
        free(students[i].courses);
    }
    free(students);
    
    return 0;
}
