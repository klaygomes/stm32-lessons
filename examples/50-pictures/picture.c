#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#include "fatfs/ff.h"
#include "tjpgd/tjpgd.h"

#include "draw.h"
#include "lcd.h"
#include "picture.h"

// start snippet kind
static int ends_with(const char *name, const char *ending)
{
    size_t length = strlen(name);
    size_t needed = strlen(ending);
    return length > needed && strcasecmp(name + length - needed, ending) == 0;
}

int Picture_is_one(const char *name)
{
    return name[0] != '.'
        && (ends_with(name, ".bmp") || ends_with(name, ".jpg") || ends_with(name, ".jpeg"));
}
// end snippet kind

// start snippet header
typedef struct __attribute__((packed)) {
    char letters[2];
    uint32_t file_size;
    uint32_t nothing;
    uint32_t dots_start;
    uint32_t header_size;
    int32_t width, height;
    uint16_t layers, bits;
    uint32_t squeezed;
} bmp_header;
// end snippet header

#define WIDEST 2048

// start snippet fit
static int divide_up(int value, int by)
{
    return (value + by - 1) / by;
}

static int step_for(int width, int height)
{
    int wide = divide_up(width, LCD_WIDTH);
    int high = divide_up(height, LCD_HEIGHT);
    return wide > high ? wide : high;
}
// end snippet fit

// start snippet bmp
static int show_bmp(FIL *file)
{
    static uint8_t line[WIDEST * 3];
    bmp_header header;
    UINT size;

    f_read(file, &header, sizeof(header), &size);
    if (size < sizeof(header) || memcmp(header.letters, "BM", 2) != 0
        || header.bits != 24 || header.squeezed != 0
        || header.width <= 0 || header.width > WIDEST || header.height == 0) {
        return 0;
    }

    int is_upside_down = header.height > 0;
    int lines  = abs(header.height);
    int step   = step_for(header.width, lines);
    int width  = header.width / step;
    int height = lines / step;
    uint32_t line_size = divide_up(header.width * 3, 4) * 4;

    for (int y = 0; y < height; y++) {
        uint32_t number = is_upside_down ? lines - 1 - y * step : y * step;
        f_lseek(file, header.dots_start + number * line_size);
        if (f_read(file, line, header.width * 3, &size) != FR_OK) {
            return 0;
        }

        LCD_Window((LCD_WIDTH - width) / 2, (LCD_HEIGHT - height) / 2 + y, width, 1);
        for (int x = 0; x < width; x++) {
            const uint8_t *dot = &line[x * step * 3];
            LCD_Color(RGB(dot[2], dot[1], dot[0]));
        }
    }
    return 1;
}
// end snippet bmp

// start snippet jpeg
typedef struct {
    FIL *file;
    int left, top, step;
} jpeg_job;

static size_t give_bytes(JDEC *decoder, uint8_t *bytes, size_t count)
{
    jpeg_job *job = decoder->device;
    UINT given = count;

    if (bytes == NULL) {
        f_lseek(job->file, f_tell(job->file) + count);
    } else {
        f_read(job->file, bytes, count, &given);
    }
    return given;
}

static int take_tile(JDEC *decoder, void *dots, JRECT *place)
{
    const jpeg_job *job = decoder->device;
    const uint16_t *colors = dots;
    int step = job->step;
    int tile_width = place->right - place->left + 1;

    int left   = (place->left + step - 1) / step;
    int top    = (place->top + step - 1) / step;
    int right  = place->right / step;
    int bottom = place->bottom / step;
    if (left > right || top > bottom) {
        return 1;
    }

    LCD_Window(job->left + left, job->top + top, right - left + 1, bottom - top + 1);
    for (int y = top; y <= bottom; y++) {
        const uint16_t *row = colors + (y * step - place->top) * tile_width;
        for (int x = left; x <= right; x++) {
            LCD_Color(row[x * step - place->left]);
        }
    }
    return 1;
}

static int show_jpeg(FIL *file)
{
    static uint8_t room[4096];
    jpeg_job job = {.file = file};
    JDEC decoder;
    int halvings = 0;

    if (jd_prepare(&decoder, give_bytes, room, sizeof(room), &job) != JDR_OK) {
        return 0;
    }
    while (halvings < 3 && step_for(decoder.width >> halvings, decoder.height >> halvings) > 1) {
        halvings++;
    }
    int width  = decoder.width >> halvings;
    int height = decoder.height >> halvings;
    job.step = step_for(width, height);
    job.left = (LCD_WIDTH - width / job.step) / 2;
    job.top  = (LCD_HEIGHT - height / job.step) / 2;
    return jd_decomp(&decoder, take_tile, halvings) == JDR_OK;
}
// end snippet jpeg

// start snippet show
int Picture_Show(const char *path)
{
    FIL file;

    if (f_open(&file, path, FA_READ) != FR_OK) {
        return 0;
    }
    draw_box(0, 0, LCD_WIDTH, LCD_HEIGHT, BLACK);
    int worked = ends_with(path, ".bmp") ? show_bmp(&file) : show_jpeg(&file);
    f_close(&file);
    return worked;
}
// end snippet show
