//
// Created by f1779 on 2025/12/2.
//
#include "based.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <cmd.h>
#include <ctype.h>

List create_list(const int type) {
    return (List){NULL, NULL, 0, type};
}

Node *create_node(const Data data, const Type type) {
    Node *new_node = calloc(1, sizeof(Node));
    if (!new_node) return NULL;
    new_node->data = data;
    new_node->type = type;
    new_node->next = NULL;
    new_node->prev = NULL;
    return new_node;
}

void forEach(List *list, void* data, void (*handle)(Node *node, void *data)) {
    if (!list || !handle) return;
    Node *current = list->head;
    while (current) {
        handle(current, data);
        current = current->next;
    }
}

List create_student_list() {
    return create_list(STU);
}

List create_course_list() {
    return create_list(COURSE);
}

List create_interrelated_list() {
    return create_list(INTERRELATED);
}

int insert_node(List *list, Node *node) {
    if (!list || !node) return 0;
    if (list->type != node->type) return 0;
    node->prev = list->tail;
    if (list->tail)
        list->tail->next = node;
    else
        list->head = node;
    list->tail = node;
    list->size++;
    return 1;
}

int insert_student(List *list, const char name[STU_NAME], const char id[STU_ID],const char password[STU_PASSWORD]) {
    if (!list || list->type != STU) return 0;
    if (!name || !id || !password) return 0;
    Student new_student = {0};
    strncpy(new_student.name, name, STU_NAME);
    new_student.name[STU_NAME - 1] = '\0';
    strncpy(new_student.id, id, STU_ID);
    new_student.id[STU_ID - 1] = '\0';
    strncpy(new_student.password, password, STU_PASSWORD);
    new_student.password[STU_PASSWORD - 1] = '\0';

    const Data new_data = {.student = new_student};
    Node *new_node = create_node(new_data, STU);
    if (!insert_node(list, new_node)) {
        free(new_node);
        return 0;
    }
    return 1;
}

int insert_course(List *list, const char name[COURSE_NAME], const char id[COURSE_ID],
                    const char teacher[COURSE_TEACHER], const char place[COURSE_PLACE], const int max_num) {
    if (!list || list->type != COURSE) return 0;
    if (!name || !teacher || !id) return 0;
    Course new_course = {0};
    strncpy(new_course.name, name, COURSE_NAME);
    new_course.name[COURSE_NAME - 1] = '\0';
    strncpy(new_course.teacher, teacher, COURSE_TEACHER);
    new_course.teacher[COURSE_TEACHER - 1] = '\0';
    strncpy(new_course.id, id, COURSE_ID);
    new_course.id[COURSE_ID - 1] = '\0';
    strncpy(new_course.place, place, COURSE_PLACE);
    new_course.place[COURSE_PLACE - 1] = '\0';
    new_course.max_num = max_num;

    const Data new_data = {.course = new_course};
    Node *new_node = create_node(new_data, COURSE);
    if (!insert_node(list, new_node)) {
        free(new_node);
        return 0;
    }
    return 1;
}

int insert_interrelated(List *list, const char courseID[COURSE_ID], const char studentID[STU_ID]) {
    if (!list || list->type != INTERRELATED) return 0;
    if (!courseID || !studentID) return 0;

    const Node *cur = list->head;
    while (cur) {
        if (strcmp(cur->data.interRelated.courseID, courseID) == 0 &&
            strcmp(cur->data.interRelated.studentID, studentID) == 0) {
            return 1;   // 已存在，不需要重复插入
            }
        cur = cur->next;
    }

    InterRelated new_interrelated = {0};
    strncpy(new_interrelated.courseID, courseID, COURSE_ID);
    new_interrelated.courseID[COURSE_ID - 1] = '\0';
    strncpy(new_interrelated.studentID, studentID, STU_ID);
    new_interrelated.studentID[STU_ID - 1] = '\0';

    const Data new_data = {.interRelated = new_interrelated};
    Node *new_node = create_node(new_data, INTERRELATED);
    if (!insert_node(list, new_node)) {
        free(new_node);
        return 0;
    }
    return 1;
}

int cmp_student_id(const Node* node, const void* key) {
    return strcmp(node->data.student.id, key) == 0;
}

int cmp_student_name(const Node* node, const void* key) {
    return strcmp(node->data.student.name, key) == 0;
}

int cmp_course_id(const Node* node, const void* key) {
    return strcmp(node->data.course.id, key) == 0;
}

int cmp_course_name(const Node* node, const void* key) {
    return strcmp(node->data.course.name, key) == 0;
}

int cmp_interrelated_stuID(const Node* node, const void* key) {
    return strcmp(node->data.interRelated.studentID, key) == 0;
}

int cmp_interrelated_courseID(const Node* node, const void* key) {
    return strcmp(node->data.interRelated.courseID, key) == 0;
}

int cmp_interrelated_both(const Node* node, const void* key) {
    const InterKey* k = key;
    return strcmp(node->data.interRelated.studentID, k->studentID) == 0 &&
           strcmp(node->data.interRelated.courseID,  k->courseID)  == 0;
}


int delete_node(List* list, const void* key, int (*cmp)(const Node*, const void*)) {
    if (!list || !list->head) return 0;

    int count = 0;
    Node* current = list->head;

    while (current) {
        if (cmp(current, key)) {

            if (current == list->head)
                list->head = current->next;
            if (current == list->tail)
                list->tail = current->prev;
            if (current->prev)
                current->prev->next = current->next;
            if (current->next)
                current->next->prev = current->prev;

            Node* tmp = current;
            current = current->next;
            free(tmp);
            list->size--;
            count++;
            continue;
        }
        current = current->next;
    }
    return count > 0;
}

int delete_interrelated_by_student(List* list, const char* studentID) {
    if (!list || list->type != INTERRELATED) return 0;
    return delete_node(list, studentID, cmp_interrelated_stuID);
}

int delete_interrelated_by_course(List* list, const char* courseID) {
    if (!list || list->type != INTERRELATED) return 0;
    return delete_node(list, courseID, cmp_interrelated_courseID);
}


int delete_interrelated_by_pair(List* list, const char* studentID, const char* courseID) {
    if (!list || list->type != INTERRELATED) return 0;

    const InterKey key = { studentID, courseID };
    return delete_node(list, &key, cmp_interrelated_both);
}

int delete_student_by_id(List *list, List *interRelatedList,const char id[STU_ID]) {
    if (!list || !list->head || !id) return 0;
    if (list->type != STU) return 0;
    delete_node(list, id, cmp_student_id);
    delete_interrelated_by_student(interRelatedList, id);
    return 1;
}

int delete_student_by_name(List *list, List *interRelatedList, const char name[STU_NAME]) {
    if (!list || !list->head || !name) return 0;
    if (list->type != STU) return 0;
    const Student* target = find_student_by_name(list, name);
    if (!target) return 0;
    delete_interrelated_by_student(interRelatedList, target->id);
    target = NULL;
    delete_node(list, name, cmp_student_name);
    return 1;
}

int delete_course_by_name(List *list, List *interRelatedList, const char name[COURSE_NAME]) {
    if (!list || !list->head || !name) return 0;
    if (list->type != COURSE) return 0;
    const Course* target = find_course_by_name(list, name);
    if (!target) return 0;
    delete_interrelated_by_course(interRelatedList, target->id);
    target  = NULL;
    delete_node(list, name, cmp_course_name);
    return 1;
}

Student* find_student_by_id(const List *list, const char id[STU_ID]) {
    if (!list || !list->head) return NULL;
    if (list->type != STU) return NULL;
    Node *current = list->head;
    while (current) {
        if (strcmp(current->data.student.id, id) == 0) {
            return &current->data.student;
        }
        current = current->next;
    }
    return NULL;
}

Student* find_student_by_name(const List *list, const char name[STU_NAME]) {
    if (!list || !list->head) return NULL;
    if (list->type != STU) return NULL;
    Node *current = list->head;
    while (current) {
        if (strcmp(current->data.student.name, name) == 0) {
            return &current->data.student;
        }
        current = current->next;
    }
    return NULL;
}

Course* find_course_by_id(const List *list, const char id[COURSE_ID]) {
    if (!list || !list->head) return NULL;
    if (list->type != COURSE) return NULL;
    Node *current = list->head;
    while (current) {
        if (strcmp(current->data.course.id, id) == 0) {
            return &current->data.course;
        }
        current = current->next;
    }
    return NULL;
}

Course* find_course_by_name(const List *list, const char name[COURSE_NAME]) {
    if (!list || !list->head) return NULL;
    if (list->type != COURSE) return NULL;
    Node *current = list->head;
    while (current) {
        if (strcmp(current->data.course.name, name) == 0) {
            return &current->data.course;
        }
        current = current->next;
    }
    return NULL;
}

int is_exist_interrelated(const List *interrelated, const char courseID[COURSE_ID], const char studentID[STU_ID]) {
    if (!interrelated || !interrelated->head) return 0;
    if (interrelated->type != INTERRELATED) return 0;

    const Node *current = interrelated->head;
    while (current) {
        if (strcmp(current->data.interRelated.courseID, courseID) == 0 &&
            strcmp(current->data.interRelated.studentID, studentID) == 0) {
            return 1;
        }
        current = current->next;
    }
    return 0;
}

int get_student_course_count(const List *interrelated_list, const char student_id[STU_ID]) {
    if (!interrelated_list || !student_id) return 0;
    if (interrelated_list->type != INTERRELATED) return 0;

    int count = 0;
    const Node *current = interrelated_list->head;
    while (current) {
        if (strcmp(current->data.interRelated.studentID, student_id) == 0) {
            count++;
        }
        current = current->next;
    }
    return count;
}

int get_course_student_count(const List *interrelated_list, const char course_id[COURSE_ID]) {
    if (!interrelated_list || !course_id) return 0;
    if (interrelated_list->type != INTERRELATED) return 0;

    int count = 0;
    const Node *current = interrelated_list->head;
    while (current) {
        if (strcmp(current->data.interRelated.courseID, course_id) == 0) {
            count++;
        }
        current = current->next;
    }
    return count;
}

int clear_list(List *list) {
    if (!list || !list->head) return 0;
    Node * current = list->head;
    while (current) {
        Node * tmp = current;
        current = current->next;
        free(tmp);
    }
    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
    return 1;
}

void print_student(Node* node, List* courses, List* interrelated) {
    if (!node || !courses || !interrelated) {
        return;
    }
    if (node->type != STU) {
        return;
    }
    const Student student = node->data.student;
    printf("|姓名: ");
    print_aligned(student.name, STU_NAME-3);
    printf("|学号: ");
    print_aligned(student.id, STU_ID);
    printf("|选课: ");
    int count = 0;
    const Node *cur_inter = interrelated->head;
    while (cur_inter) {
        if (strcmp(cur_inter->data.interRelated.studentID, student.id) == 0) {
            if (count++ > 0) printf(", ");

            const Course* course = find_course_by_id(courses, cur_inter->data.interRelated.courseID);
            if (course) {
                print_aligned(course->name, COURSE_NAME);
            }
        }
        cur_inter = cur_inter->next;
    }

    if (count == 0) printf("无");
    printf("|\n");
}

void print_students(List* students, List* courses, List* interrelated) {
    if (!students || !courses || !interrelated) {
        return;
    }
    if (students->type != STU) {
        return;
    }
    Node *node = students->head;
    while (node) {
        print_student(node, courses, interrelated);
        node = node->next;
    }
}

void print_course(Node* node, List* students, List* interrelated) {
    if (!node || !students || !interrelated) {
        return;
    }
    if (node->type != COURSE || students->type != STU || interrelated->type != INTERRELATED) {
        return;
    }
    const Course course = node->data.course;
    printf("|名称: ");
    print_aligned(course.name, COURSE_NAME-3);
    printf("|编号: ");
    print_aligned(course.id, COURSE_ID);
    printf("|教师: ");
    print_aligned(course.teacher, COURSE_TEACHER-3);
    printf("|最大选课人数: %-4d", course.max_num);
    printf("|已选人数: %-4d", get_course_student_count(interrelated, course.id));
    printf("|选课学生: ");
    int count = 0;
    const Node *cur_inter = interrelated->head;
    while (cur_inter) {
        if (strcmp(cur_inter->data.interRelated.courseID, course.id) == 0) {
            if (count++ > 0) printf(", ");
            const Student* student = find_student_by_id(students, cur_inter->data.interRelated.studentID);
            if (student) {
                print_aligned(student->name, STU_NAME-3);
            }
        }
        cur_inter = cur_inter->next;
    }
    if (count == 0) printf("无");
    printf("|\n");
}

void print_courses(List* students, List* courses, List* interrelated) {
    if (!students || !courses || !interrelated) {
        return;
    }
    if (courses->type != COURSE || students->type != STU || interrelated->type != INTERRELATED) {
        return;
    }
    Node *node = courses->head;
    while (node) {
        print_course(node, students, interrelated);
        node = node->next;
    }
}

int is_student_id(const char* id, const List* students, Student* out_student) {
    if (!id || !students || !out_student) {
        return 0;
    }
    if (students->type != STU) {
        return 0;
    }
    const Node* current = students->head;
    while (current) {
        if (strcmp(current->data.student.id, id) == 0) {
            *out_student = current->data.student;
            return 1;
        }
        current = current->next;
    }
    out_student = NULL;
    return 0;
}

int is_student_id_supplied(const char* id) {
    if (!id) {
        return 0;
    }
    if (strlen(id) + 1 != STU_ID) {
        return 0;
    }
    while (*id != '\0') {
        if (!isdigit((unsigned char)*id)) {
            return 0;
        }
        id++;
    }
    return 1;
}

int is_course_id_supplied(const char* id) {
    if (!id) {
        return 0;
    }
    if (strlen(id) + 1 != COURSE_ID) {
        return 0;
    }
    while (*id != '\0') {
        if (!isdigit((unsigned char)*id)) {
            return 0;
        }
        id++;
    }
    return 1;
}

int is_place_supplied(const char* place) {
    if (!place) {
        return 0;
    }
    if (strlen(place) + 1 > COURSE_PLACE || strlen(place) + 1 < 3) {
        return 0;
    }
    while (*place != '\0') {
        if (!isalpha((unsigned char)*place) && !isdigit((unsigned char)*place)) {
            return 0;
        }
        place++;
    }
    return 1;
}
