#include "cmd.h"
#include <windows.h>
#include <stdio.h>

// 内部辅助：将自定义常量映射到Windows前景色属性
static WORD MapForeground(const int color) {
    switch (color) {
        case BLACK:     return 0;  // 黑色
        case RED:       return FOREGROUND_RED;
        case GREEN:     return FOREGROUND_GREEN;
        case BLUE:      return FOREGROUND_BLUE;
        case YELLOW:    return FOREGROUND_RED | FOREGROUND_GREEN;
        case WHITE:     return FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE;
        case INTENSITY: return FOREGROUND_INTENSITY;  // 暗灰色
        case DEFAULT:   // 默认前景色是灰色
        default:        return FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE;
    }
}

// 内部辅助：将自定义常量映射到Windows背景色属性
static WORD MapBackground(const int color) {
    switch (color) {
        case BLACK:     return 0;
        case RED:       return BACKGROUND_RED;
        case GREEN:     return BACKGROUND_GREEN;
        case BLUE:      return BACKGROUND_BLUE;
        case YELLOW:    return BACKGROUND_RED | BACKGROUND_GREEN;
        case WHITE:     return BACKGROUND_RED | BACKGROUND_GREEN | BACKGROUND_BLUE;
        case INTENSITY: return BACKGROUND_INTENSITY;  // 灰色背景
        case DEFAULT:   // 默认背景色是黑色
        default:        return 0;
    }
}

// 设置前景色和背景色
void set_color(const int foreground, const int background) {

    const WORD fgAttr = MapForeground(foreground);
    const WORD bgAttr = MapBackground(background);

    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), fgAttr | bgAttr);
}

// 重置为默认颜色
void reset_color(void) {
    set_color(DEFAULT, DEFAULT);
}

// 设置控制台为UTF-8
void set_UTF8(void) {
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
}

// 清屏
void clean(void) {
    system("cls");
}

int get_input_safety(char* target, const int maxLength) {
    if (!target || maxLength <= 1) {
        return 1;
    }

    char buffer[256]; // 临时缓冲区
    if (!fgets(buffer, sizeof(buffer), stdin)) {
        clearerr(stdin);
        return 1;
    }

    // 检测并处理输入过长
    if (strchr(buffer, '\n') == NULL) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {}

        set_color(YELLOW, DEFAULT);
        printf("输入过长，请控制在%d字符以内！\n", maxLength - 1);
        reset_color();
        return 1;
    }

    // 移除换行符
    buffer[strcspn(buffer, "\n")] = 0;

    // 空输入检查
    if (strlen(buffer) == 0) {
        set_color(YELLOW, DEFAULT);
        puts("输入不能为空！");
        reset_color();
        return 1;
    }

    if (strlen(buffer) >= maxLength) {
        set_color(YELLOW, DEFAULT);
        printf("输入长度超出限制（最多%d字符）！\n", maxLength - 1);
        reset_color();
        return 1;
    }

    strncpy(target, buffer, maxLength - 1);
    target[maxLength - 1] = '\0';

    return 0;
}

int get_operation_safety(char* operate) {
    // 1. 参数检查
    if (operate == NULL) {
        // 传递了无效指针，这是调用者错误，可选择记录日志或断言
        return -1;
    }

    char buffer[256] = {0}; // 初始化缓冲区
    if (!fgets(buffer, sizeof(buffer), stdin)) {
        clearerr(stdin);
        return -1; // 明确区分输入流错误
    }

    // 2. 关键：检测是否读入了完整的“行”
    if (strchr(buffer, '\n') == NULL) {
        // 没有换行符，说明输入行长度 >= 255
        // 需要清除输入缓冲区中直到换行符的全部剩余内容
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {}

        set_color(YELLOW, DEFAULT);
        printf("输入过长！请仅输入一个字符（例如：a, 1, Q）。\n"); // 更明确的提示
        reset_color();
        return 1; // 返回“格式错误”
    }

    // 3. 安全移除换行符
    buffer[strcspn(buffer, "\n")] = '\0';

    // 4. 检查输入长度
    const size_t len = strlen(buffer);
    if (len == 0) {
        set_color(YELLOW, DEFAULT);
        puts("输入不能为空！");
        reset_color();
        return 1; // 格式错误：空
    }
    if (len > 1) {
        // 此时输入的字符数在2到254之间，是一个完整的非法输入
        set_color(YELLOW, DEFAULT);
        printf("请仅输入一个字符！您输入了%zu个字符。\n", len); // 提示具体长度
        reset_color();
        // 注意：此处无需清理stdin，因为fgets已读取了完整的一行（包含\n）
        return 1; // 格式错误：过长
    }

    // 5. 成功获取
    *operate = buffer[0];
    return 0; // 成功
}

// 计算UTF-8字符串在控制台中的显示宽度
int get_display_width(const char *str) {
    if (!str) return 0;
    int width = 0;
    while (*str) {
        const unsigned char c = *str++;
        if (c <= 0x7F)       width += 1;           // ASCII
        else if (c >= 0xC0)  { width += 2; str += 2; }  // UTF-8 汉字通常占3字节
        else                 str++;               // 延续字节
    }
    return width;
}

/**
 * 输出字符串，并填充空格使其宽度达到指定宽度
 * @param str 要输出的字符串
 * @param target_width 目标宽度
 */
void print_aligned(const char *str, const int target_width) {
    if (!str) return;
    const int current_width = get_display_width(str);
    printf("%s", str);

    // 填充空格达到目标宽度
    for (int i = current_width; i < target_width; i++) {
        putchar(' ');
    }
}

/**
 * @brief 居中打印字符串
 * @param content 要居中的内容
 * @param total_width 总宽度
 * @param foreground 前景色
 * @param background 背景色
 */
void print_centered(const char *content, const int total_width, const int foreground, const int background) {
    if (!content || total_width <= 2) {
        // 宽度太小无法容纳两侧 '|'
        printf("|%*s|\n", total_width - 2, "");
        return;
    }

    const int content_width = get_display_width(content);
    int padding_total = total_width - 2 - content_width;  // 减去两侧 '|'
    if (padding_total < 0) padding_total = 0;

    const int padding_left = padding_total / 2;
    const int padding_right = padding_total - padding_left;

    putchar('|');
    set_color(foreground,  background);
    for (int i = 0; i < padding_left; i++) putchar(' ');
    printf("%s", content);
    for (int i = 0; i < padding_right; i++) putchar(' ');
    reset_color();
    putchar('|');
    putchar('\n');
}