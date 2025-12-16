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

void list_courses(List* students, List* courses, List* interrelated);
void select_course(Student* current_login_student, List* students, List* courses, List* interrelated);


void student_select_course(Student* current_login_student, List* students, List* courses, List* interrelated) {
    if (!current_login_student || !courses || !interrelated) {
        return;
    }
    while (1) {
        clean();
        print_title();
        print_menu("学生菜单-课程选择");
        print_course_selection_operate();
        char choice;
        if (get_operation_safety(&choice)) {
            set_color(YELLOW, DEFAULT);
            puts("输入错误，请重新输入\n");
            reset_color();
            getchar();
            continue;
        }
        if (choice == '1') {
            list_courses(students, courses, interrelated);
            puts("请按回车继续...");
            getchar();
        }
        else if (choice == '2') {
            char course_name[COURSE_NAME];
            printf("请输入课程名称(10字以内):");
            if (get_input_safety(course_name, COURSE_NAME)) {
                set_color(YELLOW, DEFAULT);
                puts("请重新输入\n");
                reset_color();
                getchar();
                continue;
            }
            Course* course = find_course_by_name(courses, course_name);
            if (!course) {
                set_color(YELLOW, DEFAULT);
                puts("未找到该课程！\n");
                reset_color();
                puts("请按回车继续...");
                getchar();
                continue;
            }
            int student_course_count = get_student_course_count(interrelated, current_login_student->id);
            if (student_course_count >= STU_MAX_COURSE) {
                set_color(YELLOW, DEFAULT);
                printf("选课失败，已达选课上限(%d门课程)！\n", STU_MAX_COURSE);
                reset_color();
                puts("请按回车继续...");
                getchar();
                continue;
            }
            int course_student_count = get_course_student_count(interrelated, course->id);
            if (course_student_count >= course->max_num) {
                set_color(YELLOW, DEFAULT);
                puts("选课失败，课程已满员！\n");
                reset_color();
                puts("请按回车继续...");
                getchar();
                continue;
            }
            Data new_data;
            strcpy(new_data.interRelated.studentID, current_login_student->id);
            strcpy(new_data.interRelated.courseID, course->id);
            Node* new_node = create_node(new_data, INTERRELATED_NODE);
            insert_node(interrelated, new_node);
            logger(INFO, "学生选课", 0);
            set_color(GREEN, DEFAULT);
            printf("选课[%s]成功！\n", course_name);
            reset_color();
            puts("请按回车继续...");
            getchar();
        }
        else if (choice == '3') {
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