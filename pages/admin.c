//
// Created by f1779 on 2025/12/16.
//

#include "admin.h"

#include <cmd.h>
#include <log.h>
#include <menus.h>
#include <based.h>
#include <stdio.h>
#include <string.h>

void list_course(List* courses, List* students, List* interrelated);
void add_course(List* courses);
void delete_course(List* courses, List* students, List* interrelated);
void list_student(List* students, List* courses, List* interrelated);
void add_student(List*  students);
void delete_student(List* students, List* courses, List* interrelated);

void admin_course_operate(List* courses, List* students, List* interrelated) {
    if (!courses || !students || !interrelated) {
        return;
    }
    while (1) {
        clean();
        print_title();
        print_menu("管理员菜单-课程操作");
        print_course_operation();
        char choice;
        if (get_operation_safety(&choice)) {
            continue;
        }
        if (choice == '1') {
            list_course(courses, students, interrelated);
        }
        else if (choice == '2') {
            add_course(courses);
        }
        else if (choice == '3') {
            delete_course(courses, students, interrelated);
        }
        else if (choice == '4') {
            break;
        }
        else {
            set_color(YELLOW, DEFAULT);
            puts("输入错误，请重新输入\n");
            reset_color();
            getchar();
        }
    }
}

void list_course(List* courses, List* students, List* interrelated) {
    if (!courses || !students || !interrelated) {
        return;
    }
    clean();
    print_title();
    print_menu("管理员菜单-课程操作-列出课程");
    const int count = courses->size;
    if (!count) {
        puts("暂无课程数据。\n");
    }
    else {
        print_courses(students, courses, interrelated);
        set_color(BLUE | INTENSITY, DEFAULT);
        printf("共计");
        reset_color();
        printf("%d", count);
        set_color(BLUE | INTENSITY, DEFAULT);
        printf("门课程\n");
        reset_color();
        printf("%s\n", DIVIDER);
    }
    puts("请按回车返回...");
    getchar();
}

void add_course(List* courses) {
    if (!courses) return;
    while (1) {
        clean();
        print_title();
        print_menu("管理员菜单-课程操作-添加课程");

        char course_id[COURSE_ID];
        char course_name[COURSE_NAME];
        char course_teacher[COURSE_TEACHER];
        char course_place[COURSE_PLACE];
        int max_num;

        printf("请输入课程名称(10字以内):");
        if (get_input_safety(course_name, COURSE_NAME)) {
            set_color(YELLOW, DEFAULT);
            puts("请重新输入\n");
            reset_color();
            getchar();
            continue;
        }
        printf("请输入课程教师(7字以内):");
        if (get_input_safety(course_teacher, COURSE_TEACHER)) {
            set_color(YELLOW, DEFAULT);
            puts("请重新输入\n");
            reset_color();
            getchar();
            continue;
        }
        const Course *course = find_course_by_name(courses, course_name);
        if (course && strcmp(course->teacher, course_teacher) == 0) {
            set_color(YELLOW, DEFAULT);
            printf("课程[%s]已存在，请勿重复添加。\n\n", course_name);
            reset_color();
            puts("请按回车返回...");
            getchar();
            continue;
        }
        printf("请输入课程编号(4字符以内):");
        if (get_input_safety(course_id, COURSE_ID)) {
            set_color(YELLOW, DEFAULT);
            puts("请重新输入\n");
            reset_color();
            getchar();
            continue;
        }
        if (!is_course_id_supplied(course_id)) {
            set_color(YELLOW, DEFAULT);
            printf("课程编号[%s]不合法，请重新输入。\n\n", course_id);
            reset_color();
            puts("请按回车返回...");
            getchar();
            continue;
        }
        if (find_course_by_id(courses, course_id)) {
            set_color(YELLOW, DEFAULT);
            printf("课程编号[%s]已存在，请勿重复添加。\n\n", course_id);
            reset_color();
            puts("请按回车返回...");
            getchar();
            continue;
        }
        printf("请输入授课地点:");
        if (get_input_safety(course_place, COURSE_PLACE)) {
            set_color(YELLOW, DEFAULT);
            puts("请重新输入\n");
            reset_color();
            getchar();
            continue;
        }
        if (!is_place_supplied(course_place)) {
            set_color(YELLOW, DEFAULT);
            printf("授课地点[%s]不合法，请重新输入。\n\n", course_place);
            reset_color();
            puts("请按回车返回...");
            getchar();
            continue;
        }
        printf("请输入课程最大选课人数:");
        if (scanf("%d", &max_num) != 1 || max_num <= 0) {
            set_color(YELLOW, DEFAULT);
            puts("请输入一个正整数。\n");
            reset_color();
            puts("请按回车返回...");
            getchar();
            while (getchar() != '\n') {}
            // 清除输入缓冲区
            continue;
        }
        while (getchar() != '\n') {}
        // 清除输入缓冲区

        insert_course(courses, course_name, course_id, course_teacher, course_place, max_num);
        logger(INFO, "添加课程", 0);
        set_color(GREEN, DEFAULT);
        printf("[%s]课程添加成功\n", course_name);
        reset_color();
        puts("按回车继续...");
        getchar();
        break;
    }
}

void delete_course(List* courses, List* students, List* interrelated) {
    if (!courses || !students || !interrelated) {
        return;
    }
    while (1) {
        clean();
        print_title();
        print_menu("管理员菜单-课程操作-删除课程");
        if (courses->size == 0) {
            set_color(YELLOW,  DEFAULT);
            puts("暂无课程数据。\n");
            reset_color();
            printf("请按回车返回...");
            getchar();
            break;
        }

        char name[COURSE_NAME];
        printf("请输入课程名称(10字以内):");

        if (get_input_safety(name, COURSE_NAME)) {
            set_color(YELLOW, DEFAULT);
            puts("请重新输入\n");
            reset_color();
            getchar();
            continue;
        }
        delete_course_by_name(courses, interrelated, name);

        logger(INFO, "删除课程", 0);
        set_color(GREEN, DEFAULT);
        printf("[%s]课程删除成功\n", name);
        reset_color();
        printf("按回车继续...");
        getchar();
        break;
    }
}

void admin_student_operate(List* students, List* courses, List* interrelated) {
    if (!students || !courses || !interrelated) {
        return;
    }
    while (1) {
        clean();
        print_title();
        print_menu("管理员菜单-学生操作");
        print_student_operation();
        char choice;
        if (get_operation_safety(&choice))
            continue;
        if (choice == '1') {
            list_student(students, courses, interrelated);
        }
        else if (choice == '2') {
            add_student(students);
        }
        else if (choice == '3') {
            delete_student(students, courses, interrelated);
        }
        else if (choice == '4') {
            break;
        }
        else {
            set_color(YELLOW, DEFAULT);
            puts("请重新输入\n");
            reset_color();
            puts("请按回车继续...");
            getchar();
        }
    }
}

void list_student(List* students, List* courses, List* interrelated) {
    if (!students || !courses || !interrelated) {
        return;
    }
    clean();
    print_title();
    print_menu("管理员菜单-学生操作-列出学生");
    const int count = students->size;

    if (!count) {
        puts("暂无学生数据。\n");
    }
    else {
        print_students(students, courses, interrelated);
        set_color(BLUE | INTENSITY, DEFAULT);
        printf("共计");
        reset_color();
        printf("%d", count);
        set_color(BLUE | INTENSITY, DEFAULT);
        printf("名学生\n");
        printf("%s\n", DIVIDER);
    }
    puts("请按回车返回...");
    getchar();
}

void add_student(List*  students) {
    if (!students) return;
    while (1) {
        clean();
        print_title();
        print_menu("管理员菜单-学生操作-添加学生");

        char stu_name[STU_NAME];
        char stu_id[STU_ID];
        char stu_password[STU_PASSWORD];

        printf("请输入学生名称(7字以内):");
        if (get_input_safety(stu_name, STU_NAME)) {
            set_color(YELLOW, DEFAULT);
            puts("请重新输入\n");
            reset_color();
            getchar();
            continue;
        }
        printf("请输入学生学号(10位数字):");
        if (get_input_safety(stu_id, STU_ID)) {
            set_color(YELLOW, DEFAULT);
            puts("请重新输入\n");
            reset_color();
            getchar();
            continue;
        }
        if (!is_student_id_supplied(stu_id)) {
            set_color(YELLOW, DEFAULT);
            printf("学号[%s]不合法，请重新输入。\n\n", stu_id);
            reset_color();
            puts("请按回车返回...");
            getchar();
            continue;
        }

        const Student *student = find_student_by_id(students, stu_id);
        if (student) {
            set_color(YELLOW, DEFAULT);
            printf("学号[%s]已存在，请勿重复添加。\n\n", stu_id);
            reset_color();
            puts("请按回车返回...");
            getchar();
            continue;
        }

        // 默认密码为学号
        strncpy(stu_password, stu_id, STU_PASSWORD);

        insert_student(students, stu_name, stu_id, stu_password);
        logger(INFO, "添加学生", 0);
        set_color(GREEN, DEFAULT);
        printf("[%s]学生添加成功\n", stu_name);
        reset_color();
        puts("按回车继续...");
        getchar();
        break;
    }
}

void delete_student(List* students, List* courses, List* interrelated) {
    if (!students || !courses || !interrelated) {
        return;
    }
    while (1) {
        clean();
        print_title();
        print_menu("管理员菜单-学生操作-删除学生");
        if (students->size == 0) {
            set_color(YELLOW,  DEFAULT);
            puts("暂无学生数据。\n");
            reset_color();
            break;
        }

        char name_or_id[STU_NAME];
        printf("请输入学生姓名或学工号:");
        if (get_input_safety(name_or_id, STU_NAME)) {
            set_color(YELLOW, DEFAULT);
            puts("请重新输入\n");
            reset_color();
            getchar();
            continue;
        }
        if (!is_student_id_supplied(name_or_id)) {
            set_color(YELLOW, DEFAULT);
            printf("学号[%s]不合法，请重新输入。\n\n", name_or_id);
            reset_color();
            puts("请按回车返回...");
            getchar();
            continue;
        }

        int deleted = delete_student_by_name(students, interrelated, name_or_id);
        if (!deleted) {
            deleted = delete_student_by_id(students, interrelated, name_or_id);
        }
        if (!deleted) {
            set_color(YELLOW, DEFAULT);
            puts("未找到该学生！");
            reset_color();
            getchar();
            continue;
        }

        logger(INFO, "删除学生", 0);
        set_color(GREEN, DEFAULT);
        printf("[%s]学生删除成功\n", name_or_id);
        reset_color();
        break;
    }
    puts("请按回车返回...");
    getchar();
}

void change_admin_password(Admin* admin) {
    if (!admin) return;
    while (1) {
        clean();
        print_title();
        print_menu("管理员菜单-修改密码");

        char old_password[STU_PASSWORD];
        char new_password[STU_PASSWORD];
        char confirm_password[STU_PASSWORD];

        printf("请输入当前密码:");
        if (get_input_safety(old_password, STU_PASSWORD)) {
            set_color(YELLOW, DEFAULT);
            puts("请重新输入\n");
            reset_color();
            getchar();
            continue;
        }
        if (strcmp(old_password, admin->password) != 0) {
            set_color(YELLOW, DEFAULT);
            puts("当前密码错误，请重新输入。\n");
            reset_color();
            puts("请按回车返回...");
            getchar();
            continue;
        }
        printf("请输入新密码(10字符以内):");
        if (get_input_safety(new_password, STU_PASSWORD)) {
            set_color(YELLOW, DEFAULT);
            puts("请重新输入\n");
            reset_color();
            getchar();
            continue;
        }
        printf("请再次输入新密码以确认:");
        if (get_input_safety(confirm_password, STU_PASSWORD)) {
            set_color(YELLOW, DEFAULT);
            puts("请重新输入\n");
            reset_color();
            getchar();
            continue;
        }
        if (strcmp(new_password, confirm_password) != 0) {
            set_color(YELLOW, DEFAULT);
            puts("两次输入的密码不一致，请重新输入。\n");
            reset_color();
            puts("请按回车返回...");
            getchar();
            continue;
        }

        strncpy(admin->password, new_password, STU_PASSWORD);
        logger(INFO, "修改管理员密码", 0);
        set_color(GREEN, DEFAULT);
        puts("管理员密码修改成功。\n");
        reset_color();
        puts("请按回车返回...");
        getchar();
        break;
    }
}