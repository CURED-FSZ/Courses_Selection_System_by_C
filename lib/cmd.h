#ifndef CMD_H
#define CMD_H

// 前景 / 背景颜色位
#define BLACK       0x00
#define BLUE        0x01
#define GREEN       0x02
#define RED         0x04
#define INTENSITY   0x08   // 亮色修饰位

#define CYAN        (BLUE | GREEN)
#define MAGENTA     (BLUE | RED)
#define YELLOW      (RED  | GREEN)
#define WHITE       (RED  | GREEN | BLUE)

#define DEFAULT     0xFF


// 设置前景色和背景色
void set_color(int foreground, int background);

// 重置为默认颜色（灰色文字，黑色背景）
void reset_color(void);

// 设置控制台为UTF-8编码模式
void set_UTF8(void);

// 清屏
void clean(void);

// 获取UTF-8字符串在控制台的显示宽度
int get_display_width(const char *str);

// 居中打印字符串
void print_centered(const char *content,
    int total_width,
    int foreground,
    int background);

// 输出字符串，并填充空格使其宽度达到指定宽度
void print_aligned(const char *str, int target_width);

// 获取用户输入，并检查输入
int get_operation_safety(char* operate);

// 获取输入，并确保输入的安全性
int get_input_safety(char* target, int maxLength);

#endif