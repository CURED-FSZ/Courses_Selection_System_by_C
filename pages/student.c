//
// Created by f1779 on 2025/12/16.
//

#include "student.h"

#include <based.h>
#include <cmd.h>
#include <log.h>
#include <menus.h>
#include <stdio.h>
#include <string.h>

/* 内部函数声明 */
static void list_courses(List *students, List *courses, List *interrelated);

static void select_course(const Student *current_login_student, const List *courses, List *interrelated);

static void quit_course(const Student *current_login_student, const List *courses, List *interrelated);

/**
 * @brief 学生主菜单-课程操作
 */
void student_course_operate(Student *current, List *students, List *courses, List *interrelated) {
    if (!current || !students || !courses || !interrelated) return;

    while (1) {
        clean();
        print_title();
        print_menu("学生菜单-课程操作");
        print_course_selection_operate();

        char choice;
        if (get_operation_safety(&choice))
            continue;

        if (choice == '1') {
            list_courses(students, courses, interrelated);
        } else if (choice == '2') {
            select_course(current, courses, interrelated);
        } else if (choice == '3') {
            quit_course(current, courses, interrelated);
        } else if (choice == '4') {
            break;
        } else {
            set_color(YELLOW, DEFAULT);
            puts("输入错误，请重新输入");
            reset_color();
            getchar();
        }
    }
}

static void list_courses(List *students, List *courses, List *interrelated) {
    clean();
    print_title();
    print_menu("学生菜单-列出课程");

    if (courses->size == 0) {
        puts("暂无课程数据。\n");
    } else {
        print_courses(students, courses, interrelated);
        set_color(BLUE | INTENSITY, DEFAULT);
        printf("共计 %d 门课程\n", courses->size);
        reset_color();
        printf("%s\n", DIVIDER);
    }
    puts("请按回车返回...");
    getchar();
}

static void select_course(const Student *current_login_student, const List *courses, List *interrelated) {
    while (1) {
        clean();
        print_title();
        print_menu("学生菜单-选择课程");

        char course_name[COURSE_NAME];
        printf("请输入课程名称（输入 q 返回）:");
        if (get_input_safety(course_name, COURSE_NAME)) {
            set_color(YELLOW, DEFAULT);
            puts("请重新输入");
            reset_color();
            getchar();
            continue;
        }

        if (strcmp(course_name, "q") == 0 || strcmp(course_name, "Q") == 0)
            return;

        Course *course = find_course_by_name(courses, course_name);
        if (!course) {
            set_color(YELLOW, DEFAULT);
            puts("未找到该课程！");
            reset_color();
            getchar();
            continue;
        }

        if (get_student_course_count(interrelated, current_login_student->id) >= STU_MAX_COURSE) {
            set_color(YELLOW, DEFAULT);
            printf("选课失败：已达上限（%d 门）\n", STU_MAX_COURSE);
            reset_color();
            getchar();
            continue;
        }

        if (get_course_student_count(interrelated, course->id) >= course->max_num) {
            set_color(YELLOW, DEFAULT);
            puts("选课失败：课程学生已满");
            reset_color();
            getchar();
            continue;
        }

        if (is_exist_interrelated(interrelated, course->id, current_login_student->id)) {
            set_color(YELLOW, DEFAULT);
            puts("你已选择该课程");
            reset_color();
            getchar();
            continue;
        }

        if (!insert_interrelated(interrelated, course->id, current_login_student->id)) {
            set_color(YELLOW, DEFAULT);
            puts("选课失败！");
            reset_color();
            getchar();
            continue;
        }

        insert_interrelated(interrelated, course->id, current_login_student->id);

        logger(INFO, "学生选课", 0);
        set_color(GREEN, DEFAULT);
        printf("成功选择课程 [%s]\n", course->name);
        reset_color();
        puts("按回车继续...");
        getchar();
        break;
    }
}

static void quit_course(const Student *current_login_student, const List *courses, List *interrelated) {
    while (1) {
        clean();
        print_title();
        print_menu("学生菜单-退选课程");

        char course_name[COURSE_NAME];
        printf("请输入课程名称:");
        if (get_input_safety(course_name, COURSE_NAME)) {
            set_color(YELLOW, DEFAULT);
            puts("请重新输入");
            reset_color();
            getchar();
            continue;
        }

        if (strcmp(course_name, "q") == 0 || strcmp(course_name, "Q") == 0)
            return;

        Course *course = find_course_by_name(courses, course_name);
        if (!course) {
            set_color(YELLOW, DEFAULT);
            puts("未找到该课程！");
            reset_color();
            getchar();
            continue;
        }

        if (!is_exist_interrelated(interrelated, course->id, current_login_student->id)) {
            set_color(YELLOW, DEFAULT);
            puts("你未选择该课程！");
            reset_color();
            getchar();
            continue;
        }

        if (!delete_interrelated_by_pair(interrelated, current_login_student->id, course->id)) {
            set_color(YELLOW, DEFAULT);
            puts("退课失败！");
            reset_color();
            getchar();
            continue;
        }

        logger(INFO, "学生退课", 0);
        set_color(GREEN, DEFAULT);
        printf("已退选课程 [%s]\n", course->name);
        reset_color();
        puts("按回车继续...");
        getchar();
        break;
    }
}

void change_student_password(Student *current_login_student, const List *students) {
    while (1) {
        clean();
        print_title();
        print_menu("学生菜单-修改密码");

        char old_pwd[STU_PASSWORD];
        char new_pwd[STU_PASSWORD];
        char confirm[STU_PASSWORD];

        printf("请输入当前密码:");
        if (get_input_safety(old_pwd, STU_PASSWORD)) continue;

        if (strcmp(old_pwd, current_login_student->password) != 0) {
            set_color(YELLOW, DEFAULT);
            puts("原密码错误");
            reset_color();
            getchar();
            continue;
        }

        printf("请输入新密码:");
        if (get_input_safety(new_pwd, STU_PASSWORD)) continue;

        printf("请再次确认:");
        if (get_input_safety(confirm, STU_PASSWORD)) continue;

        if (strcmp(new_pwd, confirm) != 0) {
            set_color(YELLOW, DEFAULT);
            puts("两次输入不一致");
            reset_color();
            getchar();
            continue;
        }

        strncpy(current_login_student->password, new_pwd, STU_PASSWORD);

        Student *student = find_student_by_id(students, current_login_student->id);
        if (student) {
            strncpy(student->password, new_pwd, STU_PASSWORD);
        }
        logger(INFO, "学生修改密码", 0);
        set_color(GREEN, DEFAULT);
        puts("密码修改成功");
        reset_color();
        getchar();
        break;
    }
}
