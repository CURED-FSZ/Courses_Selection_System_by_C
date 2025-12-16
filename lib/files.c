//
// Created by f1779 on 2025/12/11.
//
#include <stdio.h>
#include <log.h>
#include <based.h>

#include "files.h"

#include <string.h>
#define FILE_NAME "css.config"

FILE* configFile;

void init_file(Admin* admin, List* students, List* courses, List* interrelated) {
    if (!admin || !students || !courses) {
        logger(ERROR, "程序错误", 1);
        return;
    }
    logger(INFO, "正在初始化文件...", 1);

    configFile = fopen(FILE_NAME, "r");

    if (configFile == NULL) {
        // 创建文件并写入初始数据
        configFile = fopen(FILE_NAME, "w");
        fprintf(configFile, "%d %d %d\n%s %s",
                0, 0, 0,
                "9527", "9527"
        );
        fclose(configFile);
        return;
    }
    int studentNumber, courseNumber, interrelatedNumber;
    fscanf(configFile, "%d %d %d", &studentNumber, &courseNumber, &interrelatedNumber);

    fscanf(configFile, "%s %s", admin->id, admin->password);
    for (int i = 0; i < studentNumber; i++) {
        char name[STU_NAME];
        char id[STU_ID];
        char password[STU_PASSWORD];
        fscanf(configFile, "%s %s %s", name, id, password);
        insert_student(students, name, id, password);
    }
    for (int i = 0; i < courseNumber; i++) {
        char name[COURSE_NAME];
        char id[COURSE_ID];
        char teacher[COURSE_TEACHER];
        int max_nums;
        fscanf(configFile, "%s %s %s %d", name, id, teacher, &max_nums);
        insert_course(courses, name, id, teacher, max_nums);
    }
    for (int i = 0; i < interrelatedNumber; i++) {
        char stu_id[STU_ID];
        char course_id[COURSE_ID];
        fscanf(configFile, "%s %s", course_id, stu_id);
        insert_interrelated(interrelated, course_id, stu_id);
    }
    fclose(configFile);
    logger(INFO, "数据文件初始化完成", 1);
}

void write_students(Node* node, void* data) {
    Student student = node->data.student;
    fprintf(configFile, "%s %s %s\n",
        student.name,
        student.id,
        student.password
        );
}

void write_course(Node* node, void* data) {
    Course course = node->data.course;
    fprintf(configFile, "%s %s %s %d\n",
        course.name,
        course.id,
        course.teacher,
        course.max_num
        );
}

void write_interrelated(Node* node, void* data) {
    InterRelated interrelated = node->data.interRelated;
    fprintf(configFile, "%s %s\n",
        interrelated.courseID,
        interrelated.studentID
        );
}

void write_file(Admin* admin, List* students, List* courses, List* interrelated) {
    configFile = fopen(FILE_NAME, "w");

    const int student_number = students->size;
    const int course_number = courses->size;
    const int interrelated_number = interrelated->size;

    fprintf(configFile, "%d %d %d\n", student_number, course_number, interrelated_number);
    fprintf(configFile, "%s %s\n", admin->id, admin->password);

    fprintf(configFile, "\n");

    forEach(students, NULL, write_students);

    fprintf(configFile, "\n");

    forEach(courses, NULL, write_course);

    fprintf(configFile, "\n");

    forEach(interrelated, NULL, write_interrelated);

    fclose(configFile);
}