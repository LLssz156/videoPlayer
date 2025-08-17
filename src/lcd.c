#include <lcd.h>
#include <string.h>

#define FB_SIZE (SCREEN_WIDTH_MAX*SCREEN_HEIGHT_MAX*4)

static unsigned int *g_lcd_fb_ptr;
static unsigned int *g_back_buffer;

void lcd_draw_point(unsigned int x, unsigned int y, unsigned int color, unsigned int *lcd_fb_ptr)
{
    *(lcd_fb_ptr + SCREEN_WIDTH_MAX * y + x) = color;
}

static void fill_rect(unsigned int *buf, int x1, int y1, int x2, int y2, unsigned int color)
{
    for (int y = y1; y < y2; y++)
        for (int x = x1; x < x2; x++)
            buf[SCREEN_WIDTH_MAX * y + x] = color;
}

static void draw_progress_bar(unsigned int *buf,
                              int bg_x1, int bg_y1, int bg_x2, int bg_y2,
                              int bar_x1, int bar_y1, int bar_x2, int bar_y2,
                              int len)
{
    if (len > bar_x2 - bar_x1)
        len = bar_x2 - bar_x1;
    fill_rect(buf, bg_x1, bg_y1, bg_x2, bg_y2, COLOR_BG);
    fill_rect(buf, bar_x1, bar_y1, bar_x2, bar_y2, COLOR_BAR_BG);
    fill_rect(buf, bar_x1, bar_y1, bar_x1 + len, bar_y2, COLOR_BAR_FILL);
    fill_rect(buf, bar_x1 + len - 5, bar_y1 - 5, bar_x1 + len, bar_y2 + 5, COLOR_BAR_FILL);
}

void lcd_flush(void)
{
    memcpy(g_lcd_fb_ptr, g_back_buffer, FB_SIZE);
}

void clean_main_right_frame_buf(unsigned int *lcd_fb_ptr)
{
    fill_rect(lcd_fb_ptr, 610, 0, SCREEN_WIDTH_MAX, SCREEN_HEIGHT_MAX, COLOR_BG);
    lcd_flush();
}

void clean_main_rate_frame_buf(unsigned int *lcd_fb_ptr)
{
    draw_progress_bar(lcd_fb_ptr, 0, 370, 450, 400, 25, 380, 425, 390, 0);
    lcd_flush();
}

void redraw_main_rate_frame_buf(unsigned int *lcd_fb_ptr, unsigned int len)
{
    draw_progress_bar(lcd_fb_ptr, 0, 370, 450, 400, 25, 380, 425, 390, len);
    lcd_flush();
}

void clean_main_sound_frame_buf(unsigned int *lcd_fb_ptr)
{
    draw_progress_bar(lcd_fb_ptr, 500, 370, 610, 400, 505, 380, 605, 390, 0);
    lcd_flush();
}

void redraw_main_sound_frame_buf(unsigned int *lcd_fb_ptr, unsigned int len)
{
    draw_progress_bar(lcd_fb_ptr, 500, 370, 610, 400, 505, 380, 605, 390, len);
    lcd_flush();
}

void clean_full_rate_frame_buf(unsigned int *lcd_fb_ptr)
{
    draw_progress_bar(lcd_fb_ptr, 0, 450, 650, 479, 25, 460, 625, 470, 0);
    lcd_flush();
}

void redraw_full_rate_frame_buf(unsigned int *lcd_fb_ptr, unsigned int len)
{
    draw_progress_bar(lcd_fb_ptr, 0, 450, 650, 479, 25, 460, 625, 470, len);
    lcd_flush();
}

void clean_full_sound_frame_buf(unsigned int *lcd_fb_ptr)
{
    draw_progress_bar(lcd_fb_ptr, 680, 450, 799, 479, 690, 460, 790, 470, 0);
    lcd_flush();
}

void redraw_full_sound_frame_buf(unsigned int *lcd_fb_ptr, unsigned int len)
{
    draw_progress_bar(lcd_fb_ptr, 680, 450, 799, 479, 690, 460, 790, 470, len);
    lcd_flush();
}

void clean_main_left_frame_buf(unsigned int *lcd_fb_ptr)
{
    fill_rect(lcd_fb_ptr, 0, 400, 610, SCREEN_HEIGHT_MAX, COLOR_BLACK);
    lcd_flush();
}

void clean_frame_buf(unsigned int *lcd_fb_ptr)
{
    fill_rect(lcd_fb_ptr, 0, 0, SCREEN_WIDTH_MAX, SCREEN_HEIGHT_MAX, COLOR_WHITE);
    lcd_flush();
}

int open_lcd_device(unsigned int **lcd_fb_ptr)
{
    int lcd_fd = open("/dev/fb0", O_RDWR);
    if (lcd_fd == -1)
    {
        perror("open lcd device failed\n");
        return -1;
    }

    g_lcd_fb_ptr = mmap(NULL, FB_SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, lcd_fd, 0);
    if (g_lcd_fb_ptr == MAP_FAILED)
    {
        perror("map lcd_fb error\n");
        close(lcd_fd);
        return -1;
    }

    g_back_buffer = malloc(FB_SIZE);
    if (!g_back_buffer)
    {
        perror("malloc back buffer failed\n");
        munmap(g_lcd_fb_ptr, FB_SIZE);
        close(lcd_fd);
        return -1;
    }

    *lcd_fb_ptr = g_back_buffer;
    return lcd_fd;
}

int close_lcd_device(int lcd_fd, linklist_t head_node)
{
    linklist_t pos, n;
    list_for_each_entry_safe(pos, n, &(head_node->list), list)
    {
        printf("file name = %s\n", pos->info.file_name);
        free(pos);
    }

    free(head_node);
    free(g_back_buffer);
    munmap(g_lcd_fb_ptr, FB_SIZE);
    return close(lcd_fd);
}

