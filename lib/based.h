//
// Created by f1779 on 2025/12/2.
//
#ifndef COURSESSELECTIONSYSTEM_BASED_H
#define COURSESSELECTIONSYSTEM_BASED_H

#define STU_NAME 16 // 学生姓名最大长度
#define STU_ID 11 // 学号最大长度
#define STU_PASSWORD 11 // 学生密码最大长度
#define STU_MAX_COURSE 3 // 学生最大选课数

#define COURSE_NAME 25 // 课程名称最大长度
#define COURSE_ID 7 // 课程编号最大长度
#define COURSE_TEACHER 16 // 课程教师最大长度
#define COURSE_PLACE 6 // 课程地点最大长度

#define ADMIN_ID 11 // 管理员账号最大长度
#define ADMIN_PASSWORD 11 // 管理员密码最大长度

#define WIDTH 46 // 界面宽度

// 管理员结构体
typedef struct Admin {
    char id[ADMIN_ID];
    char password[ADMIN_PASSWORD];
} Admin;
// 数据类型枚举
typedef enum Type {
    STU,
    COURSE,
    INTERRELATED
} Type;
// 课程结构体
typedef struct Course {
    char name[COURSE_NAME];
    char id[COURSE_ID];
    char teacher[COURSE_TEACHER];
    char place[COURSE_PLACE];
    int max_num;
} Course;
// 学生结构体
typedef struct Student {
    char name[STU_NAME];
    char id[STU_ID];
    char password[STU_PASSWORD];
} Student;
// 选课关系结构体
typedef struct InterRelated {
    char studentID[STU_ID];
    char courseID[COURSE_ID];
} InterRelated;
// 通用数据联合体
typedef union Data {
    Student student;
    Course course;
    InterRelated interRelated;
} Data;
// 链表节点结构体
typedef struct Node {
    Data data;
    Type type;
    struct Node * next;
    struct Node * prev;
} Node;
// 链表结构体
typedef struct List {
    Node * head;
    Node * tail;
    int size;
    Type type;
} List;
// 数据同传结构体
typedef struct {
    const char* studentID;
    const char* courseID;
} InterKey;

/**
 * @brief 创建学生链表
 * @return List 学生链表
 */
List create_student_list();

/**
 * @brief 创建课程链表
 * @return List 课程链表
 */
List create_course_list();

/**
 * @brief 创建选课关系链表
 * @return List 选课关系链表
 */
List create_interrelated_list();

/**
 * @brief 向学生链表插入学生
 * @param list 学生链表指针
 * @param name 学生姓名（字符串）
 * @param id 学号（字符串）
 * @param password 密码（字符串）
 * @return int 1 成功 / 0 失败
 */
int insert_student(List *list, const char name[STU_NAME], const char id[STU_ID], const char password[STU_PASSWORD]);

/**
 * @brief 向课程链表插入课程
 * @param list 课程链表指针
 * @param name 课程名
 * @param id 课程号
 * @param teacher 任课教师
 * @param place 上课地点
 * @param max_num 最大人数
 * @return int 1 成功 / 0 失败
 */
int insert_course(List *list, const char name[COURSE_NAME], const char id[COURSE_ID],
                 const char teacher[COURSE_TEACHER], const char place[COURSE_PLACE] , int max_num);

/**
 * @brief 插入一条选课关系
 * @param list 选课关系链表指针
 * @param courseID 课程号
 * @param studentID 学号
 * @return int 1 成功 / 0 失败
 */
int insert_interrelated(List *list, const char courseID[COURSE_ID], const char studentID[STU_ID]);

/**
 * @brief 删除选课关系（根据courseID）
 * @param list 选课链表
 * @param courseID 课程号
 * @return int 1 成功 / 0 失败
 */
int delete_interrelated_by_course(List *list, const char* courseID);

/**
 * @brief 删除选课关系（根据studentID）
 * @param list 选课链表
 * @param studentID 学号
 * @return int 1 成功 / 0 失败
 */
int delete_interrelated_by_student(List *list, const char* studentID);

/**
 * @brief 删除选课关系（根据studentID和courseID）
 * @param list 选课链表
 * @param studentID 学号
 * @param courseID 课程号
 * @return int 1 成功 / 0 失败
 */
int delete_interrelated_by_pair(List* list, const char* studentID, const char* courseID);

/**
 * @brief 删除学生，同时删除该学生的所有选课记录
 * @param list 学生链表
 * @param interRelatedList 选课关系链表
 * @param id 学号
 * @return int 1 成功 / 0 失败
 */
int delete_student_by_id(List *list, List *interRelatedList, const char* id);

/**
 * @brief 删除学生，同时删除该学生的所有选课记录
 * @param list 学生链表
 * @param interRelatedList 选课关系链表
 * @param name 学生姓名
 * @return int 1 成功 / 0 失败
 */
int delete_student_by_name(List *list, List *interRelatedList, const char* name);

/**
 * @brief 删除课程，同时删除该课程的所有选课记录
 * @param list 课程链表
 * @param interRelatedList 选课关系链表
 * @param name 课程名称
 * @return int 1 成功 / 0 失败
 */
int delete_course_by_name(List *list, List *interRelatedList, const char* name);

/**
 * @brief 遍历链表
 * @param list 链表
 * @param data 可选数据
 * @param handle 处理函数
 */
void forEach(List *list, void* data, void (*handle)(Node *node,void *data));

/**
 * @brief 根据学号查找学生节点
 * @param list 学生链表指针
 * @param id 学号（字符串）
 * @return Student* 找到则返回指向学生数据的指针，否则返回 NULL
 */
Student* find_student_by_id(const List *list, const char id[STU_ID]);

/**
 * @brief 根据姓名查找学生节点
 * @param list 学生链表指针
 * @param name 学生姓名（字符串）
 * @return Student* 找到则返回指向学生数据的指针，否则返回 NULL
 */
Student* find_student_by_name(const List *list, const char name[STU_NAME]);

/**
 * @brief 根据课程号查找课程节点
 * @param list 课程链表指针
 * @param id 课程号（字符串）
 * @return Course* 找到则返回指向课程数据的指针，否则返回 NULL
 */
Course* find_course_by_id(const List *list, const char id[COURSE_ID]);

/**
 * @brief 根据课程号查找课程节点
 * @param list 课程链表指针
 * @param name 课程名（字符串）
 * @return Course* 找到则返回指向课程数据的指针，否则返回 NULL
 */
Course* find_course_by_name(const List *list, const char name[COURSE_NAME]);

/**
 * @brief 判断选课关系是否存在
 * @param interrelated 选课关系链表指针
 * @param courseID 课程号
 * @param studentID 学号
 * @return int 1 存在 / 0 不存在
 */
int is_exist_interrelated(const List *interrelated, const char courseID[COURSE_ID], const char studentID[STU_ID]);

/**
 * @brief 获取某学生已选课程的数量
 * @param interrelated_list 选课关系链表指针
 * @param student_id 学生ID
 * @return int 该学生已选的课程数目
 */
int get_student_course_count(const List *interrelated_list, const char student_id[STU_ID]);

/**
 * @brief 获取某课程的选课人数
 * @param interrelated_list 选课关系链表指针
 * @param course_id 课程ID
 * @return int 已选该课程的学生人数
 */
int get_course_student_count(const List *interrelated_list, const char course_id[COURSE_ID]);

/**
 * @brief 清空链表，释放所有节点内存
 * @param list 链表指针
 * @return int 1 成功 / 0 失败（如链表为空）
 */
int clear_list(List *list);

/**
 * @brief 判断学号是否合法
 * @param id 学号
 * @param students 学生链表
 * @param out_student 输出学号对应的学生数据
 * @return int 1 合法 / 0 非法
 */
int is_student_id(const char* id, const List* students, Student* out_student);

/**
 * @brief 打印课程信息
 * @param students 学生链表
 * @param courses 课程链表
 * @param interrelated 选课关系链表
 */
void print_courses(List* students, List* courses, List* interrelated);

/**
 * @brief 打印学生信息
 * @param students 学生链表
 * @param courses 课程链表
 * @param interrelated 选课关系链表
 */
void print_students(List* students, List* courses, List* interrelated);

/**
 * @brief 判断学号格式是否正确
 * @param id 学号
 * @return int 1 正确 / 0 错误
 */
int is_student_id_supplied(const char* id);

/**
 * @brief 判断课程号格式是否正确
 * @param id 课程号
 * @return int 1 正确 / 0 错误
 */
int is_course_id_supplied(const char* id);

/**
 * @brief 判断上课地点格式是否正确
 * @param place 上课地点
 * @return int 1 正确 / 0 错误
 */
int is_place_supplied(const char* place);

#endif //COURSESSELECTIONSYSTEM_BASED_H
