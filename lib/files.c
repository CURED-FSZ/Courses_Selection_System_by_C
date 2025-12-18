//
// Created by f1779 on 2025/12/11.
//
#include <stdio.h>
#include <log.h>
#include <based.h>

#include "files.h"

#include <string.h>
#define FILE_NAME "data.bin"

FILE* configFile;

void create_file_if_not_exists(List* students, List* courses, List* interrelated, const int current_version) {
    // 清空列表
    clear_list(students);
    clear_list(courses);
    clear_list(interrelated);

    // 创建文件并写入初始数据
    configFile = fopen(FILE_NAME, "wb");

    // 写入版本信息
    fwrite(&current_version, sizeof(int), 1, configFile);

    // 学生数、课程数、关联数均为0
    const int zero = 0;
    fwrite(&zero, sizeof(int), 1, configFile);
    fwrite(&zero, sizeof(int), 1, configFile);
    fwrite(&zero, sizeof(int), 1, configFile);

    char admin_id[ADMIN_ID] = {0};
    char admin_password[ADMIN_PASSWORD] = {0};
    strncpy(admin_id, "2300400001", ADMIN_ID);
    strncpy(admin_password, "2300400001", ADMIN_PASSWORD);
    admin_id[ADMIN_ID - 1] = '\0';
    admin_password[ADMIN_PASSWORD - 1] = '\0';

    fwrite(admin_id, sizeof(char), ADMIN_ID, configFile); // 管理员初始账号为9527
    fwrite(admin_password, sizeof(char), ADMIN_PASSWORD, configFile); // 管理员初始密码为9527
    fclose(configFile);
}

void init_file(Admin* admin, List* students, List* courses, List* interrelated,
        const int current_version, const int min_version, const int max_version) {
    if (!admin || !students || !courses || !interrelated) {
        logger(ERROR, "程序错误", 1);
        return;
    }
    logger(INFO, "正在初始化文件...", 0);

    configFile = fopen(FILE_NAME, "rb");

    if (!configFile) {
        create_file_if_not_exists(students, courses, interrelated, current_version);
        return;
    }
    // 读取数据
    int f_current_version;

    fread(&f_current_version, sizeof(int), 1, configFile);
    if (f_current_version < min_version || f_current_version > max_version) {
        logger(ERROR, "数据文件版本过旧或过新，将创建新文件", 1);
        fclose(configFile);
        create_file_if_not_exists(students, courses, interrelated, current_version);
        return;
    }

    int studentNumber, courseNumber, interrelatedNumber;
    fread(&studentNumber, sizeof(int), 1, configFile);
    fread(&courseNumber, sizeof(int), 1, configFile);
    fread(&interrelatedNumber, sizeof(int), 1, configFile);

    // 读取管理员信息
    fread(admin->id, sizeof(char), ADMIN_ID, configFile);
    fread(admin->password, sizeof(char), ADMIN_PASSWORD, configFile);

    for (int i = 0; i < studentNumber; i++) {
        char name[STU_NAME] = {0};
        char id[STU_ID] = {0};
        char password[STU_PASSWORD] = {0};

        fread(name, sizeof(char), STU_NAME, configFile);
        fread(id, sizeof(char), STU_ID, configFile);
        fread(password, sizeof(char), STU_PASSWORD, configFile);

        insert_student(students, name, id, password);
    }
    for (int i = 0; i < courseNumber; i++) {
        char name[COURSE_NAME] = {0};
        char id[COURSE_ID] = {0};
        char teacher[COURSE_TEACHER] = {0};
        char place[COURSE_PLACE] = {0};
        int max_nums = 0;

        fread(name, sizeof(char), COURSE_NAME, configFile);
        fread(id, sizeof(char), COURSE_ID, configFile);
        fread(teacher, sizeof(char), COURSE_TEACHER, configFile);
        fread(place, sizeof(char), COURSE_PLACE, configFile);
        fread(&max_nums, sizeof(int), 1, configFile);

        insert_course(courses, name, id, teacher, place, max_nums);
    }
    for (int i = 0; i < interrelatedNumber; i++) {
        char course_id[COURSE_ID] = {0};
        char stu_id[STU_ID] = {0};

        fread(course_id, sizeof(char), COURSE_ID, configFile);
        fread(stu_id, sizeof(char), STU_ID, configFile);

        insert_interrelated(interrelated, course_id, stu_id);
    }
    fclose(configFile);
    logger(INFO, "数据文件初始化完成", 0);
}

void write_students(Node* node, void* data) {
    const Student student = node->data.student;
    char name[STU_NAME] = {0};
    char id[STU_ID] = {0};
    char password[STU_PASSWORD] = {0};

    strncpy(name, student.name, STU_NAME);
    strncpy(id, student.id, STU_ID);
    strncpy(password, student.password, STU_PASSWORD);
    name[STU_NAME - 1] = '\0';
    id[STU_ID - 1] = '\0';
    password[STU_PASSWORD - 1] = '\0';

    fwrite(name, sizeof(char), STU_NAME, configFile);
    fwrite(id, sizeof(char), STU_ID, configFile);
    fwrite(password, sizeof(char), STU_PASSWORD, configFile);
}

void write_course(Node* node, void* data) {
    const Course course = node->data.course;
    char name[COURSE_NAME] = {0};
    char id[COURSE_ID] = {0};
    char teacher[COURSE_TEACHER] = {0};
    char place[COURSE_PLACE] = {0};

    strncpy(name, course.name, COURSE_NAME);
    strncpy(id, course.id, COURSE_ID);
    strncpy(teacher, course.teacher, COURSE_TEACHER);
    strncpy(place, course.place, COURSE_PLACE);
    name[COURSE_NAME - 1] = '\0';
    id[COURSE_ID - 1] = '\0';
    teacher[COURSE_TEACHER - 1] = '\0';
    place[COURSE_PLACE - 1] = '\0';

    fwrite(name, sizeof(char), COURSE_NAME, configFile);
    fwrite(id, sizeof(char), COURSE_ID, configFile);
    fwrite(teacher, sizeof(char), COURSE_TEACHER, configFile);
    fwrite(place, sizeof(char), COURSE_PLACE, configFile);
    fwrite(&course.max_num, sizeof(int), 1, configFile);
}

void write_interrelated(Node* node, void* data) {
    const InterRelated interrelated = node->data.interRelated;
    char course_id[COURSE_ID] = {0};
    char student_id[STU_ID] = {0};

    strncpy(course_id, interrelated.courseID, COURSE_ID);
    strncpy(student_id, interrelated.studentID, STU_ID);
    course_id[COURSE_ID - 1] = '\0';
    student_id[STU_ID - 1] = '\0';

    fwrite(course_id, sizeof(char), COURSE_ID, configFile);
    fwrite(student_id, sizeof(char), STU_ID, configFile);
}

void write_file(const Admin* admin, List* students, List* courses, List* interrelated,
    const int current_version) {
    if (!admin || !students || !courses || !interrelated) {
        logger(ERROR, "程序错误", 1);
        return;
    }
    configFile = fopen(FILE_NAME, "wb");
    if (configFile == NULL) {
        logger(ERROR, "无法打开文件进行写入", 1);
        return;
    }

    // 写入版本信息
    fwrite(&current_version, sizeof(int), 1, configFile);

    const int student_number = students->size;
    const int course_number = courses->size;
    const int interrelated_number = interrelated->size;

    // 写入数据信息
    fwrite(&student_number, sizeof(int), 1, configFile);
    fwrite(&course_number, sizeof(int), 1, configFile);
    fwrite(&interrelated_number, sizeof(int), 1, configFile);

    // 写入管理员信息
    char admin_id[ADMIN_ID] = {0};
    char admin_password[ADMIN_PASSWORD] = {0};
    strncpy(admin_id, admin->id, ADMIN_ID);
    strncpy(admin_password, admin->password, ADMIN_PASSWORD);
    admin_id[ADMIN_ID - 1] = '\0';
    admin_password[ADMIN_PASSWORD - 1] = '\0';

    fwrite(admin_id, sizeof(char), ADMIN_ID, configFile);
    fwrite(admin_password, sizeof(char), ADMIN_PASSWORD, configFile);

    // 写入学生信息
    forEach(students, NULL, write_students);

    // 写入课程信息
    forEach(courses, NULL, write_course);

    // 写入选课关系信息
    forEach(interrelated, NULL, write_interrelated);

    fclose(configFile);
}