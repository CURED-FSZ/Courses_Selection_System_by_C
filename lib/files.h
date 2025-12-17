//
// Created by f1779 on 2025/12/11.
//

#ifndef COURSESSELECTIONSYSTEM_FILES_H
#define COURSESSELECTIONSYSTEM_FILES_H
#include <based.h>

/**
 * 初始化文件
 * @param admin 管理员
 * @param students 学生链表
 * @param courses 课程链表
 * @param interrelated 课程关系链表
 * @param current_version 当前版本
 * @param min_version 最小版本
 * @param max_version 最大版本
 */
void init_file(Admin* admin, List* students, List* courses, List* interrelated,
               int current_version, int min_version, int max_version);

/**
 * 写入文件
 * @param admin 管理员
 * @param students 学生链表
 * @param courses 课程链表
 * @param interrelated 课程关系链表
 * @param current_version 当前版本
 */
void write_file(const Admin* admin, List* students, List* courses, List* interrelated, int current_version);

#endif //COURSESSELECTIONSYSTEM_FILES_H